#include <limine.h>
#include <stddef.h>
#include <stdint.h>

__attribute__((used, section(".limine_request")))
static volatile struct limine_memmap_requests lmemmap_req = {
	.id = LIMINE_MEMMAP_REQUEST,
	.revision = 0
};
__attribute__((used, section(".limine_request")))
static volatile struct limine_hhdm_requests lhhdm_req = {
	.id = LIMINE_HHDM_REQUEST,
	.revision = 0
};
// ---------------- VARIABLES GLOBALES -------------------- 
uint64_t hhdm_off; //desplazamiento del HHDM, GLOBAL
int _4kb = 4096;
uint8_t *bitmap;
uint64_t bm_phy_addr = 0; // DIRECCION FISICA DE BITMAP
//------------------- FUNCIONES --------------------------
void mem(){
// ############### ESTO ENCUENTRA LA DIRECCION DE MEMORIA MAS ALTA ##################
	uint64_t max_addr = 0;
	uint64_t cantidad = lmemmap_req.response->entry_count;
	for(uint64_t i = 0; i < cantidad;i++){
		struct limine_memmap_entry *entry = lmemmap_req.response->entries[i];

		if(entry->type == LIMINE_MEMMAP_USABLE){
			uint64_t fin = entry->base + entry->length;
			if(fin > max_addr ){
				max_addr = fin;
			}
		}
	}
// ##############33 ESTO CONSIGUE EL TAMAÑO DEL BITMAP ##################
	uint64_t c_paginas = max_addr / _4kb; // CONSIGUE LA CANTIDAD DE PAGINAS DIVIDIENDO MAX_ADDR / 4096 (4 KILOBYTES)
	uint64_t bitmap_size = c_paginas / 8;
	if(c_paginas % 8 != 0){
		bitmap_size++;
	}

// ############### ESTO SE ENCARGA DE ENCONTRAR UNA DIRECCION DE MEMORIA PARA BITMAP ############
	for(size_t i = 0; i < cantidad;i++){
		struct limine_memmap_entry *entry = lmemmap_req.response->entries[i];

		if(entry->type == LIMINE_MEMMAP_USABLE && entry->base != 0 && entry->length >= bitmap_size){
			bm_phy_addr = entry->base;
			bitmap = (uint8_t *)(bm_phy_addr + hhdm_off);
			break;
		}
	}
// ############# PONER TOD0 EL BTIMAP EN 0XFF ################
	for(int i = 0; i < bitmap_size;i++){
		bitmap[i] = 0xFF;
	}
// ############ PONER EN 0 LAS PAGINAS LIBRES ###############
	for(uint64_t i = 0; i < cantidad;i++){
		struct limine_memmap_entry *entry = lmemmap_req.response->entries[i];
		if(entry->type != LIMINE_MEMMAP_USABLE){continue;}
		for(uint64_t i2 = entry->base;i2 < entry->base + entry->length;i2+=_4kb){
			uint64_t b_index = i2/_4kb;
			bitmap[b_index / 8] &= ~(1<<(b_index%8));
		}
	}
// ############  ESTO MARCA COMO OCUPADO LA ZONA DONDE ESTÁ EL BITMAP ####################
	uint64_t start_page = bm_phy_addr / _4kb;
 	uint64_t bm_pages = (bitmap_size + _4kb - 1) / _4kb;
	for(uint64_t i = 0; i < bm_pages;i++){
		uint64_t b_index = start_page + i;
		bitmap[b_index / 8] |= (1 <<(b_index % 8)); // MARCAR COMO OCUPADO
	}
}




void jmain(){
	if(lmemmap->response == NULL || lhddm->response == NULL){
		for(;;) __asm__ volatile ("hlt");
	}
	hhdm_off = lhhdm_req.response->offset;
	mem();
}
