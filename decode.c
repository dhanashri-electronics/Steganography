#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"

Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    if(decInfo->fptr_stego_image == NULL)
    {
        printf("ERROR: Unable to open %s\n", decInfo->stego_image_fname);
        return e_failure;
    }

    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");

    if(decInfo->fptr_output == NULL)
    {
        printf("ERROR: Unable to create %s\n", decInfo->output_fname);
        return e_failure;
    }

    return e_success;
}
Status decode_byte_from_lsb(char *image_buffer, char *data)
{
    int i;

    *data = 0;

    for(i = 0; i < 8; i++)
    {
        *data = *data << 1;
        *data = *data | (image_buffer[i] & 1);
    }

    return e_success;
}
Status decode_data_from_image(char *data, int size,
                              FILE *fptr_stego_image)
{
    char image_buffer[8];
    int i;

    for(i = 0; i < size; i++)
    {
        fread(image_buffer, 8, 1, fptr_stego_image);

        decode_byte_from_lsb(image_buffer, &data[i]);
    }

    return e_success;
}
Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic[3];

    /* Skip BMP header */
    fseek(decInfo->fptr_stego_image, 54, SEEK_SET);

    /* Decode 2 characters */
    decode_data_from_image(magic, 2, decInfo->fptr_stego_image);

    magic[2] = '\0';

    if(strcmp(magic, "#*") == 0)
    {
        return e_success;
    }

    return e_failure;
}
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    decode_data_from_image(decInfo->extn, 4,
                           decInfo->fptr_stego_image);

    decInfo->extn[4] = '\0';

    return e_success;
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char size_buffer[4];

    decode_data_from_image(size_buffer, 4,
                           decInfo->fptr_stego_image);

    decInfo->secret_file_size =
        ((unsigned char)size_buffer[0] << 24) |
        ((unsigned char)size_buffer[1] << 16) |
        ((unsigned char)size_buffer[2] << 8)  |
        (unsigned char)size_buffer[3];

    return e_success;
}
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char ch;
    long i;

    for(i = 0; i < decInfo->secret_file_size; i++)
    {
        decode_data_from_image(&ch, 1,
                               decInfo->fptr_stego_image);

        fwrite(&ch, 1, 1, decInfo->fptr_output);
    }

    return e_success;
}
Status do_decoding(DecodeInfo *decInfo)
{
    if(open_decode_files(decInfo) == e_failure)
    {
        return e_failure;
    }

    if(decode_magic_string(decInfo) == e_failure)
    {
        printf("Magic String Mismatch\n");
        return e_failure;
    }
     decode_secret_file_extn(decInfo);

    decode_secret_file_size(decInfo);

    decode_secret_file_data(decInfo);

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);

    return e_success;
}