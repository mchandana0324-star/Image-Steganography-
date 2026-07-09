/*
DESCRIPTION :

This file implements the complete decoding process of steganography, including argument validation, file handling, and data extraction.
It retrieves the magic string, file extension, file size, and secret file data from the stego image using LSB decoding.
It reconstructs the original hidden file by creating an output file and writing the decoded data into it.
*/

#include <stdio.h>
#include "decode.h" /* user defined header fle for decoding operations */
#include "types.h"  /* user defined header file common data types and return status definitions */
#include<string.h>
#include<stdlib.h>

/* function definition for read and validating the arguements */
Status read_and_validate_decode_args(char *argv[],DecodeInfo *decInfo)
{
    //check stego.bmp
    if(argv[2] != NULL && strstr(argv[2], ".bmp") != NULL)
    {
        printf(".bmp file present\n");
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        printf(".bmp file is not present\n");
        return e_failure;
    }
    //output file handling
    if(argv[3] != NULL)
    {
        char *dot = strchr(argv[3], '.');

        if(dot != NULL)
        {
            //copy only name before '.'
            int len = dot - argv[3];
            decInfo -> output_fname = malloc(len + 1);
            strncpy(decInfo->output_fname,argv[3], len);
            decInfo->output_fname[len] = '\0';
        }
        else
        {
            decInfo->output_fname = argv[3];
        }
    }
    else
    {
        decInfo->output_fname = "output";
    }
    return e_success;
}

Status do_decoding(DecodeInfo *decInfo)
{
    printf("\n<---------- Started doing decoding ---------->\n\n");

    //open files
    if(open_decode_files(decInfo) != e_success)
    {
        printf("Error opening files\n");
        return e_failure;
    }

    //skip BMP header
    skip_bmp_header(decInfo->fptr_stego_image);

    //decode magic string
    char input_magic[20];
    printf("Enter magic string : \n");
    scanf(" %[^\n]",input_magic); //read magic string

    int magic_len;
    /* decode magic string length */
    if(decode_int_from_lsb(&magic_len, decInfo->fptr_stego_image) != e_success)
    {
        printf("Magic length decoding failed\n");
        return e_failure;
    }
    /* decode data from image */
    if(decode_data_from_image(decInfo->magic, magic_len, decInfo) != e_success)
    {
        printf("Magic string decoding failed\n");
        return e_failure;
    }
    
    decInfo->magic[magic_len] = '\0';

    //compare magic string
    if(strcmp(input_magic, decInfo->magic) != 0)
    {
        printf("Magic string mismatch\n");
        return e_failure;
    }
    printf("Magic string matched\n");

    //decode secret file extension size
    if(decode_secret_file_extn_size(&decInfo->extn_size, decInfo) != e_success)
    {
        printf("Extension size decode failed\n");
        return e_failure;
    }

    //decode secret file extension
    if(decode_secret_file_extn(decInfo->extn_secret_file,decInfo->extn_size,decInfo) != e_success)
    {
        printf("Extension decode failed\n");
        return e_failure;
    }

    //create output file(append extension)
    char final_name[100];
    sprintf(final_name, "%s%s", decInfo->output_fname,decInfo->extn_secret_file);
    decInfo->fptr_output = fopen(final_name, "wb");

    if(decInfo->fptr_output == NULL)
    {
        printf("Output file creation failed\n");
        return e_failure;
    }
    printf("output file created : %s\n",final_name);

    //Decode secret file size
    if(decode_secret_file_size(&decInfo->size_secret_file,decInfo) != e_success)
    {
        printf("File size decode failed\n");
        return e_failure;
    }

    //decode secret file data
    if(decode_secret_file_data(decInfo) != e_success)
    {
        printf("File data decode failed\n");
        return e_failure;
    }

    //printf("Decoding completed successfully\n");
    return e_success;
}

/* function definition for opening the  decode files */
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");//open stego file in read mode
    
    if(decInfo->fptr_stego_image == NULL)
    {
        printf("Error: Unable to open stego image file\n");
        return e_failure;
    }
    else
    {
        printf("Stego image file opened successfully\n");
    }
    return e_success;
}

/* function definition for skip bmp header */
Status skip_bmp_header(FILE *fptr_stego_image)
{
    fseek(fptr_stego_image, 54, SEEK_SET);
    return e_success;
}

/* function definition for decoding the magic string */
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo, int size)
{

    if(decode_data_from_image(magic_string, size, decInfo) != e_success) 
    {
        return e_failure;
    }
    magic_string[size] = '\0';
    return e_success;
}

/* function definition for decoding the byte from LSB */
Status decode_byte_from_lsb(unsigned char *data,unsigned char  *img_buffer)
{
    *data = 0;
    /* Extract each bit from LSB */
    for(int i=0; i<8; i++)
    {
        *data = *data | ((img_buffer[i] & 1) << (7-i));
    }
    return e_success;
}

/* function definition for decoding multiple data from image */
Status decode_data_from_image(unsigned char *data, int size, DecodeInfo *decInfo)
{
    unsigned char buffer[8];
    for(int i=0; i<size; i++)
    {
        fread(buffer, 8, 1, decInfo->fptr_stego_image); //reads 8 bytes

        decode_byte_from_lsb(&data[i], buffer); //call decode byte from LSB
    }
    return e_success;
}

/* Decodes 32 bit integer from LSB */
Status decode_int_from_lsb(int *data, FILE *fptr_stego)
{
    unsigned char buffer[32];
    
    //read 32 bits from lsb
    fread(buffer, 32, 1, fptr_stego);

    *data = 0;

    for(int i=0; i<32; i++)
    {
        *data = *data | ((buffer[i] & 1) << (31 - i));
    }

    return e_success;
}

/* function definition for decoding secret file extention size*/
Status decode_secret_file_extn_size(int *extn_size,DecodeInfo *decInfo)
{
    if(decode_int_from_lsb(extn_size, decInfo->fptr_stego_image) == e_success)//call decode int from LSB
    {
        //printf("Decoded extn size = %d\n", decInfo->extn_size);
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

/* function definition for decoding secret file extention */
Status decode_secret_file_extn(char *extn,int extn_size, DecodeInfo *decInfo)
{
    if(decode_data_from_image(extn, extn_size, decInfo) == e_success) //call decode data from image
    {
        extn[extn_size] = '\0';
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

/* function definition for decoding secret file size */
Status decode_secret_file_size(int *filesize, DecodeInfo *decInfo)
{
    if(decode_int_from_lsb(filesize,decInfo->fptr_stego_image) == e_success)// call decode int from LSB
    {
        //printf("Decoded file size = %d\n", decInfo->size_secret_file);
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

/* function definition for decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    unsigned char ch;

    for(int i=0; i<decInfo->size_secret_file; i++)
    {
        if(decode_data_from_image(&ch, 1, decInfo) != e_success) // call decode data from image 
        {
            return e_failure;
        }
        fwrite(&ch, 1, 1,decInfo->fptr_output);  //writes decoded byte to output file
    }
    return e_success;
}