#include <stdint.h>
#include <stddef.h>
#include "limine.h"

//IMPORTS MODULOS PRINCIPALES
extern void serial(char *);
extern void consola();
extern void video();

void kmain(void) {
// CREAR GDT64
	struct gdt_64 {
		uint16_t l_bajo;
 		uint16_t b_bajo;
		uint8_t b_media;
		uint8_t by_acceso;
		uint8_t f_limite;
		uint8_t b_alta;
	}__attribute__((packed));

	struct gdt_64 gdt_tabla[] = {
		{0x0000,0x0000,0x00,0x00,0x00,0x00},
		{0x0000,0x0000,0x00,0x9A,0x20,0x00},
		{0x0000,0x0000,0x00,0x92,0x00,0x00}
	};

	struct gdt_pointer {
		uint16_t tamano;
		uint64_t direccion;
	}__attribute__((packed));
	struct gdt_pointer pointer= {sizeof(gdt_tabla) - 1, (uint64_t) &gdt_tabla};

	asm volatile (
		"mov rax, %0\n\t"
		"lgdt [rax]\n\t"
		"push 0x08\n\t"
		"lea r11, [rip + 1f]\n\t"
		"push r11\n\t"
		"retfq\n\t"
		"1:\n\t"
		"mov ax, 0x10\n\t"
		"mov ds, ax\n\t"
		"mov es, ax\n\t"
		"mov fs, ax\n\t"
		"mov gs, ax\n\t"
		"mov ss, ax\n\t"
		 :
		 : "r"(&pointer)
		 : "rax", "r11", "memory"
	);
// ::::::::::::::::::::::: LLAMADAS A MODULOS KERNEL ::::::::::::::::::::::::
	video();
	consola();

//BUCLE PRINCIPAL
    while(1){}
}









