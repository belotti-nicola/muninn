#include <stdbool.h>
#include <stddef.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#define FIXED_UINT32_BYTES 10
#define BUFFER_SIZE 120

/*
writes uint32 on n bytes
*/
bool n_format_uint32(char *out,size_t out_size, size_t n, uint32_t value )
{
    if ( out == NULL || n == 0 || out_size == 0) return false;
    
    if ( n > out_size ) return false;

    char temp[16] = {0};
    int  temp_size = snprintf(temp, sizeof(temp), "%" PRIu32, value);
    if ( temp_size < 0 ) return false;

    if ( temp_size > n ) return false;
    
    memcpy(out,temp,(size_t)temp_size);

    if ( n > (size_t)temp_size )
    {
        size_t offset  = temp_size; 
        size_t cpy_len = n - temp_size;
        memset(out + offset,' ',cpy_len);
    }

    return true;
}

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

/*
writes uint32 uint32 on minimum with of digits
*/
bool format_uint32(char *out,size_t out_size, uint32_t value, size_t *written_bytes )
{
    if ( written_bytes == NULL ) return false;

    size_t bytes = compute_number_of_digits(value);
    if ( n_format_uint32(out,out_size,bytes,value) == false ) return false;

    *written_bytes = bytes;
    return true;
}

/*
uses FIXED_UINT32_BYTES macro for digits number
*/
bool fixed_format_uint32(char *out,size_t out_size, uint32_t value)
{
    size_t fixed_bytes = FIXED_UINT32_BYTES;
    if ( n_format_uint32(out,out_size,fixed_bytes,value) == false ) return false;

    return true;
}


int main()
{
    size_t n       = 22;
    uint32_t value = 12345;

    char buffer[BUFFER_SIZE] = {0};

    printf("Input: n bytes = %zu\n",n);
    printf("Input:  value  = %d\n",value);
    printf("\n");

    if ( n_format_uint32(buffer,BUFFER_SIZE,n,value) == false ) 
    {
        printf("Error.\n");
        return 1;
    }
    printf("Ok, n_format output  : '%.*s'\n",(int)n,buffer);

    size_t written_bytes = 0;
    if ( format_uint32(buffer,BUFFER_SIZE,value,&written_bytes) == false ) 
    {
        printf("Error.\n");
        return 1;
    }
    printf("Ok,   format output  : '%.*s'\n",(int)written_bytes,buffer);

    if ( fixed_format_uint32(buffer,BUFFER_SIZE,value) == false ) 
    {
        printf("Error.\n");
        return 1;
    }
    printf("Ok,fixed format output: '%.*s'\n",FIXED_UINT32_BYTES,buffer);

    return 0;
}