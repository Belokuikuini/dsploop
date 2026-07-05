#include <stdbool.h>
#include <stdint.h>

// The header for a dspadpcm file
typedef struct header {
	// How many samples are in this file
	uint32_t sample_count;
	// How many adpcm nibbles are in this file
	uint32_t nibble_count;
	// The sample rate of this file. Must be 32 000
	uint32_t sample_rate;

	// Whether this file loops or not
	uint16_t loop;
	// Must be 0
	uint16_t format;

	// adpcm nibble offset at which to start the loop, if applicable
	uint32_t loop_start;
	// adpcm nibble offset at which to end the loop, if applicable
	uint32_t loop_end;

	// Must be 0
	uint32_t current_address;

	// 8 pairs of 2 signed int16_ts
	int16_t decode_coefficients[16];
	
	// Must be 0
	uint16_t gain;
	
	// Always matches first frame header
	uint16_t initial_scale;
	int16_t initial_sample_history1;
	int16_t initial_sample_history2;

	uint16_t initial_loop_context_scale;
	int16_t initial_loop_context_sample_history1;
	int16_t initial_loop_context_sample_history2;

	// Seems to be padding, never seen it be anything other than 0
	uint16_t reserved[11];
} header;

// Validates a header independently from its data according to 
// Metroid Prime files specification found on Retro Modding Wiki
bool validate(header* h);

// Forces all fields to their expected values. May have unexpected 
// consequences on sample rates
void make_valid(header* h);

// Renders a dsp file loopable, from first to last nibble
void loop(header* h);

// Parses a dsp header from a buffer
// NOTE : Allocates memory that must be freed, also type unsafe
header* parse(char buf[sizeof(header)]);

// Prints the data from a header into standard error for debugging purposes
void debug(header* h);

// Prepares header for writing (i.e, switches to big endian)
void pre_write(header *h);