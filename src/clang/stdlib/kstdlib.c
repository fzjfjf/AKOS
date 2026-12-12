#define INCLUDE_COLORS_AUTO
#include <kstdlib.h>
#include <stdarg.h>
#include <stdint.h>
#include <stddef.h>
#include <exceptions.h>
#include <klimits.h>

#include <string.h>

typedef struct {
    uint8_t magic_low;
    address8 ptr;
    address8 next_ptr;
    size_t size;
    bool is_free;
    uint8_t ver;
    uint8_t magic_high;
} __attribute__((packed)) heap_mem_header_t;

#define HEAP_HED_VER  0x01
#define HEAP_MAG_LOW  0x41
#define HEAP_MAG_HIGH 0x4B

// Make and initialize global struct
VGA_t vga_args = {
    .vga = (address8)(VGA_ADDRESS + 160),  // adjust since initializer prints some text
    .line_number = 1,
    .remove_line_below = false,
    .column_number = 255,              // 255 since kstdlib.c doesnt use this, and it is uint8_t
    .color = VGA_WHITE_ON_BLACK,
};

extern void outb(uint16_t port, uint8_t data);
extern uint16_t inb(uint16_t port);

//======================================================================================================================
// GENERAL
//======================================================================================================================

int min(int a, int b)
{
    return a < b ? a : b;
}

void reboot(uint64_t passwd)
{
    if ((passwd ^ 0x98dfcbab2478249cULL) == 0x1b0542541062eaa8ULL) {
       outb(0x64, 0xfe);
    }
}

int kdo_nothing()
{
    return 0;
}


//====================
// STRING
//====================

NO_THROW size_t kstrlen(const char *s)
{
    size_t len = 0;
    while (s[len] != 0) {
       len++;
    }
    return len;
}

size_t kstrlen_s(const char *s, size_t max_len)
{
    size_t len = 0;
    while (s[len] != 0) {
        if (len >= max_len) {
            THROW((ErrorInfo){
                .code = STD_BAD_STRING,
                .msg = get_err_msg(STD_BAD_STRING),
                .fn = __func__,
                .line = __LINE__
            });
       }
       len++;
    }
    return len;
}

NO_THROW bool kstrcmp(char *s1, char *s2)
{
    // kprint("\nS1: ", vga_args);
    // kprint(s1, vga_args);
    // kprint("\nS2: ", vga_args);
    // kprint(s2, vga_args);

    size_t len1 = kstrlen(s1);
    size_t len2 = kstrlen(s2);
    if (len1 != len2) {
       return false;
    }
    for (int i = 0; i < len1; i++) {
       if (s1[i] != s2[i]) {
          return false;
       }
    }
    return true;
}

bool kstrcmp_s(char *s1, char *s2, size_t max_len)
{
    // kprint("\nS1: ", vga_args);
    // kprint(s1, vga_args);
    // kprint("\nS2: ", vga_args);
    // kprint(s2, vga_args);
    size_t len = 0;

    size_t len1 = kstrlen_s(s1, max_len);
    size_t len2 = kstrlen_s(s2, max_len);

    if (len1 != len2) {
       return false;
    }

    for (int i = 0; i < len1; i++) {

       if (len >= max_len) {
          THROW((ErrorInfo){
             .code = STD_BAD_STRING,
             .msg = get_err_msg(STD_BAD_STRING),
             .fn = __func__,
             .line = __LINE__
          });
       }

       if (s1[i] != s2[i]) {
          return false;
       }

       len++;
    }
    return true;
}

NO_THROW bool kstrcmp_ws(char *s1, char *s2)
{
    while (*s1 != ' ' && *s1 != '\0' && *s2 != '\0') {
       if (*s1 != *s2) return false;
       s1++;
       s2++;
    }

    return (*s1 == ' ' || *s1 == '\0') && *s2 == '\0';
}

bool kstrcmp_ws_s(char *s1, char *s2, size_t max_len)
{
    size_t len = 0;
    while (*s1 != ' ' && *s1 != '\0' && *s2 != '\0') {
       if (len >= max_len) THROW((((ErrorInfo){
      .code = STD_BAD_STRING,
      .msg = get_err_msg(STD_BAD_STRING),
      .fn = __func__,
      .line = __LINE__
   })));

       if (*s1 != *s2) return false;
       s1++;
       s2++;

       len++;
    }

    return (*s1 == ' ' || *s1 == '\0') && *s2 == '\0';
}

char *strchr(char *s, char c)
{
    while (*s) {
       if (*s == c) return s;
       s++;
    }
    return NULL;
}

char *strstr(char *haystack, char *needle)
{
    size_t haystack_len = kstrlen(haystack);
    size_t needle_len = kstrlen(needle);

    if (needle_len > haystack_len) return NULL;

    for (size_t i = 0; i < haystack_len; i++) {
       if (kstrncmp(haystack + i, needle, needle_len)) {
          return haystack + i;
       }
    }

    return NULL;
}

bool kstrncmp(char *s1, char *s2, size_t n)
{
    if (!s1 || !s2) return false;

    while (n--) {
       if (*s1 != *s2) return false;
       if (!*s1) return true;
       s1++; s2++;
    }

    return true;
}


//======================================================================================================================
// MEMORY
//======================================================================================================================

NO_THROW void kmem_zero(address8 start, address8 end)      // NOLINT
{
    address8 p = start;
    while (p < end) {
       *p++ = 0;
    }
}

#define ALIGN_UP(x, a) (((x) + ((a) - 1)) & ~((size_t)(a) - 1))
NO_THROW void* kmalloc(size_t size)
{
    /* TODO: add reusing blocks instead of only being a bump allocator - fixed, kinda. eh, good enough.
     * TODO: defragmentation isnt necessary right now
     */
    address8 p = HEAP_START;

    size = ALIGN_UP(size, 16);

    while (p < HEAP_END) {
       if (p[0] == 0) {
          if (size > HEAP_END - HEAP_START ||
             p + sizeof(heap_mem_header_t) + size > HEAP_END
             )
                return NULL;

          heap_mem_header_t *header = (heap_mem_header_t *)p;
          header->magic_low = HEAP_MAG_LOW;
          header->ptr = p + sizeof(heap_mem_header_t);
          header->next_ptr = p + size + sizeof(heap_mem_header_t);
          header->size = size;
          header->is_free = false;
          header->ver = HEAP_HED_VER;
          header->magic_high = HEAP_MAG_HIGH;
          kmem_zero(header->ptr, header->ptr + header->size);
          return (void *)header->ptr;
       }

       heap_mem_header_t *header = (heap_mem_header_t *)p;

       if (header->is_free && header->size >= size) {
          if (header->magic_low == HEAP_MAG_LOW && header->magic_high == HEAP_MAG_HIGH) {
             header->is_free = false;
             kmem_zero(header->ptr, header->ptr + header->size);
             return (void *)header->ptr;
          }
       }

       p = header->next_ptr;
    }

    return NULL;
}
#undef ALIGN_UP

void *kmalloc_s(size_t size)
{
    void *ptr = kmalloc(size);
   if (!ptr) THROW((((ErrorInfo){
     .code = STD_OUT_OF_MEMORY,
     .msg = get_err_msg(STD_OUT_OF_MEMORY),
     .fn = __func__,
     .line = __LINE__
  })));
    return ptr;
}

__attribute__ ((noinline)) NO_THROW
int kfree(void *p)
{
    if ((address8)p < HEAP_START || (address8)p > HEAP_END)
       return STD_NON_KMALLOC_PTR;

    heap_mem_header_t *header = (heap_mem_header_t *)p - 1;

    if (header->magic_low == HEAP_MAG_LOW && header->magic_high == HEAP_MAG_HIGH)
       header->is_free = true;
    else
       return STD_BAD_PTR;

    return SUCCESS;
}

__attribute__ ((noinline))
void kfree_s(void*p)
{
    int code = kfree(p);
    if (code == SUCCESS) return;


    THROW((ErrorInfo){
      .code = code,
      .msg = get_err_msg(code),
      .fn = __func__,
      .line = __LINE__
    });
}

NO_THROW
void* krealloc(void *src, size_t size)
{
    void *new = kmalloc(size);
    if (!new) return NULL;

    kmemcpy(new, src, min((int)size, (int)((heap_mem_header_t*)(src - sizeof(heap_mem_header_t)))->size));
    kfree(src);
    return new;
}

void *krealloc_s(void *src, size_t size)
{
    void *new = kmalloc(size);
   if (!new) THROW((ErrorInfo){
     .code = STD_OUT_OF_MEMORY,
     .msg = get_err_msg(STD_OUT_OF_MEMORY),
     .fn = __func__,
     .line = __LINE__
  });
    kmemcpy(new, src, min((int)size, (int)((heap_mem_header_t*)(src - sizeof(heap_mem_header_t)))->size));
    kfree(src);
    return new;
}

NO_THROW
size_t kmemcpy(address8 dest, const_address8 src, size_t count)
{
    if (dest == src) return 0;

    int len = 0;

    while (count--) {
       *dest = *src;
       dest++;
       src++;
       len++;
    }

    return len;
}

size_t kmemmove(address8 dest, address8 src, size_t count)
{
    if (dest < src) {
       for (size_t i = 0; i < count; i++)
          dest[i] = src[i];
    } else {
       for (size_t i = count; i > 0; i--)
          dest[i - 1] = src[i - 1];
    }

    return count;
}


//======================================================================================================================
// VGA
//======================================================================================================================

NO_THROW void kupdate_cursor(uint16_t pos)
{
    outb(0x3D4, 0x0A);
    uint8_t start = inb(0x3D5);
    outb(0x3D4, 0x0A);
    outb(0x3D5, start & 0x1F);

    outb(0x3D4, 0x0A);
    outb(0x3D5, 14);

    outb(0x3D4, 0x0B);
    outb(0x3D5, 15);

    outb(0x3D4, 14);
    outb(0x3D5, (pos >> 8) & 0xFF);

    outb(0x3D4, 15);
    outb(0x3D5, pos & 0xFF);
}

NO_THROW
void kprint(char *s)    //NOLINT
{
    int i = 0;

    if (s == NULL) return;

    while (s[i] != 0) {

       if (s[i] == 10) {
          // 10 == line feed ('\n'), need to switch to new line
          if (vga_args.line_number >= MAX_NUM_LINES) {
             vga_args.line_number = 0;
             vga_args.vga = (address8)VGA_ADDRESS;
          } else {
             vga_args.line_number++;
             vga_args.vga = vga_args.line_number * 160 + (address8)VGA_ADDRESS;
          }
          // clear current line and next line
          for (int j = 0; j < 320; j+=2) {
             vga_args.vga[j] = ' ';
             vga_args.vga[j + 1] = vga_args.color;     /* this HAS to be white on black, otherwise cursor cant
                                                 be seen! */
          }

          i++;
          continue;
       } else if (s[i] == 13) {
          vga_args.vga = (address8)(VGA_ADDRESS + vga_args.line_number * 160);
          i++;
       } else if (s[i] == '\b') {
          vga_args.vga -= 2;
          i++;
          continue;
       }

       *vga_args.vga = s[i];
       vga_args.vga++;
       *vga_args.vga = vga_args.color;
       vga_args.vga++;
       i++;

       // we need to check if the last character is on the 79th position. to do that we need to get the x position, /
       // which we do by doing the formula to get linear position and subtracting number of characters times number /
       // of rows
       if (((int)(vga_args.vga - VGA_ADDRESS) / 2 ) - (vga_args.line_number) * 80 > 80) {
          vga_args.line_number++;
       }

    }

    // put cursor in place
    // vga is a pointer, position is not x,y but linear, so to get the position we need to subtract by the starting /
    // address of vga buffer and divide by half because one character is two bytes
    kupdate_cursor((((int)vga_args.vga - VGA_ADDRESS) / 2));

    return;    //NOLINT
}

NO_THROW
void kclear_vga_buffer()
{
    address8 vga_p = (address8)VGA_ADDRESS;
    for (int i = 0; i < (MAX_NUM_LINES + 1) * 80 * 2; i++) {
       vga_p[i] = 0;
    }
    vga_args.vga = (address8)VGA_ADDRESS;
    vga_args.line_number = 0;
}

NO_THROW
void kputc(char c)
{
    if (c == '\n') {
       // 10 == line feed ('\n'), need to switch to new line
       if (vga_args.line_number >= MAX_NUM_LINES) {
          vga_args.line_number = 0;
          vga_args.vga = (address8)VGA_ADDRESS;
       } else {
          vga_args.line_number++;
          vga_args.vga = vga_args.line_number * 160 + (address8)VGA_ADDRESS;
       }
       // clear current line and next line
       for (int j = 0; j < 320; j+=2) {
          vga_args.vga[j] = ' ';
          vga_args.vga[j + 1] = vga_args.color;     // this HAS to be white on black, otherwise cursor cant
                                           // be seen!
       }

       return;
    } else if (c == '\r') {
       vga_args.vga = (address8)(VGA_ADDRESS + vga_args.line_number * 160);
    } else if (c == '\b') {
       vga_args.vga -= 2;
       return;
    }

    *vga_args.vga = c;
    vga_args.vga++;
    *vga_args.vga = vga_args.color;
    vga_args.vga++;


    kupdate_cursor((((int)vga_args.vga - VGA_ADDRESS) / 2));
}


//======================================================================================================================
// FORMATTING
//======================================================================================================================

int kprintf(const char *format, ...)
{
    va_list args;

    int count = 0;
    const char *temp_format = format;
    // get count
    while (*temp_format) {
       if (*temp_format == '%') {
          count++;
       }
       temp_format++;
    }

    va_start(args, format);

    while (*format) {
       if (*format == '%') {
          switch (*++format) {
             case 'S': {
                // string_t
                string_t *s = va_arg(args, string_t*);

                if (!s) { goto string_err; }
                RANGE_FOR(*s, i) kputc(str_at(s, i));

                break;
             }
             case 'e': {
                ErrorInfo* err = va_arg(args, ErrorInfo*);

                kprintf("[%x, %s, %s, %d]", err->code, err->msg, err->fn, err->line);
                break;
             }
             case '%':
                kputc('%');
                break;
             case 'c':

                kputc((char)va_arg(args, int));

                break;
             case 'b': {
                int b = va_arg(args, int);                      // NOLINT

                if (b) kprint("true");
                else kprint("false");

                break;
             }
             case 's':

                kprint(va_arg(args, char *));

                break;
             case 'i':     // intentional
             case 'd': {
                char temp_si[12];

                itoa(va_arg(args, int), temp_si);
                kprint(temp_si);

                break;
             }
             case 'u': {
                char temp_su[11];

                uitoa(va_arg(args, unsigned int), temp_su);
                kprint(temp_su);

                break;
             }
             case 'p':           // intentional
             case 'x': {
                char temp_sx[11];

                xtoa(va_arg(args, unsigned int), temp_sx);
                kprint(temp_sx);

                break;
             }
             case 'l':
                switch (*++format) {
                   case 'u': {
                      // NOLINT - placeholder temporarily
                      char temp_slu[21];

                      lutoa(va_arg(args, uint64_t), temp_slu);
                      kprint(temp_slu);

                      break;
                   }
                case 'd':
                case 'i': {
                      char temp_sli[21];

                      litoa(va_arg(args, int64_t), temp_sli);
                      kprint(temp_sli);

                      break;
                   }
                   case 'x': {
                      char temp_slx[21];

                      litoa(va_arg(args, int64_t), temp_slx);
                      kprint(temp_slx);

                      break;
                   }
                   default:
                      goto stop;
                }
                break;
             case 'f':
             default:
                stop:
                va_end(args);
                THROW((ErrorInfo){
                   .code = STD_BAD_FORMAT,
                   .msg = get_err_msg(STD_BAD_FORMAT),
                   .fn = __func__,
                   .line = __LINE__
                });

                string_err:
                va_end(args);
                THROW((ErrorInfo){
                   .code = STD_BAD_REFERENCE,
                   .msg = get_err_msg(STD_BAD_REFERENCE),
                   .fn = __func__,
                   .line = __LINE__
                });
          }
       } else {
          kputc(*format);
       }

       format++;
    }

    va_end(args);

    return count;
}


//======================================================================================================================
// CONVERSION
//======================================================================================================================

void itoa(int integer, char *string)
{
    bool skipped_zeros = false;
    int i = 0;

    if (integer & 0b10000000000000000000000000000000) {
       string[i++] = '-';
    }

    unsigned int num = (unsigned int)integer;
    if (integer < 0) num = 0 - num;


    for (int divisor = 1000000000; divisor > 0; divisor /= 10) {
       if (num / divisor != 0 || skipped_zeros) {
          skipped_zeros = true;
          string[i++] = (char)('0' + num / divisor);
          num %= divisor;
       }
    }
    string[i] = '\0';
    if (!skipped_zeros) {string[0] = '0'; string[1] = '\0';}

}

void uitoa(unsigned int uinteger, char *string)
{
    bool skipped_zeros = false;
    int i = 0;

    for (int divisor = 1000000000; divisor > 0; divisor /= 10) {
       if (uinteger / divisor != 0 || skipped_zeros) {
          skipped_zeros = true;
          string[i++] = (char)('0' + uinteger / divisor);
          uinteger %= divisor;
       }
    }
    string[i] = '\0';
    if (!skipped_zeros) {string[0] = '0'; string[1] = '\0';}
}

void xtoa(unsigned int hex, char *string)
{
    int i = 0;
    string[i++] = '0';
    string[i++] = 'x';

    for (int j = 28; j >= 0; j -= 4) {
       unsigned int nibble = (hex >> j) & 0x0F;

       if (nibble < 10) {
          string[i++] = (char)('0' + nibble);
       } else {
          string[i++] = (char)(nibble - 10 + 'A');
       }
    }

    string[i] = '\0';
}

void litoa(int64_t integer, char *string)
{
    // bool skipped_zeros = false;
    // int i = 0;
    //
    // if (integer & 0b1000000000000000000000000000000000000000000000000000000000000000) {
    //     string[i++] = '-';
    // }
    //
    // uint64_t num = (uint64_t)integer;
    // if (integer < 0) num = 0 - num;
    //
    //
    // for (uint64_t divisor = 10000000000000000000ULL; divisor > 0; divisor /= 10) {
    //     if (num / divisor != 0 || skipped_zeros) {
    //        skipped_zeros = true;
    //        string[i++] = '0' + num / divisor;
    //        num %= divisor;
    //     }
    // }
    // string[i] = '\0';
    // if (!skipped_zeros) {string[0] = '0'; string[1] = '\0';}
}

void lutoa(uint64_t uinteger, char *string)
{
    // bool skipped_zeros = false;
    // int i = 0;
    //
    // for (uint64_t divisor = 10000000000000000000ULL; divisor > 0; divisor /= 10) {
    //     if (uinteger / divisor != 0 || skipped_zeros) {
    //        skipped_zeros = true;
    //        string[i++] = '0' + uinteger / divisor;
    //        uinteger %= divisor;
    //     }
    // }
    // string[i] = '\0';
    // if (!skipped_zeros) {string[0] = '0'; string[1] = '\0';}
}

void lxtoa(uint64_t hex, char *string)
{
    int i = 0;
    string[i++] = '0';
    string[i++] = 'x';

    for (int j = 60; j >= 0; j -= 4) {
       unsigned int nibble = (hex >> j) & 0x0F;

       if (nibble < 10) {
          string[i++] = (char)('0' + nibble);
       } else {
          string[i++] = (char)(nibble - 10 + 'A');
       }
    }

    string[i] = '\0';
}

NO_THROW
int atoi(const char *s)
{
    int sign = 1;
    int result = 0;

    while (*s == ' ' || *s == '\t') s++;      // preskoči razmake

    if (*s == '-') { sign = -1; s++; }
    else if (*s == '+') { s++; }

    while (*s >= '0' && *s <= '9') {
       result = result * 10 + (*s - '0');
       s++;
    }

    return sign * result;
}

int atoi_s(const char *s)
{
    int sign = 1;
    int result = 0;

    while (*s == ' ' || *s == '\t') s++;         // skip zeroes

    size_t len = kstrlen_s(s, 20);       // get length
   if (len == 0) THROW((ErrorInfo){
      .code = STD_BAD_STRING,
      .msg = get_err_msg(STD_BAD_STRING),
      .fn = __func__,
      .line = __LINE__
   });      // throw if ("")

    if (*s == '-') {                        // check sign
       sign = -1;
       s++;
       len--;
    }
    else if (*s == '+') {
       s++;
       len--;
    }

   if (len == 0) THROW((ErrorInfo){
       .code = STD_BAD_STRING,
       .msg = get_err_msg(STD_BAD_STRING),
       .fn = __func__,
       .line = __LINE__
    });      // if len after removal of sign iz zero ("-")

    for (size_t i = 0; i < len; i++) {          // if other than numbers
       if (s[i] < '0' || s[i] > '9') {
          THROW((ErrorInfo){
             .code = STD_BAD_STRING,
             .msg = get_err_msg(STD_BAD_STRING),
             .fn = __func__,
             .line = __LINE__
          });
       }
    }

    int limit = (sign == -1) ? INT_MIN : -INT_MAX;

    while (*s >= '0' && *s <= '9') {
       int digit = *s - '0';

       // magic
       if (result < limit / 10 ||
          (result == limit / 10 && -digit < limit % 10)) {
          THROW((ErrorInfo){
             .code = STD_INTEGER_OVERFLOW,
             .msg = get_err_msg(STD_INTEGER_OVERFLOW),
             .fn = __func__,
             .line = __LINE__
          });
          }

       result = result * 10 - digit;
       s++;
    }

    return (sign == -1) ? result : -result;
}


//======================================================================================================================
// ERRORS
//======================================================================================================================

#define ERR_CASE(x) case x: return #x

const char* get_err_msg(int err)
{
    switch (err) {
       ERR_CASE(SUCCESS);

       ERR_CASE(STD_BAD_FORMAT);
       ERR_CASE(STD_BAD_STRING);
       ERR_CASE(STD_INTEGER_OVERFLOW);
       ERR_CASE(STD_OUT_OF_MEMORY);

       ERR_CASE(STR_FAILED_INIT);
       ERR_CASE(STR_INVALID_REFERENCE);
       ERR_CASE(STR_INVALID_STRING);
       ERR_CASE(STR_INVALID_INDEX);
       ERR_CASE(STR_RESIZE_TOO_SMALL);

       ERR_CASE(VEC_INVALID_REFERENCE);
       ERR_CASE(VEC_INVALID_INDEX);
       ERR_CASE(VEC_EMPTY);
       ERR_CASE(VEC_NOT_FOUND);
       ERR_CASE(VEC_ALLOCATION_FAILED);
       ERR_CASE(VEC_CAPACITY_OVERFLOW);
       ERR_CASE(VEC_INVALID_COMPARATOR);

       default:
       if (err >= _START_APPLICATION_CODES && err <= _END_APPLICATION_CODES)
          return "APPLICATION_ERROR";
       return "UNKNOWN_ERROR";
    }
}

#undef ERR_CASE