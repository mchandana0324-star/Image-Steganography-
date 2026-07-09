/*
DESCRIPTION :

This file implements the complete encoding process of steganography, including argument validation, file handling, and data embedding.
It performs LSB encoding to hide the magic string, file extension, file size, and secret file data into the BMP image.
It also ensures proper image handling by copying the header and remaining image data to generate a valid stego image.
*/

/* Header files */
#include <stdio.h>
#include "encode.h"  /* user defined header fle for encoding operations */
#include "types.h"   /* user defined header file common data types and return status definitions */
#include<string.h>

/* function definition for read and validating the arguements */
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    /*check .bmp is present or not */
    if(argv[2] != NULL && strstr(argv[2], ".bmp")!=NULL)
    {
        printf(".bmp file present\n");
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf(".bmp file not present\n");
        return e_failure;
    }
    /*check .txt is present or not */
    if(argv[3] != NULL && strstr(argv[3], ".txt")!=NULL)
    {
        printf(".txt file present\n");
        encInfo->secret_fname = argv[3];
    }
    else
    {
        printf(".txt file not present\n");
        return e_failure;
    }
    /*check .bmp is present or not */
    if(argv[4] != NULL && strstr(argv[4], ".bmp")!=NULL)
    {
        printf("Stego.bmp file present\n");
        encInfo->stego_image_fname= argv[4];
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }
    return e_success;
}

/* function defination for endoing */
Status do_encoding(EncodeInfo *encInfo)
{
    printf("\n<---------- Started doing encoding ---------->\n\n");
    if(open_files(encInfo) == e_success) // function call for opening the files
    {
        printf("All files opened successfully\n");
    }
    else
    {
        printf("All files did not opened successfully\n");
        return e_failure;
    }
    printf("Enter magic string : ");
    scanf("%[^\n]",encInfo ->magic); //reading the magic string

    /* function call for checking the capacity */
    if(check_capacity(encInfo) == e_success)
    {
        printf("Capacity checked succesfully\n");
    }
    else
    {
        printf("Capacity checked not succesfully\n");
        return e_failure;
    }
    /* function call for copying the header */
    if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success)
    {
        printf("Header copied  successfully\n");
    }
    else
    {
        printf("Header did not copied successfully\n");
        return e_failure;
    }

    int magic_len = strlen(encInfo->magic); //finding the length of magic string


    if(encode_int_to_lsb(magic_len,encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        printf("Magic length encoding failed\n");
        return e_failure;
    }
    else
    {
        printf("Magic length encoded successfuly\n");
    }

    /* function call for encoding the magic string */
    if(encode_magic_string(encInfo->magic,encInfo) == e_success)
    {
        printf("Magic string encoded successfully\n");
    }
    else
    {
        printf("Magic string not encoded successfully\n");
        return e_failure;
    }

    char *extn = strchr(encInfo->secret_fname,'.');
    
        if(extn != NULL)
        {
            int extn_size = strlen(extn); //finding the extention size length

            /* function call for encoding secret file extension size */
            if(encode_secret_file_extn_size(extn_size, encInfo) != e_success)
            {
                printf("Extension size encoding is not successfull\n");
                return e_failure;
            }

            /* function call for encoding secret file extension */
            if(encode_secret_file_extn(extn, encInfo) == e_success)
            {
                printf("Extension encoded successfully\n");
            }
            else
            {
                printf("Extension not encoded successfully\n");
                return e_failure;
            }
        }
        else
        {
            printf("No extension found\n");
            return e_failure;
        }
    /* function call for encoding secret file size */
    if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_success)
    {
        printf("Secret file size encoded successfully\n");
    }
    else
    {
        printf("Secret file size not encoded successfully\n");
        return e_failure;
    }

    rewind(encInfo->fptr_secret);//Resets the file pointer to the begening of the  file

    /* function call for encoding secret file data */
    if(encode_secret_file_data(encInfo) == e_success)
    {
        printf("Secret file data encoded successfully\n");
    }
    else
    {
        printf("Secret file data not encoded successfully\n");
        return e_failure;
    }

    /* function call for copying the remaining image data */
    if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)
    {
        printf("Remaining image data copied successfully\n");
    }
    else
    {
        printf("Remaining image data not copied successfully\n");
        return e_failure;
    }
    return e_success;
}

/* function definition for opening the files */
Status open_files(EncodeInfo *encInfo)
{
   encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb"); // open source file in read mode
   if(encInfo->fptr_src_image == NULL)
   {
    printf("Source file is not present\n");
    return e_failure;
   }
   else
   {
    printf("Source file is present\n");
   }
   encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb"); // open secret file in read mode
   if(encInfo->fptr_secret == NULL)
   {
    printf("Secret file is not present\n");
    return e_failure;
   }
   else
   {
    printf("Secret file is present\n");
   }
   encInfo->fptr_stego_image=fopen(encInfo->stego_image_fname,"wb"); //open stego file in write mode
   printf("Stego file opened\n");
   return e_success;
}

/* function definition for checking the image capacity */
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo ->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image); 
    //printf("Image capacity = %u\n",encInfo ->image_capacity);

    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    //printf("Secret file size = %lu\n",encInfo->size_secret_file);

    if(encInfo ->image_capacity  > (strlen(encInfo->magic) * 8+32+32+32+encInfo->size_secret_file*8)) //calculate the required capacity
        return e_success;
    else
        return e_failure;

} 
/* Calculates maximum data holding capacity */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    int wid , len;
    fseek(fptr_image,18,SEEK_SET); // skip first 18 bytes of BMP header

    fread(&wid,4,1,fptr_image); //read the width 

    fread(&len,4,1,fptr_image); //read the length

    return wid*len*3; //calcutes capacity 

}
/* calculate the file size */
uint get_file_size(FILE *fptr)
{
    fseek(fptr,0, SEEK_END); // moves the file pointer to the end of the file
    return ftell(fptr); //returns the current position
}

/*copy first 54 bytes of the BMP image */
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    rewind(fptr_src_image); // moves the file pointer to the begining of the file

    char buffer[54];

    fread(buffer,54,1,fptr_src_image); //reads first 54 bytes

    fwrite(buffer,1,54,fptr_dest_image); //writes header into destination
    return e_success;
}

/* function definition for encoding the magic string */
Status encode_magic_string(char *magic_string, EncodeInfo *encInfo)
{
    if(encode_data_to_image(magic_string, strlen(magic_string), encInfo) == e_success) //call encode data to image
    {
        printf("Magic encoded\n");
        return e_success;
    }
    else
    {
        printf("Magic not happend\n");
        return e_failure;
    }
}

/* function definition for encoding data to image */
Status encode_data_to_image(char *data, int size, EncodeInfo *encInfo)
{
    char buffer[8]; //creates the buffer
    for(int i=0; i < size; i++)
    {
        fread(buffer, 8, 1, encInfo->fptr_src_image); //reads 8 bytes from image 
        encode_byte_to_lsb(data[i], buffer); //encode 1 byte into lsb
        fwrite(buffer, 8, 1, encInfo->fptr_stego_image); //writes encoded data into stego image
    }

    return e_success;
}

/* encode 1 byte of data into the LSB */
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    /* Extract bits from MSB to LSB */
    for(int i = 7; i >= 0; i--) 
        image_buffer[7-i] = ((data & (1 << i)) >>  i) | (image_buffer[7-i] & 0xFE);
    return e_success;
}

/* encode 32 bits integer into the LSB */
Status encode_int_to_lsb(int data, FILE *fptr_src, FILE*fptr_dest)
{
    char buffer[32];
    fread(buffer, 32, 1,fptr_src); //read 32 bits from image

    //encode each bits
    for(int i=31; i>=0; i--)
    {
        buffer[31-i] = ((data & (1 << i)) >> i) | (buffer[31-i] & 0xFE);
    }
    fwrite(buffer, 32, 1,fptr_dest); //write to stego image
    return e_success;
}

/* function definition for encoding the secret file extention size */
Status encode_secret_file_extn_size(int ext_size, EncodeInfo *encInfo)
{
    if(encode_int_to_lsb(ext_size,encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_success) //call integer encoding
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

/* function definition for rncoding secret file extention */
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    if(encode_data_to_image((char *)file_extn, strlen(file_extn), encInfo) == e_success) //encode each character
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

/* function definition for encoding secret file size */
Status encode_secret_file_size(int file_size, EncodeInfo *encInfo)
{
    if(encode_int_to_lsb(file_size, encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_success)  //call integer encoding
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

/* function definition for encoding secret file data */
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    while(fread(&ch, 1, 1, encInfo->fptr_secret) == 1) //read 1 byte from secret file
    {
        if(encode_data_to_image(&ch, 1, encInfo) != e_success)
        {
            return e_failure;
        }
    }
    return e_success;
}

/* function definition for copying the remaining image data */
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer;
    
    while(fread(&buffer, 1, 1, fptr_src) > 0) //read byte by byte
    {
        fwrite(&buffer, 1, 1, fptr_dest);
    }
    return e_success;   
}
