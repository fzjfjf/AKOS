[bits 32]

global pit_isr
global gpf_isr
global keyboard_isr

extern keyboard_handler
extern pit_handler
extern gpf_handler

extern kpanic

pit_isr:
    pushad
    call pit_handler

    ; check stack bottom
    cmp esp, 0x300000
    jl pit_panic

    mov al, 0x20
    out 0x20, al
    popad
    iret

    pit_panic:
    	mov dword [0x800], pit_stack_overflow
    	call kpanic

gpf_isr:
    pushad
    call gpf_handler
    popad
    add esp, 4
    iret

keyboard_isr:
	pushad
	call keyboard_handler
	mov al, 0x20
	out 0x20, al
	popad
	iret

pit_stack_overflow: db "STACK OVERFLOW", 0