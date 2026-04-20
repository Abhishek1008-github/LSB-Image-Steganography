#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status do_decoding(DecodeInfo *decInfo)
{
   

    /* Opening image file */
    printf("\nINFO: Opening required files\n");
    if (open_image_files(decInfo) == e_success)
    {
        printf("INFO: Opened steged_img.bmp\n");
        printf("\n-------------------"CYAN" DECODING PROCEDURE STARTED "RESET"-------------------\n\n");

        /* Skip BMP header */
        printf("INFO: Decoding Magic String Signature\n");
        if (skip_bmp_header(decInfo) == e_success)
        {
           printf("INFO:"GREEN1"Done\n"RESET);

            /* Decode magic string */
            if (decode_magic_string(decInfo) == e_success)
            {
                printf("INFO: Magic String Verified\n");
                printf("INFO:"GREEN1"Done\n"RESET);

                /* Decode extension size */
                printf("INFO: Decoding Output File Extension\n");
                if (decode_file_extn_size(decInfo) == e_success)
                {
                   printf("INFO:"GREEN1"Done\n"RESET);

                    /* Decode extension */
                    printf("INFO: Output File not mentioned. Creating decoded.txt as default\n");
                       printf("INFO: Opened decoded.txt\n");
                    if (decode_secret_file_extn(decInfo) == e_success)
                    {
                       printf("INFO:"GREEN1"Done\n"RESET);

                        /* Decode file size */
                        printf("INFO: Decoding File Size\n");
                        if (decode_secret_file_size(decInfo) == e_success)
                        {
                           printf("INFO:"GREEN1"Done\n"RESET);

                            /* Decode file data */
                            printf("INFO: Decoding File Data\n");
                            if (decode_secret_file_data(decInfo) == e_success)
                            {
                               printf("INFO:"GREEN1"Done\n"RESET);

                                fclose(decInfo->fptr_stego_image);
                                fclose(decInfo->fptr_output);

                                
                                return e_success;
                            }
                            else
                            {
                                printf("❌ ERROR: File data decoding failed\n");
                                return e_failure;
                            }
                        }
                        else
                        {
                            printf("❌ ERROR: File size decoding failed\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("❌ ERROR: File extension decoding failed\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("❌ ERROR: Extension size decoding failed\n");
                    return e_failure;
                }
            }
            else
            {
                printf("❌ ERROR: Magic string mismatch Not a stego image\n");
                return e_failure;
            }
        }
        else
        {
            printf("❌ ERROR: BMP header skipping failed\n");
            return e_failure;
        }
    }

    printf("❌ ERROR: Unable to open stego image file\n");
    return e_failure;
}


Status open_image_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname,"rb"); // Open stego image file in binary read mode
    if(decInfo->fptr_stego_image == NULL)// Check if file opened successfully
    {
        perror("fopen");    // Print system error
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);
        return e_failure;
    }
    return e_success;
}

Status skip_bmp_header(DecodeInfo *decInfo)
{
    fseek(decInfo->fptr_stego_image,54,SEEK_SET);  // Move file pointer ahead by 54 bytes
    return e_success;
}

Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic_string[3];
    char image_buffer[9];   // Buffer of 8 bits for decoding
    int i;
    for( i = 0;i<strlen(MAGIC_STRING);i++)
    {
        fread(image_buffer,8,1,decInfo->fptr_stego_image); // Read 8 bytes = 8 bits (1 character)
        magic_string[i] = decode_byte_from_lsb(image_buffer);// Decode character from 8 LSBs
    }
    magic_string[i] = '\0';
    if(strcmp(magic_string,MAGIC_STRING) ==0)    // Compare decoded value with MAGIC_STRING

    {
        printf("✅ Magic string matched.\n");
        return e_success;
        
    }
    else
    {
        printf("❌ ERROR: Magic string mismatch. This image is not stego-encoded.\n");
        return e_failure;
    }
}
char decode_byte_from_lsb(char*image_buffer)
{
    char ch = 0;

    for (int i = 0; i < 8; i++)
    {
        unsigned int bit = image_buffer[i] & 1;  // extract LSB
        ch = ch | (bit << i);                    // place it in ith position
    }
    //printf("%c ",ch);
    return ch;
    
}
Status decode_file_extn_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    fread(image_buffer,32,1,decInfo->fptr_stego_image);
    decInfo->size_of_extension = decode_int_from_lsb(image_buffer);
    //printf("%d ",decInfo->size_of_extension);
    return e_success;
}

int decode_int_from_lsb(char *image_buffer)
{
    int ch = 0;

    for (int i = 0; i < 32; i++)
    {
        unsigned int bit = (unsigned char)image_buffer[i] & 1;  // extract LSB
        ch = ch | (bit << i);                    // place it in ith position
    }
    //printf("%d ",ch);
    return ch;
    
}


Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char Extn[decInfo->size_of_extension+1];// Array for extension
    char image_buffer[8];
    int i;
    for(i = 0;i<decInfo->size_of_extension;i++) // Decode each character of extension
    {
        fread(image_buffer,8,1,decInfo->fptr_stego_image);
        Extn[i] = decode_byte_from_lsb(image_buffer);
    }
    
    Extn[i] = '\0';
    
    strcat(decInfo->output_fname,Extn);// Append extension to output filename
   
    decInfo->fptr_output = fopen(decInfo->output_fname,"w");
    if(decInfo->fptr_output== NULL)
    {
        printf("fopen failed\n");
        return e_failure;
    }

    return e_success;
}


Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char image_buffer[32];

    fread(image_buffer,32,1,decInfo->fptr_stego_image);

    decInfo->size_of_file = decode_int_from_lsb(image_buffer);

    //printf("Decoded Extn Size = %d\n", decInfo->size_of_file); // DEBUG

    return e_success;

}

Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char image_buffer[8];
    char sec_ch;

    for(int i = 0;i < decInfo->size_of_file; i++)
    {
        fread(image_buffer, 8, 1, decInfo->fptr_stego_image);
        sec_ch = decode_byte_from_lsb(image_buffer);
        fwrite(&sec_ch, sizeof(sec_ch), 1, decInfo->fptr_output);
    }
    return e_success;

}

