#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

typedef struct _DecodeInfo
{
    char *stego_image_fname;
    FILE *fptr_stego_image;

    char secret_fname[100];
    FILE *fptr_secret;

    char extn_secret_file[10];
    int extn_size;               
    long size_secret_file;
} DecodeInfo;


/* Read and Validate Decode args from argv */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decodeInfo);
// Perform the decoding
Status do_decoding(DecodeInfo *decodeInfo);
// Get File pointers for i/p and o/p files
Status open_files_decode(DecodeInfo *decodeInfo);
// Decode the magic string from the stego image
Status decode_magic_string(const char *magic_string, DecodeInfo *decodeInfo);
// Decode the secret file extension size from the stego image
Status decode_secret_file_extn_size(DecodeInfo *decInfo);
// Decode the secret file extension from the stego image
Status decode_secret_file_extn(DecodeInfo *decInfo);
// Decode the secret file size from the stego image
Status decode_secret_file_size(DecodeInfo *decInfo);
// Decode the secret file data from the stego image
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Core LSB decoding helpers */
// Decode a byte from the least significant bits of the image buffer
char decode_byte_from_lsb(char *image_buffer);
// Decode a size (integer) from the least significant bits of the image buffer
int decode_size_from_lsb(char *image_buffer);

#endif
