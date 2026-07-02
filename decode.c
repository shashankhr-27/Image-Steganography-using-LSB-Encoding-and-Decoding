#include <stdio.h>
#include<string.h>
#include "types.h"
#include "decode.h"
#include "common.h"

// Function definitions for decoding
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decodeInfo)
{
    // Check if the second argument is a .bmp file
    int len = strlen(argv[2]);
    if (len < 4 || strcmp(&argv[2][len - 4], ".bmp") != 0)
    {
        printf("Error: Stego image file must be .bmp\n");
        return e_failure;
    }
    decodeInfo->stego_image_fname = argv[2]; 
    return e_success;    
}

Status do_decoding(DecodeInfo *decodeInfo)
{
    if(open_files_decode(decodeInfo) == e_failure)              // Open the stego image file in binary read mode
    {
        return e_failure;
    }       
    fseek(decodeInfo->fptr_stego_image, 54, SEEK_SET);          // Move the file pointer to the start of the pixel data (after the 54-byte BMP header)
    if(decode_magic_string(MAGIC_STRING, decodeInfo) == e_failure)      
    {
        printf("Magic string not found\n");
        return e_failure;
    }

    if(decode_secret_file_extn_size(decodeInfo) == e_failure)           // Decode the secret file extension size from the stego image
    {
        return e_failure;
    }   
    if(decode_secret_file_extn(decodeInfo) == e_failure)
    {
        return e_failure;
    }   

    if(decode_secret_file_size(decodeInfo) == e_failure)
    {
        return e_failure;
    }   
    sprintf(decodeInfo->secret_fname, "decoded%s", decodeInfo->extn_secret_file);

    decodeInfo->fptr_secret = fopen(decodeInfo->secret_fname, "wb");

    if(decodeInfo->fptr_secret == NULL)
    {
        return e_failure;
    }
    if(decode_secret_file_data(decodeInfo) == e_failure)
    {
        return e_failure;
    }
    printf("Decoding successful: %s created\n", decodeInfo->secret_fname);
    return e_success;
}


Status open_files_decode(DecodeInfo *decodeInfo)
{
    decodeInfo->fptr_stego_image = fopen(decodeInfo->stego_image_fname, "rb");              // Open the stego image file in binary read mode
    if(decodeInfo->fptr_stego_image == NULL)                                                // Do error handling if the file cannot be opened
    {
        printf("Error: Unable to open file %s\n", decodeInfo->stego_image_fname);           // If the file cannot be opened, print an error message and return e_failure                                                                
        return e_failure;
    }
    return e_success;
}

Status decode_magic_string(const char *magic_string, DecodeInfo *decodeInfo)
{
    char buffer[8];                         // Buffer to hold 8 bytes of image data
    char decoded[10];                       // Buffer to hold the decoded magic string (assuming max length of 10)
    int i = 0;
    while(magic_string[i] != '\0')          // Loop until the end of the magic string
    {
        fread(buffer, 1, 8, decodeInfo->fptr_stego_image);      // Read 8 bytes from the stego image
        decoded[i] = decode_byte_from_lsb(buffer);              // Decode the byte from the LSB of the image buffer and store it in the decoded string
        i++;                                                    // Increment the index to move to the next character in the magic string
    }
    decoded[i] = '\0';                                          // Null-terminate the decoded string
    if(strcmp(decoded, magic_string) != 0)                      // Compare the decoded string with the original magic string
    {
        return e_failure;
    }
    return e_success;
}

Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[32];                                                // Buffer to hold 32 bytes of image data
    fread(buffer, 1, 32, decInfo->fptr_stego_image);                // Read 32 bytes from the stego image
    decInfo->extn_size = decode_size_from_lsb(buffer);              // Decode the size from the LSB of the image buffer and store it in the extn_size field of the DecodeInfo structure
    return e_success;
}



Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char buffer[8];                                     // Buffer to hold 8 bytes of image data
    for(int i = 0; i < decInfo->extn_size; i++)         // Loop until the size of the secret file extension
    {
        fread(buffer, 1, 8, decInfo->fptr_stego_image);     // Read 8 bytes from the stego image
        decInfo->extn_secret_file[i] = decode_byte_from_lsb(buffer);        
    }
    decInfo->extn_secret_file[decInfo->extn_size] = '\0';           // Null-terminate the secret file extension string
    return e_success;
}


Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];                                            // Buffer to hold 32 bytes of image data
    fread(buffer, 1, 32, decInfo->fptr_stego_image);            // Read 32 bytes from the stego image
    decInfo->size_secret_file = decode_size_from_lsb(buffer);
    return e_success;
}



Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];                                         // Buffer to hold 8 bytes of image data
    for(long i = 0; i < decInfo->size_secret_file; i++)     // Loop until the size of the secret file data
    {
        fread(buffer, 1, 8, decInfo->fptr_stego_image);     // Read 8 bytes from the stego image

        char data = decode_byte_from_lsb(buffer);           
        fputc(data, decInfo->fptr_secret);                  // Write the decoded byte to the secret file
    }
    return e_success;
}


char decode_byte_from_lsb(char *image_buffer)
{
    char data = 0;                                      // Variable to hold the decoded byte
    for(int i = 0; i < 8; i++)                          // Loop through each of the 8 bytes in the image buffer
    {
        data = (data << 1) | (image_buffer[i] & 1);        // Shift the decoded data to the left and add the least significant bit of the current byte in the image buffer
    }
    return data;
}
int decode_size_from_lsb(char *image_buffer)                
{
    int size = 0;                               // Variable to hold the decoded size
    for(int i = 0; i < 32; i++)                 // Loop through each of the 32 bytes in the image buffer
    {
        size = (size << 1) | (image_buffer[i] & 1);         // Shift the decoded size to the left and add the least significant bit of the current byte in the image buffer
    }

    return size;
}
