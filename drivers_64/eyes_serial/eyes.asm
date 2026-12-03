;// COM1_ADDRES = 0x3F8
[BITS 64]
global incomb
incomb:
	mov dx, di
	in al, dx
	ret

global outcomb
outcomb:
	mov dx, di
	mov al, sil
	out dx, al
	ret
