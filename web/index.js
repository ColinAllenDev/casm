/* main.js */
async function main() {
	const fb_canvas = document.getElementById("fb-canvas");
	const ctx = fb_canvas.getContext("2d");

	// Allocate memory for framebuffer
	// 1 page = 64KiB, FB_WIDTHxFB_HEIGHTxFB_BYTES_PER_PIXEL = 256x256x4 = 262144 bytes = 4 pages
	const fb_bytes = await (await fetch("/web/index.wasm")).arrayBuffer();
	const memory = new WebAssembly.Memory({ initial: 8, maximum: 64 });

	const { instance } = await WebAssembly.instantiate(fb_bytes, { env: { memory } });

	const {
		memory: fb_memory,
		get_fb_ptr,
		get_fb_width,
		get_fb_height,
		get_fb_bytes_per_pixel,
		render
	} = instance.exports;

	const fb_width = get_fb_width();
	const fb_height = get_fb_height();
	const fb_bytes_per_pixel = get_fb_bytes_per_pixel();
	
	// Match canvas to framebuffer size so 1 canvas pixel = 1 framebuffer pixel
	fb_canvas.width = fb_width;
	fb_canvas.height = fb_height;

	const fb_ptr = get_fb_ptr();
	const byte_length = fb_width * fb_height * fb_bytes_per_pixel;
	console.log(byte_length)
	
	// Create new view into WASM memory covering the framebuffer
	const fb = new Uint8Array(memory.buffer, fb_ptr, byte_length);

	const imgData = ctx.createImageData(fb_width, fb_height);
	function frame() {
		// Render into WASM framebuffer
		render();

		// Copy WASM pixels into image data buffer and draw to canvas
		imgData.data.set(fb);
		ctx.putImageData(imgData, 0, 0);

		requestAnimationFrame(frame);
	}

	requestAnimationFrame(frame);
}

main();
