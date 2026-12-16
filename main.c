#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char *argv[])
{
    EncodeInfo encInfo;
    DecodeInfo decInfo;

    if(argc < 3)
    {
        printf("Usage:\n");
        printf("./a.out -e <source.bmp> <secret.txt> [stego.bmp]\n");
        printf("./a.out -d <stego.bmp> [output.txt]\n");
        return 1;
    }

    if(strcmp(argv[1], "-e") == 0)
    {
        encInfo.src_image_fname = argv[2];
        encInfo.secret_fname = argv[3];

        if(argc >= 5)
            encInfo.stego_image_fname = argv[4];
        else
            encInfo.stego_image_fname = "stego.bmp";

        if(do_encoding(&encInfo) == e_success)
            printf("Encoding Successful\n");
        else
            printf("Encoding Failed\n");
    }
    else if(strcmp(argv[1], "-d") == 0)
    {
        decInfo.stego_image_fname = argv[2];

        if(argc >= 4)
            decInfo.output_fname = argv[3];
        else
            decInfo.output_fname = "decoded.txt";

        if(do_decoding(&decInfo) == e_success)
            printf("Decoding Successful\n");
        else
            printf("Decoding Failed\n");
    }
    else
    {
        printf("Invalid Option\n");
    }

    return 0;
}