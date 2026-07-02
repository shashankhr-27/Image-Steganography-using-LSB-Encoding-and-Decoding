#include <stdio.h>
#include<string.h>
#include "common.h"
#include "encode.h"
#include "types.h"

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

uint get_file_size(FILE *fptr)
{
    uint size;
    fseek(fptr, 0, SEEK_END); // Move to end of file
    size = ftell(fptr); // Get current file pointer position (size of file)
    fseek(fptr, 0, SEEK_SET); // Move back to start of file
    return size;
    // Find the size of secret file data
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    int len = strlen(argv[2]);                                      // Check if the second argument is a .bmp file
    if (len < 4 || strcmp(&argv[2][len - 4], ".bmp") != 0)          // no -> return e_failure
    {
        printf("Error: Source image file must be .bmp\n");          // yes -> store source file name into encInfo->src_image_fname
        return e_failure;
    }
    encInfo->src_image_fname = argv[2];                             // Check secret file having extn or not
    char *dot = strrchr(argv[3], '.');                              // no -> return e_failure
    if (dot == NULL || *(dot + 1) == '\0')                          
    {
        printf("Error: Secret file must have valid extension\n");
        return e_failure;
    }
    encInfo->secret_fname = argv[3];    
    strcpy(encInfo->extn_secret_file, dot); 
    if (argv[4] != NULL)                                            // check optional file is passed or not
    {
        int slen = strlen(argv[4]);
        if (slen < 4 || strcmp(&argv[4][slen - 4], ".bmp") != 0)   
        {
            printf("Error: Stego image must be .bmp\n");
            return e_failure;
        }
        encInfo->stego_image_fname = argv[4];
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }
    return e_success;
    
    //step1 -> check source file name having .bmp present or not
            // no -> return e_failure
            // yes -> store source file name into encInfo->src_image_fname
    //step2 -> check secret file having extn or not
            // no -> return e_failure
            // yes -> store secret file name into encInfo->src_image_fname
    // step3 -> check optional file is passed or not
            // yes -> check the file having .bmp or not
                    // no -> return e_failure
                    //yes -> store the file name into encInfo->stego_image_fname
            // no -> store default name to encInfo->stego_image_fname = "stego.bmp";
    //step4 -> return e_success

}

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
    printf("Source image file opened successfully\n");
    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

        return e_failure;
    }
    printf("Secret file opened successfully\n");

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

        return e_failure;
    }
    printf("Stego image file opened successfully\n");
    // No failure return e_success
    return e_success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    // Find the size of secret file data
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    // Find the size of secret file data
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    // Check if the image has enough capacity to hold the secret data
    uint required_capacity = 16 + 32 + 32 + 32 + 54 + (encInfo->size_secret_file * 8);
    // required_capacity = size of magic string + size of secret file extension size + size of secret file extension + size of secret file size + size of bmp header + size of secret file data
    if(encInfo->image_capacity > required_capacity)
    {        
        printf("Image has sufficient capacity for encoding\n");
        return e_success;
    }
    else
    {       
        printf("Image does not have sufficient capacity for encoding\n");
        return e_failure;
    }   
    // step1 -> encInfo->image_capacity =get_image_size_for_bmp(source_file_pointer)

    // step2 -> find secret file size encInfo -> size_secret_file = get_file_size(secret file pointer)

    // step3 -> compare encInfo->image_capacity > 16 + 32 + 32 + 32 + 54 + (encInfo -> size_secret_file * 8)
            //yes -> return e_success
           // no -> return e_failure
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char buffer[54];
    rewind(fptr_src_image); // Move file pointer to the start of the file
    fread(buffer, sizeof(char), 54, fptr_src_image); // Read 54 bytes from source image
    fwrite(buffer, sizeof(char), 54, fptr_dest_image); // Write the 54 bytes to stego image file
    printf("BMP header copied successfully\n");
    return e_success;
    //step1 -> rewind the file ppinter to the (0th position)start of the file.
    //step2 -> read 54 bytes from source file(use fread) and write to destination file(use fwrite)
   //step3 -> write the 54 bytes to stego image file (from buffer).
   //step4 -> return e_success.
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    char buffer[8];
    int i=0;
    while(magic_string[i] != '\0')
    {
        fread(buffer, sizeof(char), 8, encInfo->fptr_src_image); // Read 8 bytes from source image
        encode_byte_to_lsb(magic_string[i], buffer); // Encode the byte to LSB of image buffer
        fwrite(buffer, sizeof(char), 8, encInfo->fptr_stego_image); // Write the modified buffer to stego image file
        i++;
    }
    printf("Magic string encoded successfully\n");
    return e_success;
    //step1 -> read 8 bytes of buffer from source image.
    //step -> call encode_byte_to_lsb("magic_string[0]", buffer). 
    //step -> store the buffer to stego image file.
            //do this upto magic_string size type (step1 to step3) in loop.
    //return e_success.
    
}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char buffer[32];    // Buffer to hold 32 bytes of image data
    fread(buffer, sizeof(char), 32, encInfo->fptr_src_image);       // Read 32 bytes from source image
    encode_size_to_lsb(size, buffer);                               // Encode the size to LSB of image buffer
    fwrite(buffer, sizeof(char), 32, encInfo->fptr_stego_image);       // Write the modified buffer to stego image file
    printf("Secret file extension size encoded successfully\n");        // Print success message
    return e_success;   
    //step1 -> read 32 bytes of buffer from source image.
    //step2 -> call encode_size_to_lsb(size, buffer).
    //step3 -> store the buffer to stego image file.
    //return e_success.
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char buffer[8];
    int i=0;
    while(file_extn[i] != '\0')
    {
        fread(buffer, sizeof(char), 8, encInfo->fptr_src_image); // Read 8 bytes from source image
        encode_byte_to_lsb(file_extn[i], buffer); // Encode the byte to LSB of image buffer
        fwrite(buffer, sizeof(char), 8, encInfo->fptr_stego_image); // Write the modified buffer to stego image file
        i++;
    }
    printf("Secret file extension encoded successfully\n");
    return e_success;
    //step1 -> read 8 bytes of buffer from source image file.
    //step2 -> call encode_byte_to_lsb("file_extn[0]", buffer).
    //step3 -> store the buffer to stego image file.
            //do this upto size of file_extn (step1 to step3) in loop.
    //return e_success.
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer, sizeof(char), 32, encInfo->fptr_src_image);
    encode_size_to_lsb(file_size, buffer);
    fwrite(buffer, sizeof(char), 32, encInfo->fptr_stego_image);
    printf("Secret file size encoded successfully\n");
    return e_success;
    //step1 -> read 32 bytes of buffer from source image.
    //step2 -> call encode_size_to_lsb(file_size, buffer).
    //step3 -> store the buffer to stego image file.
    //return e_success.
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
        char buffer[8];
        int i=0;
        while(i < encInfo->size_secret_file)
        {
            char data_byte = fgetc(encInfo->fptr_secret); // Read a byte from secret file
            fread(buffer, sizeof(char), 8, encInfo->fptr_src_image); // Read 8 bytes from source image
            encode_byte_to_lsb(data_byte, buffer); // Encode the byte to LSB of image buffer
            fwrite(buffer, sizeof(char), 8, encInfo->fptr_stego_image); // Write the modified buffer to stego image file
            i++;
        }
        printf("Secret file data encoded successfully\n");
        return e_success;
    //step1 -> read the secret data into one data_buffer
    //step2 -> read 8 bytes of buffer from source image.
    //step3 -> call encode_byte_to_lsb("magic_string[0]", buffer). 
    //step4 -> store the buffer to stego image file.
        //repeat this upto size of secret file(step 2)
    //return e_success.
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char buffer;
    while(fread(&buffer, sizeof(char), 1, fptr_src) == 1) // Read one byte at a time until EOF
    {
        fwrite(&buffer, sizeof(char), 1, fptr_dest); // Write the byte to destination file
    }
    printf("Remaining image data copied successfully\n");
    return e_success;
    //step -> run a loop upto reaching end of the file (EOF)
    //read buffer from source image file 
    //store into stego image file
    //retrun e_success.
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for(int i=0; i<8; i++)
    {
        image_buffer[i] = (image_buffer[i] & 0xFE) | ((data >> (7 - i)) & 0x01); // Encode the bit to LSB of image buffer
    }
    return e_success;
   //logic to encode a byte of data into lsb of image buffer.
   //one byte of data can be encoded into 8 bytes of image buffer.
}

Status encode_size_to_lsb(int size, char *imageBuffer)
{
    for(int i=0; i<32; i++)
    {
        imageBuffer[i] = (imageBuffer[i] & 0xFE) | ((size >> (31 - i)) & 0x01); // Encode the bit to LSB of image buffer
    }
    return e_success;
    //logic to encode a size into lsb of image buffer.
    //one byte of data can be encoded into 8 bytes of image buffer.
}

Status do_encoding(EncodeInfo *encInfo)
{
        if(open_files(encInfo) == e_failure)
        {
            printf("Error: Unable to open files\n");
            return e_failure;
        }
        if(check_capacity(encInfo) == e_failure)
        {
            printf("Error: Insufficient image capacity for encoding\n");
            return e_failure;
        }
        if(copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
        {
            printf("Error: Failed to copy BMP header\n");
            return e_failure;
        }
        if(encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
        {
            printf("Error: Failed to encode magic string\n");
            return e_failure;
        }
        if(encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo) == e_failure)
        {            printf("Error: Failed to encode secret file extension size\n");
            return e_failure;
        }
        if(encode_secret_file_extn(encInfo->extn_secret_file, encInfo) == e_failure)
        {      
            printf("Error: Failed to encode secret file extension\n");
            return e_failure;
        }   
        if(encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
        {            printf("Error: Failed to encode secret file size\n");
            return e_failure;
        }
        if(encode_secret_file_data(encInfo) == e_failure)
        { 
            printf("Error: Failed to encode secret file data\n");
            return e_failure;
        }   
        if(copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
        { 
            printf("Error: Failed to copy remaining image data\n");
            return e_failure;
        }
        printf("Encoding successful Stego image created: %s\n", encInfo->stego_image_fname);
        return e_success;
    //step1 -> call open file(encInfo)
            // e_failure -> print error msg and return e_failure
            // e_success -> print success msg goto next step

    // step2 -> call check_capacity(encInfo)
            // e_failure -> print error msg and return e_failure
            // e_success -> print success msg goto next step
    // step3 -> call copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image)
            //print success msg goto next step
    // step4 -> call encode_magic_string(MAGIC_STRING, encInfo).
        //print success msg goto next step
    // step5 -> encode_secret_file_extn_size(strlen(encInfo->extn_secret_file), encInfo)
        //print success msg goto next step

    // step6 -> encode_secret_file_extn(encInfo->extn_secret_file, encInfo)
        //print success msg goto next step
    // step7 -> encode_secret_file_size(encInfo->size_secret_file, encInfo)
        //print success msg goto next step
    // step8 -> encode_secret_file_data(encInfo)
        //print success msg goto next step
    //step9 -> call copy_remaining_img_data(pass two file pointers[source image file function and stego.txt file]) 
        //print success msg goto next step
    //step10 -> return e_success.
}
