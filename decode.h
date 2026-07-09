/*
DESCRIPTION :

This header file defines the DecodeInfo structure, macros, and function prototypes required for the decoding process.
It contains declarations for extracting hidden data such as magic string, file extension, file size, and secret data from the stego image.
It ensures modular design by separating decoding logic declarations from implementation.
*/

#include <stdio.h>
#ifndef DECODE_H
#define DECODE_H

#include "types.h"//contains user defined datatypes

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _DecodeInfo
{
    char *stego_image_fname;
    FILE *fptr_stego_image;

    char *output_fname;
    FILE *fptr_output;
    char extn_secret_file[MAX_FILE_SUFFIX];
    int extn_size;
    int size_secret_file;

    char magic[20];

} DecodeInfo;

/* decoding function prototype */

/* Read and validate Encode args from argv */
Status read_and_validate_decode_args(char *argv[],DecodeInfo *decInfo);

/* Perform the decoding */
Status do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
Status open_decode_files(DecodeInfo *decInfo);

/*skip bmp header*/
Status skip_bmp_header(FILE *fptr_stego_image);

/*store magic string*/
Status decode_magic_string(char *magic_string, DecodeInfo *decInfo, int size);
/*decode size of secrete file extension*/
Status decode_secret_file_extn_size(int *extn_size,DecodeInfo *decInfo);

/* decode secret file extenstion */
Status decode_secret_file_extn(char *extn,int extn_size, DecodeInfo *decInfo);

/* decode secret file */
Status decode_secret_file_size(int *filesize, DecodeInfo *decInfo);

/* decode secret file data */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Decode function, which does the real decoding */
Status decode_data_from_image(unsigned char *data, int size, DecodeInfo *decInfo);

/*Decode byte from lsb*/
Status decode_byte_from_lsb(unsigned char  *data, unsigned  char *img_buffer);

/*Decode int from LSB*/
Status decode_int_from_lsb(int *data, FILE *fptr_stego);

#endif