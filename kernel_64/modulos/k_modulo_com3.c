#include <stdint.h>
extern void outcomb(uint16_t port, unsigned char val);
extern int incomb(uint16_t port);
void preparar(){
	outcomb(0x3F8 + 1, 0x00);
	outcomb(0x3F8 + 3, 0x80);
	outcomb(0x3F8 + 0, 0x03);
	outcomb(0x3F8 + 1, 0x00);
	outcomb(0x3F8 + 3, 0x03);
	outcomb(0x3F8 + 2, 0xC7);
	outcomb(0x3F8 + 4, 0x0B);
}
void men(char *msg){
	int i = 0;
	while(msg[i] != '\0'){
		while((incomb(0x3F8 + 5) & 0x20) == 0){

		}
		outcomb(0x3F8, msg[i]);
		i++;
	}
}
void serial(char *texto){
	preparar();

	men(texto);
}
