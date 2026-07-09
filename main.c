/*
NAME : M CHANDANA
DATE : 04-05-2026
BATCH : 26001B
DESCRIPTION : This file contains the main function which controls encoding and decoding operations based on command-line arguments.
It validates inputs and calls the respective functions de_encoding or do_decoding.
It also includes check_operation_type to identify whether the user requested encoding or decoding.
*/

#include <stdio.h>
#include "encode.h" /* user defined header fle for encoding operations */
#include "types.h"  /* user defined header file commaon data types and return status definitions */
#include <string.h>
#include "decode.h" /* user defined header fle for decoding operations */

int main(int argc, char *argv[])
{
    OperationType op = check_operation_type(argc, argv); //Identify the operation type

    if(op == e_encode)
    {
        printf("\n\x1b[34mYou Chosen encoding\x1b[0m\n");

        EncodeInfo encInfo; //declare structure
                                                /*pass by reference*/
        if(read_and_validate_encode_args(argv, &encInfo)== e_success) //validate the arguments
        {
            printf("Read and validate successful\n");
            if(do_encoding(&encInfo) == e_success) //call do_encoding
            {
                printf("\x1b[32mEncoding Successful\x1b[0m\n\n");
                return e_success;
            }
            else
            {
                printf("\x1b[31mEncoding unSuccessful\x1b[0m\n\n");
                return e_failure;
            }
        }
        else
        {
            printf("Read and validate unsuccessful\n");
            return e_failure;
        }
    }
    
    else if(op == e_decode)
    {
        printf("\n\x1b[34mYou Chosen decoding\x1b[0m\n");

        DecodeInfo decInfo; //declare structure

        if(read_and_validate_decode_args(argv, &decInfo)== e_success) // validate the arguements
        {
            printf("Read and validate successful\n");
            if(do_decoding(&decInfo) == e_success) // call do_decoding
            {
                printf("\x1b[32mDecoding Successful\x1b[0m\n\n");
                return e_success;
            }
            else
            {
                printf("\x1b[31mDecoding unSuccessful\x1b[0m\n\n");
                return e_failure;
            }
        }
        else
        {
            printf("Read and validate unsuccessful\n");
            return e_failure;
        }
    }

    else
    {
        printf("Invalid arguments\nfor encode -> ./a.out -e beautiful.bmp secrete.txt\n");
        printf("for decoding -> ./a.out -d stego.bmp\n");
        return e_failure;
    }   
}
    /* function definition for checking the operation type*/
OperationType check_operation_type(int argc, char *argv[])
{
    if(argc < 2)
    {
        return e_unsupported;
    }
    if(strcmp(argv[1],"-e") == 0) //check for encoding
    {
        return e_encode;
    }
    else if(strcmp(argv[1],"-d") == 0) //check for decoding
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
