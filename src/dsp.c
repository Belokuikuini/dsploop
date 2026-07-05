#include "dsp.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

bool validate(header* h) {
	return 
		h -> sample_rate == 32000 &&
		h -> current_address == 0 &&
		h -> gain == 0;
}

void make_valid(header* h) {
	h -> sample_rate = 32000;
	h -> current_address = 0;
	h -> gain = 0;
}

void loop(header* h) {
	h -> loop = 1;
	h -> loop_start = 0;
	h -> loop_end = h -> nibble_count;
}

// Check if this machine is little endian
bool is_little_endian() {
	unsigned int i = 1;
	char* c = (char*) &i;

	return (*c == 1);
}

uint32_t swap_endianness(uint32_t i) {
	return 
		(i & 0x000000FF) << 24 | 
		(i & 0x0000FF00) << 8 | 
		(i & 0x00FF0000) >> 8 |
		(i & 0xFF000000) >> 24;
}

uint16_t swap_short_endianness(uint16_t i) {
	return
		(i & 0x00FF) << 8 |
		(i & 0xFF00) >> 8;
}



header* parse(char buf[sizeof(header)]) {
	header* res = malloc(sizeof(header));
	memcpy(res, buf, sizeof(header));
	// Correct endianness for data of interest : is in Big Endian
	if (is_little_endian()) {
		res -> sample_count = swap_endianness(res -> sample_count);
		res -> nibble_count = swap_endianness(res -> nibble_count);
		res -> sample_rate = swap_endianness(res -> sample_rate);
		res -> loop = swap_short_endianness(res -> loop);
		res -> loop_start = swap_endianness(res -> loop_start);
		res -> loop_end = swap_endianness(res -> loop_end);
	}
	return res;
}

void debug(header* h) {
	fprintf(stderr,
		"{\nsample_count: %u\nnibble_count: %u\nsample_rate: %u\nloop: %hu\nloop_start: %u\nloop_end: %u\n}\n",
		h -> sample_count,
		h -> nibble_count,
		h -> sample_rate,
		h -> loop,
		h -> loop_start,
		h -> loop_end
	);
}

void pre_write(header* h) {
	if (is_little_endian()) {
		h -> sample_count = swap_endianness(h -> sample_count);
		h -> nibble_count = swap_endianness(h -> nibble_count);
		h -> sample_rate = swap_endianness(h -> sample_rate);
		h -> loop = swap_short_endianness(h -> loop);
		h -> loop_start = swap_endianness(h -> loop_start);
		h -> loop_end = swap_endianness(h -> loop_end);
	}
}