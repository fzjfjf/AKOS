[bits 32]

global outb
global inb
global inw
global outw

outb:
    mov edx, [esp + 4]                  ; get first two arguments
    mov eax, [esp + 8]

    out dx, al

    ret

inb:
    mov dx, [esp + 4]
    in al, dx
    ret


inw:
	mov dx, [esp + 4]
	in ax, dx
	ret

outw:
	mov dx, [esp + 4]
	mov ax, [esp + 8]

	out dx, ax

	ret