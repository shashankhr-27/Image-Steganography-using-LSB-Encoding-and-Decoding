/*
Documentation:
Name: Shashank HR
Date: 16th-Feb-2026
Description: This project is an Image Steganography system developed in C that hides a secret file inside a BMP image using the Least Significant Bit (LSB) method.
It embeds the secret data during encoding and extracts it back during decoding without visibly changing the image.
*/
#include <stdio.h>
#include "encode.h"
#include "decode.h"
#include <string.h>
#include "types.h"

OperationType check_operation_type(char *);

int main(int argc, char *argv[])
{
    OperationType op_type;                                                 
    op_type = check_operation_type(argv[1]);                                
    if(op_type == e_encode)                                     
    {
        EncodeInfo encInfo;
        if(read_and_validate_encode_args(argv, &encInfo) == e_failure)
        {
            printf("Error: Invalid arguments for encoding\n");
            return 1; // Exit with error code
        }
        if(do_encoding(&encInfo) == e_failure)
        {
            printf("Error: Encoding failed\n");
            return 1; // Exit with error code
        }
    }
    else if(op_type == e_decode)
    {
        if(op_type == e_decode)
        {
            DecodeInfo decodeInfo;
            if(read_and_validate_decode_args(argv, &decodeInfo) == e_failure)
            {
                printf("Error: Invalid arguments for decoding\n");      
                return 1; // Exit with error code
            }
            if(do_decoding(&decodeInfo) == e_failure)
            {
                printf("Error: Decoding failed\n");
                return 1; // Exit with error code
            }
        }
    }
    else
    {
        printf("Error: Unsupported operation type\n");
        printf("Use -e for encoding and -d for decoding\n");
        return 1; // Exit with error code
    }
    return 0; // Exit with success code

    //step1 -> check_operation_type(argv[1])
    //step2 -> check the return value == e_encode
            //declare structure variable EncodeInfo encInfo
            //--> read_and_validate_encode_args(pass command line arg, &encInfo) == e_success or e_failure
            // e_failure -> print error msg and stop the program
            // e_success -> next step.
        // call do_encoding(&encInfo);
            //e_failure -> print error msg and stop the program
            //e_success -> print success msg and stop the program
    //step3 -> return value == e_decode
            // --
    //step3 -> return value == e_unsupported
            // --> print invalid arg
            // -e -> encode
            // -d  -> decode
}


OperationType check_operation_type(char *symbol)                        // Function to check the operation type based on the command-line argument
{
    if(strcmp(symbol, "-e") == 0)                                       // If the symbol is "-e", return e_encode
    {
        return e_encode;
    }
    else if(strcmp(symbol, "-d") == 0)                                  // If the symbol is "-d", return e_decode
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;                                           // If the symbol is neither "-e" nor "-d", return e_unsupported
    }

    //step1 -> check it is -e or -d 
    // if it is -e return e_encode
    // else if it is -d rteun e_decode
    // else return e_unsuported
}
