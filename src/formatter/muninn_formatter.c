#include <internal/muninn_formatter.h>


#include "formatter_parser.h"
#include "formatter_utility.h"
#include <string.h>

static inline size_t formatter_min_fun(size_t a, size_t b)
{
    if ( a <= b ) return a;
    else          return b;
}

bool muninn_formatter_init(muninn_formatter_t *mf, const char* pattern, size_t pattern_size)
{
    if ( mf == NULL || pattern == NULL || pattern_size == 0 ) return false;

    size_t tokens_size;
    bool   retVal = parse_pattern_string(pattern,pattern_size,mf->tokens,&tokens_size);
    if ( retVal == false ) 
    {
        return false;
    }

    mf->tokens_size = tokens_size;

    return true;
}

bool muninn_formatter_expand(muninn_formatter_t *mf, muninn_message_t mm, char *out, size_t *out_size, size_t out_maximum_size)
{
    if ( mf == NULL || out == NULL || out_maximum_size == 0 || out_size == NULL ) return false;

    *out_size = 0;

    char *backup = out;

    int bytes_counter = 0;
   
    for ( int i = 0 ; i < mf->tokens_size ; i++ )
    {
        size_t len = 0;
        muninn_formatter_token_t token = mf->tokens[i];
        switch(token.type)
        {
            case M_TEXT:
            {
                len = token.text_size;

                if ( bytes_counter + len > out_maximum_size )
                {
                    return false;
                }

                memcpy(out,token.text,len);
                bytes_counter += len ;
                out           += len ;
              
                break;
            }
            case M_FILE:
            {
                size_t available_bytes = out_maximum_size - bytes_counter;

                char *file; size_t file_len;
                char *last_slash =  strrchr(mm.file,'/');
                if (  last_slash == NULL )
                {
                    file     = mm.file;
                    file_len = mm.file_len; 
                }
                else
                {
                    file     = last_slash + 1 ;
                    file_len = (size_t)( (char *)mm.file + mm.file_len - last_slash  - 1); 
                }
                len = formatter_min_fun(file_len, token.text_size);

                if ( available_bytes < len ) return false;

                memcpy(out,file,file_len);
                
                bytes_counter   += len ;
                out             += len ;
                
                if ( token.selector == NFORMAT && len < token.text_size )
                {
                    size_t padding_size = token.text_size - len;
                    if ( insert_padding(out,available_bytes,padding_size) == false ) break;

                    bytes_counter += padding_size ;
                    out           += padding_size ;
                }
                break;
            }
            case M_FUNCTION:
            {
                len = formatter_min_fun(mm.func_len, token.text_size);

                if ( bytes_counter + len > out_maximum_size )
                {
                    return false;
                }
                
                memcpy(out,mm.func,len);
                bytes_counter += len ;
                out           += len ;
                break;
            }
            case M_LINE:
            {
                size_t written_bytes   = 0;
                size_t available_bytes = out_maximum_size - bytes_counter;
                if ( format_uint32(out,available_bytes,mm.line,&written_bytes) == false ) return false;
                
                bytes_counter   += written_bytes ;
                out             += written_bytes;
                available_bytes -= written_bytes ;

                if ( token.selector == NFORMAT && written_bytes < token.text_size )
                {
                    size_t padding_size = token.text_size - written_bytes;
                    if ( insert_padding(out,available_bytes,padding_size) == false ) break;

                    bytes_counter += padding_size ;
                    out           += padding_size ;
                }

                break;
            }
            case M_MESSAGE:
            {
                len = formatter_min_fun(mm.msg_len,token.text_size);

                if ( bytes_counter + len > out_maximum_size )
                {
                    return false;
                }

                memcpy(out,mm.msg,len);
                bytes_counter += len ;
                out           += len;
                break;
            }
            case M_PID:
            {
                size_t written_bytes   = 0;
                size_t available_bytes = out_maximum_size - bytes_counter;
                if ( format_uint32(out,available_bytes,mm.pid,&written_bytes) == false )
                {
                    return false;
                }
                bytes_counter += written_bytes;
                out           += written_bytes;
                break;
            }
            case M_SEVERITY:
            {
                size_t written_bytes   = 0;
                size_t available_bytes = out_maximum_size - bytes_counter;
                if ( format_uint8(out,available_bytes,mm.severity,&written_bytes) == false )
                {
                    return false;
                }
                bytes_counter += written_bytes;
                out           += written_bytes;
                break;
            }
            case M_THREAD_ID:
            {
                size_t written_bytes   = 0;
                size_t available_bytes = out_maximum_size - bytes_counter;
                if ( format_uint64(out,available_bytes,mm.thread_id,&written_bytes) == false )
                {
                    return false;
                }
                bytes_counter += written_bytes ;
                out           += written_bytes;
                break;
            }
            case M_TIMESTAMP:
            {
                size_t written_bytes   = 0;
                size_t available_bytes = out_maximum_size - bytes_counter;
                if ( format_uint64(out,available_bytes,mm.timestamp,&written_bytes) == false ) return false;
                
                bytes_counter   += written_bytes ;
                out             += written_bytes ;
                available_bytes -= written_bytes ;

                if ( token.selector == NFORMAT && written_bytes < token.text_size )
                {
                    size_t padding_size = token.text_size - written_bytes;
                    if ( insert_padding(out,available_bytes,padding_size) == false ) break;

                    bytes_counter += padding_size ;
                    out           += padding_size ;
                }

                break;
            }
            default: 
            {
                break;
            }
        }
    }

    *out_size = bytes_counter ;

    return true;
}