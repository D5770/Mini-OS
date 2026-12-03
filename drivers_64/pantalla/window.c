#include <limine.h>
#include <stdint.h>

static volatile	struct limine_framebuffer_request fb_request = {
	LIMINE_FRAMEBUFFER_REQUEST_ID,
	0,
	0
};
	uint32_t *monitor_address;
	uint64_t monitor_width;
	uint64_t monitor_height;
	uint64_t monitor_pitch;

void datos(uint64_t x, uint64_t y, uint32_t color){
	if(x < monitor_width && y < monitor_height){
		monitor_address[y * (monitor_pitch / 4) + x] = color;
	}
} // CON ESTA FUNCIÓN ALFIN SE PODRÁN ESCRIBIR LETRAS

void draw_rect(uint64_t x, uint64_t y, uint64_t alto, uint64_t ancho, uint32_t color){
	for(int f = x; f < ancho + x; f++){
		for(int c = y; c < alto + y; c++){
			monitor_address[c * (monitor_pitch / 4) + f] = color;
		}
	}
}
int ancho_r(){
	return monitor_width;
}
int alto_r(){
	return monitor_height;
}
void video(){
	if(fb_request.response != 0){
		struct limine_framebuffer *monitor = fb_request.response->framebuffers[0];
		monitor_address = (uint32_t *)monitor->address;
		monitor_width = monitor->width;
		monitor_height = monitor->height;
		monitor_pitch = monitor->pitch;
	}
}
