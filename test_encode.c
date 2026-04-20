#include <stdio.h>
#include "encode.h"
#include "types.h"
#include <string.h>
#include "decode.h"


int main(int argc, char *argv[])
{
    
    EncodeInfo encInfo;// Structure to hold encoding information
    DecodeInfo decInfo;// Structure to hold decoding information
    uint img_size;
    
    if(argc<2)
    {
        printf("Usage: \n");
        printf(YELLOW "\nENCODING =>"RESET MAGENTA " ./lsb_steg -e <.bmp_file> <.text_file> [output file]\n"RESET);
        printf(YELLOW"DECODING =>"RESET MAGENTA "./lsb_steg -d <.bmp_file> [output file]\n\n"RESET);
         return 0;
    }
    OperationType opt = check_operation_type(argv);  // Determine if user selected encode or decode

    if(opt == e_encode)
    {
        printf(RED"\n________________ INFO: Selected ENCODING operation.________________\n\n"RESET);
        if (read_and_validate_encode_args(argc,argv, &encInfo) == e_success)
        {   
            printf(CYAN"\n✅ SUCCESS: Arguments validated successfully.\n\n"RESET);
            
             if (do_encoding(&encInfo) == e_success)
            {
                printf("\n╭────────────────────────────────────────────────────────────╮\n");
                printf(MAGENTA "│        🎯 SUCCESS: Encoding Completed Successfully!        │\n"RESET);
                printf("╰────────────────────────────────────────────────────────────╯\n");
            }
            else
            {
                printf("❌ ERROR: Encoding failed.\n");
            }

            return 1;
        }
        printf("❌ ERROR: Validation failed. Check file names or formats.\n");
    }
    else if (opt == e_decode)
{
    printf(RED"\n________________ INFO: Selected DECODING operation.________________\n\n"RESET);

    
    if (read_and_validate_decode_args(argc, argv, &decInfo) == e_success)
    {
        printf("✅ SUCCESS: Arguments validated successfully.\n");
    }
    else
    {
        printf("❌ ERROR: Validation failed. Check file names or formats.\n");
        return 1;    
    }

    
    if (do_decoding(&decInfo) == e_success)
    {
        printf("\n╭────────────────────────────────────────────────────────────╮\n");
        printf(MAGENTA "│        🔓 SUCCESS: Decoding Completed Successfully!        │\n"RESET);
        printf("╰────────────────────────────────────────────────────────────╯\n");
    }
    else
    {
        printf("❌ ERROR: decoding failed.\n");
    }

    return 0;
}



    // Test get_image_size_for_bmp
    //img_size = get_image_size_for_bmp(encInfo.fptr_src_image);
    //printf("INFO: Image size = %u\n", img_size);

    //return 0;
}

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1],"-e") == 0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1],"-d") == 0)
    {
        return e_decode;
    }
    else
    {
       return e_unsupported;
    }
}
Status read_and_validate_encode_args(int argc , char *argv[], EncodeInfo *encInfo)
{
    if(argc < 4 || argc >5)// Check argument count: must be 4 or 5
    {
        printf("❌ Error: Missing file arguments.\n");
        printf(GREEN1"\nUsage: ./a.out -e <source.bmp> <filename.txt> <output.bmp>\n\n"RESET);
        return e_failure;
    }
       char *ret = strstr(argv[2],".bmp");// Check if 2nd argument ends with ".bmp"
        if(ret == NULL)
        {
            printf("❌ Error: Source file must be a BMP image.\n");
            return e_failure;
        }
        else
        {
            if(strcmp(ret,".bmp")!=0)
            {
                printf("❌ Error: Source file must be a BMP image.\n");
                return e_failure;
        
            }
        }
    printf("✔️  YES . Source file is a BMP image .\n");
    encInfo->src_image_fname = argv[2];
    

    char *ret1 = strstr(argv[3],".txt");// Check secret text file
        if(ret1 == NULL)
        {
            printf("❌ Error:  file must be a txt file.\n");
            return e_failure;
        }
        else
        {
            if(strcmp(ret1,".txt")!=0)
            {
                printf("❌ Error:file must be a txtn file.\n");
                return e_failure;
        
            }
            encInfo->secret_fname = argv[3];
            strcpy(encInfo->extn_secret_file, ret1);
        }
    
    printf("✔️  YES . file is a txt file .\n");
    
    
    
    
   if(argv[4] == NULL)
    // If no output filename, default to "stego.bmp"
    {
        encInfo->stego_image_fname = "stego.bmp";
    }
    else
    {
        char *ret2 = strstr(argv[4],".bmp");
        if(ret2 == NULL)
        {
            printf("❌ Error:  file must be a BMP image .\n");
            return e_failure;
        }
        else
        {
            if(strcmp(ret2,".bmp")!=0)
            {
                printf("❌ Error:file must be a BMP file.\n");
                return e_failure;
            }
        }
        encInfo->stego_image_fname = argv[4];
    }
    printf("Passed file has .bmp extension\n");
    

    return e_success;
}

Status read_and_validate_decode_args(int argc , char *argv[], DecodeInfo *decInfo)
{
    if(argc < 3 || argc > 4)
    {
        printf("❌ Error: Missing file arguments.\n");
        printf(GREEN1"\nUsage: ./a.out -d <output_image.bmp> <secert_file without Extension>\n\n"RESET);
        return e_failure;
    }
        char *ret = strstr(argv[2],".bmp");
        if(ret == NULL)
        {
            printf("❌ Error: Source file must be a BMP image.\n");
            return e_failure;
        }
        else
        {
            if(strcmp(ret,".bmp")!=0)
            {
                printf("❌ Error: Source file must be a BMP image.\n");
                return e_failure;
        
            }
        }
    printf("✅  YES . Source file is a BMP image .\n");
    decInfo->stego_image_fname = argv[2];


    if (argv[3] == NULL)
    {
        strcpy(decInfo->output_fname,"output");
    }
    else
    {
        strcpy(decInfo->output_fname,argv[3]);
    }

    return e_success;
}










