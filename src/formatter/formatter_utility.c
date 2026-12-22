#include "formatter_utility.h"

#include <inttypes.h>
#include <stdio.h>

#include <string.h>

size_t compute_number_of_digits(uint64_t value)
{
    size_t retVal = 0;

    do 
    {
        value /= 10;
        ++retVal;
    }
    while (value != 0);

    return retVal;
}

bool n_format_uint8( char *out, size_t out_size, size_t n, uint8_t  value)
{
    if ( out == NULL || n == 0 ) return false;

    if ( out_size < 3 ) return false;

    char temp[64];
    int len = snprintf(temp, sizeof(temp), "%" PRIu8, value);

    if ( n < len ) return false;

    char *ptr = out;
    size_t offset = n - len;

    if ( offset > 0 )
    {
        memset(ptr,' ',offset);
        ptr += offset;
    }

    strncpy(ptr,temp,len);

    return true;
}
bool n_format_uint16(char *out, size_t out_size, size_t n, uint16_t value )
{
    if ( out == NULL || n == 0 ) return false;
    
    if ( out_size < 5 ) return false;

    char temp[64];
    int len = snprintf(temp, sizeof(temp), "%" PRIu16, value);

    if ( n < len ) return false;

    char *ptr = out;
    size_t offset = n - len;

    if ( offset > 0 )
    {
        memset(ptr,' ',offset);
        ptr += offset;
    }

    strncpy(ptr,temp,len);

    return true;
}
bool n_format_uint32(char *out, size_t out_size, size_t n, uint32_t value )
{
    if ( out == NULL || n == 0 ) return false;
    
    if ( out_size < 10 ) return false;

    char temp[64];
    int len = snprintf(temp, sizeof(temp), "%" PRIu32, value);

    if ( n < len ) return false;

    char *ptr = out;
    size_t offset = n - len;

    if ( offset > 0 )
    {
        memset(ptr,' ',offset);
        ptr += offset;
    }

    strncpy(ptr,temp,len);

    return true;
    
}
bool n_format_uint64(char *out, size_t out_size, size_t n, uint64_t value )
{
    if ( out == NULL || n == 0 || out_size == 0) return false;
    
    if ( n > out_size ) return false;

    char temp[64] = {0};
    int len = snprintf(temp, sizeof(temp), "%" PRIu64, value);

    if ( len < 0 ) return false;

    if ( len > n ) return false;

    memcpy(out,temp,(size_t)len);

    if ( n > (size_t)len )
    {
        size_t offset  = len; 
        size_t cpy_len = n - len;
        memset(out + offset,' ',cpy_len);
    }

    return true;
}

bool format_uint8( char *out, size_t out_size, uint8_t  value, size_t *written)
{
    size_t digits = compute_number_of_digits((uint64_t)value);
    if ( n_format_uint8(out,out_size,digits,value) == false ) return false;

    *written = digits;
    return true;
}
bool format_uint16(char *out, size_t out_size, uint16_t value, size_t *written)
{
    size_t digits = compute_number_of_digits((uint64_t)value);
    if ( n_format_uint16(out,out_size,digits,value) == false ) return false;

    *written = digits;
    return true;
}
bool format_uint32(char *out, size_t out_size, uint32_t value, size_t *written)
{
    size_t digits = compute_number_of_digits((uint64_t)value);
    if ( n_format_uint32(out,out_size,digits,value) == false ) return false;

    *written = digits;
    return true;
}
bool format_uint64(char *out, size_t out_size, uint64_t value, size_t *written)
{
    size_t digits = compute_number_of_digits((uint64_t)value);
    if ( n_format_uint64(out,out_size,digits,value) == false ) return false;

    *written = digits;
    return true;
}

bool fixed_format_uint8( char *out,size_t out_size, uint8_t value)
{
    size_t digits = FIXED_UINT8_BYTES;
    if ( n_format_uint8(out,out_size,digits,value) == false ) return false;

    return true;
}
bool fixed_format_uint16(char *out,size_t out_size, uint16_t value)
{
    size_t digits = FIXED_UINT16_BYTES;
    if ( n_format_uint16(out,out_size,digits,value) == false ) return false;

    return true;
}
bool fixed_format_uint32(char *out,size_t out_size, uint32_t value)
{
    size_t digits = FIXED_UINT32_BYTES;
    if ( n_format_uint32(out,out_size,digits,value) == false ) return false;

    return true;
}
bool fixed_format_uint64(char *out,size_t out_size, uint64_t value)
{
    size_t digits = FIXED_UINT64_BYTES;
    if ( n_format_uint64(out,out_size,digits,value) == false ) return false;

    return true;
}

bool insert_padding(char *out, size_t out_size, size_t padding_size)
{
    if ( out_size < padding_size ) return false;

    memset( out, ' ' , padding_size );

    return true;
}