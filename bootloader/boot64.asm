[ORG 0x7C00]
[BITS 16]

loader:
	mov [boot_drive], dl
	xor ax, ax
	mov ds, ax
	mov es, ax

	mov ah, 0x00
	mov al, 0x13
	int 0x10

	mov ax, 0x2401
	int 0x15
;// AQUI CARGO EL KERNEL
	mov ah, 0x02 ;// SUBFUNCIÓN DE LEER DISCO
	mov al, 10 ;// CUANTOS SECTORES SERÁN LEIDOS cada sector son 512 bytes
	mov ch, 0x00 ;//
	mov cl, 0x02 ;// SECTOR DEL KERNEL, EL BOOTLOADER ESTÁ EN EL 1
	mov dh, 0x00
	mov dl, [boot_drive]
	xor bx, bx
	mov es, bx
	mov bx, 0x8000
	int 0x13
;// AQUI TERMINO DE CARGAR EL KERNEL
	cli
	lgdt [gdt_descriptor]
	mov ecx, cr0
	or ecx, 1
	mov cr0, ecx

	jmp 0x08:m_32

[BITS 32]
m_32:
	mov ax, 0x10
	mov ds, ax
	mov es, ax
	mov ss, ax

	mov esp, 0x90000

tablas:
	cld
	mov edi, 0x2000
	mov ecx, 4096
	xor eax,eax
	rep stosd

	mov dword[0x2000], 0x3003
	mov dword[0x3000], 0x4003
	mov dword[0x4000], 0x5003

	mov edi, 0x5000
	mov ebx, 0x00000003
	mov ecx, 512
bucle:
	mov dword[edi], ebx
	add ebx, 0x1000
	add edi, 8
	dec ecx
	jnz bucle
penultimo:
	mov eax, 0x2000
	mov cr3, eax

	mov eax, cr4
	or eax,1 << 5
	mov cr4, eax

	mov ecx, 0xC0000080
	rdmsr
	or eax, 1 << 8
	wrmsr

	mov eax, cr0
	or eax, 1 << 31
	mov cr0, eax
gdt_64:
lgdt [gdt64_pointer]
jmp 0x08:modo_64
gdt64_start:
    dq 0x0000000000000000          ; Descriptor Nulo (obligatorio)
    dq 0x00209A0000000000          ; Código 64-bit (Bit L=1, Present=1, Exec=1)
    dq 0x0000920000000000          ; Datos 64-bit (Present=1, Read/Write=1)
gdt64_end:

gdt64_pointer:
    dw gdt64_end - gdt64_start - 1 ; Tamaño de la GDT
    dq gdt64_start                 ; Dirección de la GDT (64 bits)

[BITS 64]
modo_64:
    mov ax, 0x10                   ; Selector de Datos (0x10 = entrada 2 de la GDT)
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

	mov rsp, 0x90000
	jmp 0x8000 ;// DIRECCIÓN DONDE COPIÉ EL KERNEL

	boot_drive db 1
fin:
	hlt
	jmp fin


gdt:
	dq 0x00

	dw 0xFFFF 		;// B1-2
	dw 0x0000 		;// B3-4
	db 0x00   		;// B5
	db 10011010b	;// B6
	db 11001111b	;// B7
	db 0x00			;// B8

    dw 0xFFFF       ;// B1-2
    dw 0x0000       ;// B3-4
    db 0x00         ;// B5
    db 10010010b    ;// B6
    db 11001111b    ;// B7
    db 0x00         ;// B8
gdt_end:
gdt_descriptor:
	dw gdt_end - gdt - 1
	dd gdt

	times 510 - ($ - $$) db 0

	dw 0xAA55

