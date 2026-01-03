/* main.c - WASM module providing fixed-size RGBA framebuffer */
#include <stdint.h> // uint8_t, uint16_t, uint32_t
#include <stddef.h> // size_t 

/* Data Types */
typedef struct pixel_t { size_t x, y; } pixel_t;
typedef struct rgba_t { uint8_t r, g, b, a; } rgba_t;

// Initial framebuffer size
enum { FB_WIDTH = 256, FB_HEIGHT = 256, FB_BYTES_PER_PIXEL = 4 };

// Framebuffer is RGBA8 per pixel (stored as bytes [R,G,B,A] to match ImageData layout)
static uint8_t framebuffer[FB_WIDTH * FB_HEIGHT * FB_BYTES_PER_PIXEL];

/* C -> WASM Exports */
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

__attribute__((export_name("get_fb_bytes_per_pixel")))
uint32_t get_fb_bytes_per_pixel(void) 
{ 
	return FB_BYTES_PER_PIXEL; 
}

__attribute__((export_name("get_fb_ptr")))
uint32_t get_fb_ptr(void) 
{
	return (uint32_t)(uintptr_t)framebuffer;
}

/* Clear framebuffer RGBA pixels to color */
void fb_clear(rgba_t color) 
{
	
}

/* Draw colored pixels */
void fb_draw(rgba_t color) 
{
		
}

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
