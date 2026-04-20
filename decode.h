#ifndef DECODE_H
#define DECODE_H

#include "types.h" // Contains user defined types
#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define CYAN    "\033[1;36m"
#define MAGENTA "\033[1;35m"
#define BLUE    "\033[1;34m"
#define YELLOW  "\033[1;33m"
#define GREEN1   "\033[32m"





typedef struct _DecInfo
{
    char *stego_image_fname;
    FILE *fptr_stego_image; 
    char output_fname[100]; 
    FILE *fptr_output; 
    int size_of_extension;
    int size_of_file;
    
} DecodeInfo;

/* Decoding function prototype */

Status read_and_validate_decode_args(int argc , char *argv[], DecodeInfo *decInfo);

Status do_decoding(DecodeInfo *decInfo);

Status open_image_files(DecodeInfo *decInfo);

Status skip_bmp_header(DecodeInfo *decInfo);

Status decode_magic_string(DecodeInfo *decInfo);

char decode_byte_from_lsb(char *image_buffer);

Status decode_secret_file_extn(DecodeInfo *decInfo);

Status decode_file_extn_size(DecodeInfo *decInfo);

Status decode_secret_file_data(DecodeInfo *decInfo);

int decode_int_from_lsb(char *image_buffer);

Status decode_secret_file_size(DecodeInfo *decInfo);






#endif