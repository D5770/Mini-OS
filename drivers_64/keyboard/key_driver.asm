[BITS 64]
global inb
inb:
	mov dx,di
	in al, dx
	ret
