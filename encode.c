#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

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

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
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

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}
uint get_file_size(FILE *fptr)
{
    fseek(fptr,0,SEEK_END);
    uint size = ftell(fptr);
    rewind(fptr);
    return size;
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];
    rewind(fptr_src_image);
    if(fread(header,1,54,fptr_src_image)!=54)
    {
        printf("Error:Unable to read BMP header\n");
        return e_failure;
    }
    if(fwrite(header,1,54,fptr_dest_image)!=54)
    {
        printf("Error:Unable to write BMP header\n");
        return e_failure;
    }
    return e_success;

}
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    int bit;
    for(int i=0;i<8;i++)
    {
        bit = (data >> (7-i)) & 1;
        image_buffer[i] =(image_buffer[i] & ~1) | bit;
    }
    return e_success;
}
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char image_buffer[8];
    for(int i=0;i<size;i++)
    {
        if((fread(image_buffer,sizeof(char),8,fptr_src_image))!=8)
        {
            return e_failure;
        }
        if((encode_byte_to_lsb(data[i],image_buffer))==e_failure)
        {
            return e_failure;
        }
        if(fwrite(image_buffer,sizeof(char),8,fptr_stego_image)!=8)
        {
            return e_failure;
        }
    }
    return e_success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    if((encode_data_to_image((char *)magic_string,2,encInfo->fptr_src_image,encInfo->fptr_stego_image ))==e_failure)
    {
    return e_failure;
    }
    return e_success;
}
Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    if((encode_data_to_image((char *)file_extn,strlen(file_extn),encInfo->fptr_src_image,encInfo->fptr_stego_image ))==e_failure)
    {
    return e_failure;
    }
    return e_success;
}
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    int bit;
    if((fread(image_buffer,sizeof(char),32,encInfo->fptr_src_image))!=32)
    {
        return e_failure;
    }
    for(int i=0;i<32;i++)
    {
     bit = (file_size >> (31-i))&1;
     image_buffer[i] = (image_buffer[i]& ~1) | bit;
    }
    if((fwrite(image_buffer,sizeof(char),32,encInfo->fptr_stego_image))!=32)
    {
        return e_failure;
    }
    return e_success;
}
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    char image_buffer[8];
    while((fread(&ch,sizeof(char),1,encInfo->fptr_secret))==1)
    {
    if((fread(image_buffer,sizeof(char),8,encInfo->fptr_src_image))!=8)
    {
        return e_failure;
    }
      if((encode_byte_to_lsb(ch,image_buffer))==e_failure)
        {
            return e_failure;
        }
    if((fwrite(image_buffer,sizeof(char),8,encInfo->fptr_stego_image))!=8)
    {
        return e_failure;
    }
}
    return e_success;

}
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while((fread(&ch,sizeof(char),1,fptr_src))==1)
    {
        if((fwrite(&ch,sizeof(char),1,fptr_dest))!=1)
        {
            return e_failure;
        }
    }
    return e_success;
}
Status check_capacity(EncodeInfo *encInfo)
{
    int required;
    int actual = get_image_size_for_bmp(encInfo->fptr_src_image);
    required = (strlen(MAGIC_STRING) * 8) + (strlen(encInfo->extn_secret_file) * 8) 
               + 32 +(encInfo->size_secret_file * 8);
    if(required <= actual)
    return e_success;
    return e_failure;
}
Status do_encoding(EncodeInfo *encInfo)
{
if(open_files(encInfo) == e_failure)
{
return e_failure;
}
encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
if(check_capacity(encInfo) == e_failure)
{
return e_failure;
}
if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
{
return e_failure;
}
if(encode_magic_string(MAGIC_STRING,encInfo) == e_failure)
{
return e_failure;
}
if(encode_secret_file_extn(encInfo->extn_secret_file,encInfo) == e_failure)
{
return e_failure;
}
if(encode_secret_file_size(encInfo->size_secret_file,encInfo) == e_failure)
{
return e_failure;
}
if(encode_secret_file_data(encInfo) == e_failure)
{
return e_failure;
}
if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image) == e_failure)
{
return e_failure;
}
return e_success;
}
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
char *ptr;
if(strstr(argv[2], ".bmp") == NULL)
{
return e_failure;
}
encInfo->src_image_fname = argv[2];
encInfo->secret_fname = argv[3];
ptr = strrchr(argv[3], '.');
if(ptr == NULL)
{
return e_failure;
}
strcpy(encInfo->extn_secret_file, ptr);
if(argv[4] != NULL)
{
encInfo->stego_image_fname = argv[4];
}
else
{
encInfo->stego_image_fname = "stego.bmp";
}
return e_success;
}

