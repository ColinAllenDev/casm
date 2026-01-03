#!/usr/bin/env bash
# Compile C -> WASM
# --target=wasm32 makes clang emit WebAssembly object code
# -O2 is just for sanity; can be -O0 for debugging
# -nostdlib prevents linking against a native host libc by accident
# Note: I still link libc for malloc/memset

set -euo pipefail

mkdir -p web

clang 										\
	--target=wasm32 						\
	-O2 									\
	-ffreestanding 							\
	-fno-builtin 							\
	-nostdlib 								\
	-Wl,--no-entry 							\
	-Wl,--import-memory 					\
	-Wl,--export=get_fb_ptr 				\
	-Wl,--export=get_fb_width 				\
	-Wl,--export=get_fb_height 				\
	-Wl,--export=get_fb_bytes_per_pixel 	\
	-Wl,--export=render 					\
	main.c 									\
	-o web/index.wasm
