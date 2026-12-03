#include <limine.h>
#include <stdint.h>
#include "font8x8_basic.h"
// IMPORT VIDEO
extern void video();
extern void draw_rect(uint64_t x,uint64_t y, uint64_t alto,uint64_t ancho, uint32_t color);
extern uint64_t ancho_r();
extern uint64_t alto_r();
extern void datos(uint64_t x, uint64_t y, uint32_t color);
// IMPORT KEYBOARD
extern unsigned char keycode();
// VARIABLES GLOBALES
uint64_t cursor_x = 0;
uint64_t cursor_y = 0;
// FUNCIONES
void print(unsigned char key){
	uint32_t color = 0xFFFFFF;

	if(key == 0)
		return;
	if(key == '\n'){
		cursor_x = 0;
		cursor_y += 10;
		return;
	}
	if(key < 32 || key > 126){
		return;
	}
	for(int f = 0; f < 8; f++){
		for(int c = 0; c < 8; c++){
			if(font8x8_basic[(uint8_t)key][f] >> c & 1){
				datos(cursor_x + c,cursor_y + f,color);
			}
		}
	}
	if(key >= 32 && key <= 126){
		cursor_x += 8;
	}
}
void borrar(unsigned char key){
	uint32_t color = 0x000000;
	if(key == '\b'){
		if(cursor_x >= 8){
			cursor_x -= 8;
			draw_rect(cursor_x,cursor_y,8,8,color);
		}
	}
}
void consola(){
	video();
	uint64_t ancho = ancho_r();
	uint64_t alto = alto_r();
	uint64_t color = 0x000000;
	draw_rect (0,0,alto,ancho,color);

	while(1){
		unsigned char key = keycode();
		print(key);
		borrar(key);
	}
}

