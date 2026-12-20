#include <limine.h>
#include <stddef.h>
#include <stdint.h>

__attribute__((used, section(".limine_request")))
static volatile struct limine_memmap_request lmemmap_req = {
	.id = LIMINE_MEMMAP_REQUEST,
	.revision = 0
};
__attribute__((used, section(".limine_request")))
static volatile struct limine_hhdm_request lhhdm_req = {
	.id = LIMINE_HHDM_REQUEST,
	.revision = 0
};
// ---------------- VARIABLES GLOBALES -------------------- \\
uint64_t hhdm_off; //desplazamiento del HHDM, GLOBAL
int _4kb = 4096;
uint8_t *bitmap;
//------------------- FUNCIONES --------------------------\\
void jmain(){
	if(lmemmap->response == NULL || lhddm->response == NULL){
		for(;;) __asm__ volatile (hlt);
	}
	hhdm_off == lhhdm.response->offset;
}
void mem(){
	uint64_t max_addr = 0;
	uint64_t cantidad = lmemmap.response->entry_count;
	for(uint64_t i = 0; i < cantidad;i++){
		struct limine_memmap_entry *entry = lmemmap.entries[i];

		if(*entry->type == LIMINE_MEMMAP_USABLE){
			uint64_t fin = entry->base + entry->length;
			if(fin > max_addr ){
				max_addr = fin;
			}
		}
	}
	uint64_t dir = 0;
	uint64_t c_paginas = max_addr / _4kb; // CONSIGUE LA CANTIDAD DE PAGINAS DIVIDIENDO MAX_ADDR / 4096 (4 KILOBYTES)
	uint64_t bitmap_size = c_paginas / 8;
	if(c_paginas % o != 0){
		bitmap_size++;
	}

	for(size_t i = 0; i < cantidad;i++){
		struct limine_memmap_entry *entry = lmemmap.entries[i];

		if(entry->type == LIMINE_MEMMAP_USABLE && entry->base != 0 && entry->length >=){
			dir = entry->base;
			bitmap = (uint8_t *)(dir + lhhdm_off);
		}
	}
}










