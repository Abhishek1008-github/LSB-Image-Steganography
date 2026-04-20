#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) == e_success)  // Step 1: Open files
    {
        
        printf("INFO: Opened %s\n", encInfo->src_image_fname);
        printf("INFO: Opened %s\n", encInfo->secret_fname);
        printf("INFO: Opened %s\n", encInfo->stego_image_fname);
        printf("INFO:"GREEN1"Done\n\n"RESET);
        printf("-------------------"CYAN" ENCODING PROCEDURE STARTED "RESET"-------------------\n\n");

        if (check_capacity(encInfo) == e_success)// Step 2: Check if image has enough capacity
        {
            printf("\nINFO: Checking capacity to handle %s\n", encInfo->secret_fname);
            printf("INFO: Capacity OK\n");

            if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success) // Step 3: Copy BMP header (first 54 bytes)
            {
                printf("INFO: Copying Image Header\n");
                printf("INFO:"GREEN1"Done\n"RESET);

                if (encode_magic_string(MAGIC_STRING, encInfo) == e_success) // Step 4: Encode Magic String
                {
                    printf("INFO: Encoding Magic String Signature\n");
                    printf("INFO:"GREEN1"Done\n"RESET);

                    if (encode_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_success)// Step 5: Encode file extension size
                    {
                        printf("INFO: Encoding %s File Extension Size\n", encInfo->secret_fname);
                        printf("INFO:"GREEN1"Done\n"RESET);

                        if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_success) // Step 6: Encode file extension (.txt)
                        {
                            printf("INFO: Encoding %s File Extension\n", encInfo->secret_fname);
                            printf("INFO:"GREEN1"Done\n"RESET);

                            if (encode_secret_file_size(encInfo->secret_file_size, encInfo) == e_success)// Step 7: Encode file size
                            {
                                printf("INFO: Encoding %s File Size\n", encInfo->secret_fname);
                                printf("INFO:"GREEN1"Done\n"RESET);
                                

                                if (encode_secret_file_data(encInfo) == e_success)// Step 8: Encode actual secret file data
                                {
                                    printf("INFO: Encoding %s File Data\n", encInfo->secret_fname);
                                    printf("INFO:"GREEN1"Done\n"RESET);

                                    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)// Step 9: Copy remaining BMP data unchanged
                                    {
                                        printf("INFO: Copying Left Over Data\n");
                                        printf("INFO:"GREEN1"Done\n"RESET);
                                

                                        fclose(encInfo->fptr_src_image);
                                        fclose(encInfo->fptr_stego_image);
                                        return e_success;
                                    }
                                    else
                                    {
                                        printf("ERROR ❌: Copying remaining data failed.\n");
                                        return e_failure;
                                    }
                                }
                                else
                                {
                                    printf("ERROR ❌: Encoding secret file data failed.\n");
                                    return e_failure;
                                }
                            }
                            else
                            {
                                printf("ERROR ❌: Encoding secret file size failed.\n");
                                return e_failure;
                            }
                        }
                        else
                        {
                            printf("ERROR ❌: Encoding secret file extension failed.\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("ERROR ❌: Encoding file extension size failed.\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("ERROR ❌: Encoding magic string failed.\n");
                    return e_failure;
                }
            }
            else
            {
                printf("ERROR ❌: Copying BMP header failed.\n");
                return e_failure;
            }
        }
        else
        {
            printf("ERROR ❌: Capacity check failed.\n");
            return e_failure;
        }
    }
    else
    {
        printf("ERROR ❌: Opening files failed.\n");
        return e_failure;
    }
}


Status check_capacity(EncodeInfo *encInfo)
{
    //FILE*fp = fopen("secret.txt" ,"r");
    int image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    int magic_string = strlen(MAGIC_STRING);
    int extension = strlen(encInfo->extn_secret_file);
    encInfo->secret_file_size =get_file_size(encInfo->fptr_secret);// Calculate secret file size
    int Encoding_thing = (magic_string + sizeof(int) + extension + sizeof(int) + encInfo->secret_file_size) *8;  // Total bits needed = (magic + 4 + extn + 4 + data) * 8
    if(Encoding_thing<image_capacity)
        return e_success;
    else
        return e_failure;

}

uint get_file_size(FILE*fptr)
{
    if(fptr == NULL)
    {
        printf("error opening the file!");
        return 0;
    }
    fseek(fptr,0,SEEK_END); // Go to end of file
    uint file_size = ftell(fptr); // Current index = file size
    return file_size;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[100];
    fseek(fptr_src_image,0,SEEK_SET); // Move to start
    fread(header,54,1,fptr_src_image);// BMP header = 54 bytes
    fwrite(header,54,1,fptr_dest_image);
    return e_success;
}

Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
    if(encode_data_to_image(magic_string,strlen(magic_string),encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{

    char str[8];
    for(int i = 0;i<size;i++)
    {
        fread(str,8,1,fptr_src_image);
        encode_byte_to_lsb(data[i],str);
        fwrite(str,8,1,fptr_stego_image);
    }
    return e_success;
}

Status encode_file_extn_size(int size,EncodeInfo*encInfo)
{
    char image_buffer[33];
    fread(image_buffer,32,1,encInfo->fptr_src_image);
    encode_int_to_lsb(size,image_buffer);
    fwrite(image_buffer,32,1,encInfo->fptr_stego_image);
    //printf("Extension size = %d bytes\n", size); 
    return e_success;
}

Status encode_int_to_lsb(int size,char*image_buffer)
{
     for (int i = 0; i < 32; i++)
    {
        unsigned int bit = (size >> i) & 1;                    // extract ith bit
        image_buffer[i] = (image_buffer[i] & ~1) | bit;        // put that bit into LSB
    }
        return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for (int i = 0; i < 8 ; i++)
    {
        unsigned int bit = (data >> i) & 1;                    // extract ith bit
        image_buffer[i] = (image_buffer[i] & ~1) | bit;        // put that bit into LSB
    }
        return e_success;
    
}

Status encode_secret_file_extn( char *file_extn, EncodeInfo *encInfo)
{
    if(encode_data_to_image(file_extn,strlen(file_extn),encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char str[33];

    //printf("Secret file size = %ld bytes\n", file_size);  
    fread(str,32,1,encInfo->fptr_src_image);
    encode_int_to_lsb(file_size,str);
    fwrite(str,32,1,encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    int i = 0;
    char ch;
    char secret_file_data[encInfo->secret_file_size];
    fseek(encInfo->fptr_secret, 0, SEEK_SET);
    while ((ch = fgetc(encInfo->fptr_secret)) != EOF && i < encInfo->secret_file_size)
    {
        secret_file_data[i] = ch;
        i++;
    }
    if(encode_data_to_image(secret_file_data,encInfo->secret_file_size,encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    int ch;
    while ((ch = fgetc(fptr_src)) != EOF)
    {
        fputc(ch, fptr_dest);
    }
    return e_success;

}