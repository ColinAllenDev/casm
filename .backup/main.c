/* main.c - WASM module providing fixed-size RGBA framebuffer */
#include <stdint.h>

// Initial framebuffer size
enum { FB_WIDTH = 256, FB_HEIGHT = 256, FB_BYTES_PER_PIXEL = 4 };

// Framebuffer is RGBA8 per pixel (stored as bytes [R,G,B,A] to match ImageData layout)
static uint8_t framebuffer[FB_WIDTH * FB_HEIGHT * FB_BYTES_PER_PIXEL];

// C WASM Exports
__attribute__((export_name("get_fb_ptr")))
uint32_t get_fb_ptr(void) 
{
	return (uint32_t)(uintptr_t)framebuffer;
}

__attribute__((export_name("get_fb_bytes_per_pixel")))
uint32_t get_fb_bytes_per_pixel(void) 
{ 
	return FB_BYTES_PER_PIXEL; 
}

__attribute__((export_name("get_fb_width")))
uint32_t get_fb_width(void)
{
	return (uint32_t)FB_WIDTH;
}

__attribute__((export_name("get_fb_height")))
uint32_t get_fb_height(void)
{
	return (uint32_t)FB_HEIGHT;
}

// Render loop
__attribute__((export_name("render")))
void render(void)
{
	// Iterate over every pixel
	for (uint32_t i = 0; i < (uint32_t)(FB_WIDTH * FB_HEIGHT); i++) {
		uint32_t p = i * FB_BYTES_PER_PIXEL;
		// Clear framebuffer (set to black)
		framebuffer[p + 0] = 0; 	// R 
		framebuffer[p + 1] = 0; 	// G
		framebuffer[p + 2] = 0; 	// B
		framebuffer[p + 3] = 255; 	// A
	}

	// Center pixel
	uint32_t cx = FB_WIDTH / 2;
	uint32_t cy = FB_HEIGHT / 2;
	uint32_t idx = (cy * FB_WIDTH + cx) * FB_BYTES_PER_PIXEL;

	framebuffer[idx + 0]  = 255; 	// R
	framebuffer[idx + 1]  = 0; 		// G
	framebuffer[idx + 2]  = 0; 		// B
	framebuffer[idx + 3]  = 255; 	// A
}
