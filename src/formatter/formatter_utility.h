#include <stdbool.h>
#include <stddef.h>

#include <stdbool.h>
#include <stdint.h>

#define FIXED_UINT8_BYTES   3
#define FIXED_UINT16_BYTES  5
#define FIXED_UINT32_BYTES 10
#define FIXED_UINT64_BYTES 20

bool n_format_uint8(  char *out,size_t out_size, size_t n, uint8_t value  );
bool n_format_uint16( char *out,size_t out_size, size_t n, uint16_t value );
bool n_format_uint32( char *out,size_t out_size, size_t n, uint32_t value );
bool n_format_uint64( char *out,size_t out_size, size_t n, uint64_t value );

bool format_uint8( char *out,size_t out_size, uint8_t  value, size_t *written);
bool format_uint16(char *out,size_t out_size, uint16_t value, size_t *written);
bool format_uint32(char *out,size_t out_size, uint32_t value, size_t *written);
bool format_uint64(char *out,size_t out_size, uint64_t value, size_t *written);

bool fixed_format_uint8( char *out,size_t out_size,  uint8_t value);
bool fixed_format_uint16(char *out,size_t out_size, uint16_t value);
bool fixed_format_uint32(char *out,size_t out_size, uint32_t value);
bool fixed_format_uint64(char *out,size_t out_size, uint64_t value);

bool insert_padding(char *out, size_t out_size, size_t padding_size);
