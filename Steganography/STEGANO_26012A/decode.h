
#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

typedef struct _DecodeInfo
{
    char *stego_image_fname;
    char output_fname[256];
    char extn_secret_file[32];

    FILE *fptr_stego_image;
    FILE *fptr_output;

    int size_secret_file;
    int output_name_provided;

} DecodeInfo;

/* Function prototypes */

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

Status do_decoding(DecodeInfo *decInfo);

#endif
