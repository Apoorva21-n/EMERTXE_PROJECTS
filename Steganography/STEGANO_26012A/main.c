/*Name:Apoorva
Date: 30/10/2026
Description:Developed a command-line-based Image Steganography application in C to securely hide
            secret text files within BMP images using the Least Significant Bit (LSB) technique.
            Implemented encoding and decoding functionalities to embed secret data into image pixels and retrieve the 
            hidden information without visibly altering the original image. Used file handling, bitwise operations,
            command-line argument parsing, and dynamic memory concepts to perform data hiding and extraction.
*/



#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include<string.h>
#include "types.h"

OperationType check_operation_type(char *);


int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("Usage:\n");
        printf("Encoding: ./a.out -e beautiful.bmp secret.txt [stego.bmp]\n");
        printf("Decoding: ./a.out -d stego.bmp [output_file]\n");
        return 1;
    }

    if (check_operation_type(argv[1]) == e_encode)
    {
        if (argc < 4)
        {
            printf("Invalid encoding arguments\n");
            return 1;
        }

        EncodeInfo encInfo;

        if (read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            printf("Invalid encoding arguments\n");
            return 1;
        }

        if (do_encoding(&encInfo) == e_failure)
        {
            printf("Encoding failed\n");
            return 1;
        }

        printf("Encoding successful\n");
    }
    else if (check_operation_type(argv[1]) == e_decode)
    {
        if (argc < 3)
        {
            printf("Invalid decoding arguments\n");
            return 1;
        }

        DecodeInfo decInfo;

        if (read_and_validate_decode_args(argv, &decInfo) == e_failure)
        {
            printf("Invalid decoding arguments\n");
            return 1;
        }

        if (do_decoding(&decInfo) == e_failure)
        {
            printf("Decoding failed\n");
            return 1;
        }

        printf("Decoding successful\n");
    }
    else
    {
        printf("Unsupported operation\n");
        return 1;
    }

    return 0;
}


OperationType check_operation_type(char *symbol)
{
    //step 1 -> check symbol is -e or not
        // yes -> return e_encode
    // step 2 -> check symbol is -d or not
        // yes -> return e_decode
    // return e_unsupported
    if (strcmp(symbol, "-e") == 0)
    {
        return e_encode;
    }

    if (strcmp(symbol, "-d") == 0)
    {
        return e_decode;
    }

    return e_unsupported;

}
