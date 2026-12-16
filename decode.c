#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "common.h"
/* Open the stego image and output file */
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    // Check whether the stego image opened successfully
    if (decInfo->fptr_stego_image == NULL)
    {
        printf("ERROR: Unable to open stego image\n");
        return e_failure;
    }

    // Open the output file in write binary mode
    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");

    // Check whether the output file opened successfully
    if (decInfo->fptr_output == NULL)
    {
        printf("ERROR: Unable to create output file\n");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    return e_success;
}
/* Decode one byte of secret data from 8 image bytes */
Status decode_byte_from_lsb(char *data, FILE *fptr_stego_image)
{
    unsigned char image_buffer[8];
    unsigned char decoded_data = 0;

    // Read 8 bytes from the stego image
    if (fread(image_buffer, 1, 8, fptr_stego_image) != 8)
    {
        printf("ERROR: Unable to read image data\n");
        return e_failure;
    }

    // Extract the LSB from each image byte
    for (int i = 0; i < 8; i++)
    {
        // Shift the previously extracted bits to the left
        decoded_data = decoded_data << 1;

        // Extract the LSB and add it to decoded_data
        decoded_data = decoded_data | (image_buffer[i] & 1);
    }

    // Store the reconstructed character
    *data = decoded_data;

    return e_success;
}
/* Decode multiple bytes of secret data from the stego image */
Status decode_data_from_image(char *data, int size, FILE *fptr_stego_image)
{
    // Loop through each character that needs to be decoded
    for (int i = 0; i < size; i++)
    {
        // Decode one character from 8 image bytes
        if (decode_byte_from_lsb(&data[i], fptr_stego_image) == e_failure)
        {
            printf("ERROR: Unable to decode data\n");
            return e_failure;
        }
    }

    return e_success;
}
/* Decode and verify the magic string */
Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic_string[3];

    // Initialize the array with null characters
    memset(magic_string, 0, sizeof(magic_string));

    // Decode the magic string from the stego image
    if (decode_data_from_image(magic_string, strlen(MAGIC_STRING),decInfo->fptr_stego_image) == e_failure)
    {
        return e_failure;
    }

    // Compare the decoded string with the original magic string
    if (strcmp(magic_string, MAGIC_STRING) == 0)
    {
        printf("INFO: Magic string verified successfully\n");
        return e_success;
    }
    else
    {
        printf("ERROR: Invalid stego image\n");
        return e_failure;
    }
}
/* Decode the secret file extension from the stego image */
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    // Create a buffer to store the decoded extension
    char extn[MAX_FILE_SUFFIX];

    // Initialize the buffer with null characters
    memset(extn, 0, sizeof(extn));

    // Decode the extension from the stego image
    if (decode_data_from_image(extn,4,decInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR: Unable to decode file extension\n");
        return e_failure;
    }

    // Copy the decoded extension into DecodeInfo structure
    strcpy(decInfo->extn_secret_file, extn);

    printf("INFO: Secret file extension: %s\n", decInfo->extn_secret_file);

    return e_success;
}
/* Decode the original secret file size from the stego image */
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char image_buffer[32];
    unsigned int size;
    if((fread(image_buffer,sizeof(char),32,decInfo->fptr_stego_image))!=32)
    {
        return e_failure;
    }
    for(int i=0;i<32;i++)
    {
     size = (size<<1) | (image_buffer[i]&1);
    }
    decInfo->size_secret_file = size;
    return e_success;
}
/* Decode the actual secret file data from the stego image */
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[1024];
    // Store the remaining number of bytes to decode
    long remaining_size = decInfo->size_secret_file;
    // Continue decoding until all secret data is recovered
    while (remaining_size > 0)
    {
        // Determine how many bytes to decode in this iteration
        int bytes_to_decode = (remaining_size > sizeof(buffer))
                              ? sizeof(buffer) : remaining_size;

        // Decode the secret data from the stego image
        if (decode_data_from_image(buffer, bytes_to_decode,
                                   decInfo->fptr_stego_image) == e_failure)
        {
            printf("ERROR: Unable to decode secret file data\n");
            return e_failure;
        }

        // Write the decoded data into the output file
        if (fwrite(buffer, 1, bytes_to_decode,
                   decInfo->fptr_output) != bytes_to_decode)
        {
            printf("ERROR: Unable to write decoded data\n");
            return e_failure;
        }

        // Update the remaining number of bytes
        remaining_size -= bytes_to_decode;
    }

    printf("INFO: Secret file data decoded successfully\n");

    return e_success;
}
/* Perform the complete decoding process */
Status do_decoding(DecodeInfo *decInfo)
{
    // Open the stego image and output file
    if (open_decode_files(decInfo) == e_failure)
    {
        return e_failure;
    }

    // Skip the 54-byte BMP header
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    // Decode and verify the magic string
    if (decode_magic_string(decInfo) == e_failure)
    {
        printf("ERROR: Magic string verification failed\n");
        return e_failure;
    }

    // Decode the secret file extension
    if (decode_secret_file_extn(decInfo) == e_failure)
    {
        return e_failure;
    }

    // Decode the original secret file size
    if (decode_secret_file_size(decInfo) == e_failure)
    {
        return e_failure;
    }

    // Decode the actual secret file data
    if (decode_secret_file_data(decInfo) == e_failure)
    {
        return e_failure;
    }

    // Close the stego image
    fclose(decInfo->fptr_stego_image);

    // Close the output file
    fclose(decInfo->fptr_output);

    printf("INFO: Decoding completed successfully\n");

    return e_success;
}
/* Read and validate decoding arguments */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    // Find the last dot in the stego image filename
    char *extn = strrchr(argv[2], '.');

    // Check whether the input image has .bmp extension
    if (extn == NULL || strcmp(extn, ".bmp") != 0)
    {
        printf("ERROR: Invalid stego image extension\n");
        return e_failure;
    }

    // Store the stego image filename
    decInfo->stego_image_fname = argv[2];

    // Check whether the user provided an output filename
    if (argv[3] != NULL)
    {
        // Store the user-provided output filename
        decInfo->output_fname = argv[3];
    }
    else
    {
        // Use the default output filename
        decInfo->output_fname = "decoded";
    }

    return e_success;
}
