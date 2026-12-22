#include "formatter_parser.h"
#include "muninn_formatter.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

typedef struct 
{
    const char *name;
    formatter_token_type_t type;
} tag_mapping_t;

// TODO: WE CAN GENERATE THIS
static const tag_mapping_t TAG_TABLE[] = {
    {"ts",   M_TIMESTAMP},
    {"tid",  M_THREAD_ID},
    {"line", M_LINE},
    {"sev",  M_SEVERITY},
    {"pid",  M_PID},
    {"fun",  M_FUNCTION},
    {"msg",  M_MESSAGE},
    {"file", M_FILE}
};

typedef struct {
    const char *p;
    size_t rem;
} parser_t;

static inline void advance(parser_t *ctx, size_t n) {
    ctx->p   += n;
    ctx->rem -= n;
}

bool parse_token_string(parser_t *p, formatter_token_type_t *out)
{
    if ( p == NULL || p->rem == 0) return false;

    size_t len =  sizeof(TAG_TABLE) / sizeof(TAG_TABLE[0]);

    for (int i = 0 ; i < len ; i++ )
    {
        tag_mapping_t entry = TAG_TABLE[ i ];
        size_t entry_len = strlen(entry.name);
        if ( p->rem >= entry_len && strncmp( p->p, entry.name, entry_len) == 0 )
        {
            *out = entry.type;
            advance(p,entry_len);
            return true;
        }
    }

    return false;
}

bool parse_separator(parser_t *p)
{
    if ( p == NULL || p->rem == 0) return false;
    
    if ( *p->p != ',' ) return false;

    advance(p,1);
    return true;
}

bool parse_token_size(parser_t *p, size_t *out)
{
    if ( p == NULL || p->rem == 0) return false;

    char *endptr;
    long tmp = strtol(p->p,&endptr,10);

    if ( tmp > INT_MAX) return false;
    if ( tmp < 0      ) return false;

    *out = tmp;

    size_t read_bytes = (size_t)(endptr - p->p);
    advance(p,read_bytes);
    return true;
}

bool parse_token(const char *string, size_t string_size, muninn_formatter_token_t *out )
{
    if ( string == NULL || string_size == 0 || out == NULL ) return false;

    parser_t parser = {0};
    parser.p   = string;
    parser.rem = string_size;

    formatter_token_type_t token;
    if ( parse_token_string(&parser,&token) == false )    return false;

    size_t     token_size;
    selector_t selector;
    if ( *parser.p == ',' )
    {
        if ( parse_separator(&parser) == false ) return false;

        if ( parse_token_size(&parser,&token_size) == false ) return false;

        selector = NFORMAT;

    }
    else
    {
        token_size = 1024; // todo
        selector   = LEASTFITTING;
    }
    
    out->type      = token;
    out->text_size = token_size;
    out->selector  = selector;

    return true;
}

bool parse_pattern_string(const char *string, size_t string_size, muninn_formatter_token_t *out, size_t *tokens)
{
    if (string == NULL || string_size == 0 || out == NULL || tokens == NULL) return false;

    size_t i = 0;
    size_t token_counter = 0;

    while (i < string_size) 
    {
        if (token_counter >= MAX_TOKENS) return false;

        if (string[i] == '<') 
        {
            size_t tag_start = i + 1;
            while ( i < string_size && string[ i ] != '>' ) i++;

            if ( i == string_size ) return false; // '<' is not closed by any '>'

            const char *start = string + tag_start;
            size_t size = i - tag_start;
            if ( parse_token(start ,size,out + token_counter) == false ) return false;

            token_counter++;

            i++;
        } 
        else 
        {           
            size_t text_start = i;
            
            while ( i < string_size && string[i] != '<' && ( i - text_start ) < TEXT_SIZE ) i++;

            size_t size = i - text_start;
                
            strncpy(out[token_counter].text, &string[text_start], size);
            out[token_counter].text[size] = '\0';
            out[token_counter].text_size  = size;
            out[token_counter].type       = M_TEXT;
                            
            token_counter++;
            
        }
    }

    *tokens = token_counter;
    return true;
}
