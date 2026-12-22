#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <inttypes.h>

#define FORMATTING_LIST(X) \
    X(NFORMAT)             \
    X(LAZYFITTING)         \
    X(LEASTFITTING)

typedef enum formatting_t
{
#define X(name) name,
    FORMATTING_LIST(X)
#undef X
} formatting_t;

#define SELECTOR_LIST(X) \
    X(MSG)               \
    X(UINT8)             \
    X(UINT16)            \
    X(UINT32)            \
    X(UINT64)

typedef enum selector_t
{
#define X(name) name,
    SELECTOR_LIST(X)
#undef X
} selector_t;

static inline const char *selector_to_string(selector_t val)
{
    switch (val)
    {
#define X(name) case name: return #name;
        SELECTOR_LIST(X)
#undef X
        default: return "UNKNOWN_SELECTOR";
    }
}

static inline const char *formatting_to_string(formatting_t val)
{
    switch (val)
    {
#define X(name) case name: return #name;
        FORMATTING_LIST(X)
#undef X
        default: return "UNKNOWN_FORMATTING";
    }
}

#define UINT8_BYTES   3
#define UINT16_BYTES  5
#define UINT32_BYTES 10
#define UINT64_BYTES 20

#define BUFFER_SIZE 1024

typedef struct poc_data_t 
{
    formatting_t  formatting;
    selector_t    selector;
    size_t        nformat;

    const char         *m;
    uint8_t             a;
    uint16_t            b;
    uint32_t            c;
    uint64_t            d;

} poc_data_t;

static inline size_t min(size_t a, size_t b, size_t c)
{
    size_t tmp = a < b ? a : b;
    tmp = tmp < c ? tmp : c ;

    return tmp;
}

int write_uint64(uint64_t value, char *buffer, size_t buffer_size, size_t requested_digits)
{
    if ( buffer == NULL || buffer_size == 0 || requested_digits == 0 ) return -1;

    char tmp[32];
    int digits = snprintf(tmp,32, "%" PRId64, value );

    size_t cpy_len = min(requested_digits,buffer_size,digits);

    memcpy(buffer,tmp,cpy_len);    

    return (int)cpy_len;
}

bool format_uint8(char  *buffer, size_t buffer_size, uint8_t  value, size_t *written_bytes)
{
    if ( buffer == NULL ) return false;

    int ret = write_uint64((uint64_t)value,buffer,buffer_size,0);

    if ( ret < 0 || buffer_size < ret ) return false;

    if ( written_bytes != NULL ) *written_bytes = (size_t)ret;

    return true;
}
bool format_uint16(char *buffer, size_t buffer_size, uint16_t value, size_t *written_bytes)
{
    if ( buffer == NULL ) return false;

    int ret = write_uint64((uint64_t)value,buffer,buffer_size,0);

    if ( ret < 0 || buffer_size < ret ) return false;

    if ( written_bytes != NULL ) *written_bytes = (size_t)ret;

    return true;
}
bool format_uint32(char *buffer, size_t buffer_size, uint32_t value, size_t *written_bytes)
{
    if ( buffer == NULL ) return false;

    int ret = write_uint64((uint64_t)value,buffer,buffer_size,0);

    if ( ret < 0 || buffer_size < ret ) return false;

    if ( written_bytes != NULL ) *written_bytes = (size_t)ret;

    return true;
}
bool format_uint64(char *buffer, size_t buffer_size, uint64_t value, size_t *written_bytes)
{
    if ( buffer == NULL ) return false;

    int ret = write_uint64((uint64_t)value,buffer,buffer_size,0);

    if ( ret < 0 || buffer_size < ret ) return false;

    if ( written_bytes != NULL ) *written_bytes = (size_t)ret;

    return true;
}

bool generic_format(char *buffer, size_t buffer_size, poc_data_t data, size_t *written_bytes)
{
    if ( buffer == NULL || written_bytes == NULL ) return false;

    selector_t selector = data.selector;

    switch(selector)
    {
        case MSG:
        {
            size_t len   = strlen(data.m);
            size_t bytes = data.nformat < len ? data.nformat : len;
            if ( buffer_size < bytes ) return false;

            memcpy(buffer,data.m,bytes);

            *written_bytes = bytes;

            return true;
        }
        case UINT8:
        {
            return format_uint8(buffer,buffer_size,data.a,written_bytes);
        }
        case UINT16:
        {
            return format_uint16(buffer,buffer_size,data.b,written_bytes);
        }
        case UINT32:
        {
            return format_uint32(buffer,buffer_size,data.c,written_bytes);
        }
        case UINT64:
        {
            return format_uint64(buffer,buffer_size,data.d,written_bytes);
        }
        default:
        {
            return false;
        }
    }
}

static inline bool formatting_function(poc_data_t data, char *buffer, size_t buffer_size, size_t *written_bytes)
{
    if ( buffer == NULL ) return false;

    size_t written = 0;
    switch(data.formatting)
    {
        case NFORMAT:
        {
            if ( buffer_size < data.nformat ) return false;

            if ( generic_format(buffer,buffer_size,data,&written) == false ) return false;

            if ( written == data.nformat ) return true;

            char *start = buffer + written;
            size_t len  = data.nformat - written;

            memset(start,' ',len);
            
            *written_bytes = written + len;
            
            break;
        }
        case LAZYFITTING:
        {
            if ( generic_format(buffer,buffer_size,data,&written) == false ) return false;

            if ( 
                 data.selector == MSG                                || 
                (data.selector == UINT8  && written == UINT8_BYTES ) ||
                (data.selector == UINT16 && written == UINT16_BYTES) ||
                (data.selector == UINT32 && written == UINT32_BYTES) ||
                (data.selector == UINT64 && written == UINT64_BYTES)
            )  return true;

            char *start = buffer + written;
            size_t len;

            if ( data.selector == UINT8 ) len = UINT8_BYTES - written;

            if ( data.selector == UINT16) len = UINT16_BYTES - written;

            if ( data.selector == UINT32) len = UINT32_BYTES - written;

            if ( data.selector == UINT64) len = UINT64_BYTES - written;

            memset(start,' ',len);

            *written_bytes = written + len;

            break;
        }
        case LEASTFITTING:
        {
            if ( generic_format(buffer,buffer_size,data,&written) == false ) return false;

            *written_bytes = written;

            break;
        }
    }

    return true;
}

void print_poc_data_info(poc_data_t data)
{
    formatting_t format = data.formatting;
    selector_t selector = data.selector;

    printf("%s-%s ",
        selector_to_string(selector),
        formatting_to_string(data.formatting));

    if ( format == NFORMAT ) printf("(%zu bytes) ",data.nformat);

    if ( selector == MSG    ) printf("%s", data.m);
    if ( selector == UINT8  ) printf("%" PRIu8  "", data.a);
    if ( selector == UINT16 ) printf("%" PRIu16 "", data.b);
    if ( selector == UINT32 ) printf("%" PRIu32 "", data.c);
    if ( selector == UINT64 ) printf("%" PRIu64 "", data.d);


    printf("\n");
    return;
}

int main(void)
{
    /*
    char buffer[1024];
    int digits = write_uint64(-123,buffer,1024,5);
    printf("%d->%.*s\n",digits,digits,buffer);
    */

    char buffer[BUFFER_SIZE];

    poc_data_t data[] = 
    {
        {.formatting = NFORMAT,.selector = MSG,.m = "123",.nformat = 10},
        {.formatting = LEASTFITTING,.selector = MSG,.m = "123"},
        {.formatting = LAZYFITTING,.selector = MSG,.m = "123"},

        {.formatting = NFORMAT,.selector = MSG,.m = "12345678901",.nformat = 10},
        {.formatting = NFORMAT,.selector = UINT8, .a = 123,.nformat = 10},
        {.formatting = NFORMAT,.selector = UINT16,.b = 12345,.nformat = 10},
        {.formatting = NFORMAT,.selector = UINT32,.c = 1234567,.nformat = 10},
        {.formatting = NFORMAT,.selector = UINT64,.d = 12345678,.nformat = 10},

        {.formatting = LEASTFITTING,.selector = UINT8, .a = 123},
        {.formatting = LEASTFITTING,.selector = UINT16,.b = 12345},
        {.formatting = LEASTFITTING,.selector = UINT32,.c = 1234567},
        {.formatting = LEASTFITTING,.selector = UINT64,.d = 12345678},

        {.formatting = LAZYFITTING,.selector = UINT8, .a = 200},
        {.formatting = LAZYFITTING,.selector = UINT8, .a = 1},
        {.formatting = LAZYFITTING,.selector = UINT16,.b = 12345},
        {.formatting = LAZYFITTING,.selector = UINT32,.c = 1234567},
        {.formatting = LAZYFITTING,.selector = UINT64,.d = 12345678},
        
    };

    bool b;
    size_t written;
    size_t len = sizeof(data) / sizeof(poc_data_t);
    for ( size_t i = 0 ; i < len ; i++ )
    {
        poc_data_t entry = data[ i ];
        b = formatting_function(entry,buffer,BUFFER_SIZE,&written);
        if ( b == false )
        {
            printf("Error at iteration %zu.", i);
            return 1;
        }

        print_poc_data_info(entry);
        printf("%.*s.\n",(int)written,buffer);

    }

    return 0;
}