
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "decode.h"
#include "types.h"
#include "common.h"

/* Validate command-line arguments */

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    char *extn;

    if (argv[2] == NULL)
    {
        return e_failure;
    }

    extn = strrchr(argv[2], '.');

    if (extn == NULL || strcmp(extn, ".bmp") != 0)
    {
        return e_failure;
    }

    decInfo->stego_image_fname = argv[2];

    if (argv[3] != NULL)
    {
        if (strlen(argv[3]) >= sizeof(decInfo->output_fname))
        {
            return e_failure;
        }

        strcpy(decInfo->output_fname, argv[3]);
        decInfo->output_name_provided = 1;
    }
    else
    {
        decInfo->output_fname[0] = '\0';
        decInfo->output_name_provided = 0;
    }

    return e_success;
}

/* Decode one character from 8 image bytes */

static Status decode_byte_from_lsb(char *data, FILE *fptr_stego_image)
{
    unsigned char image_buffer[8];
    unsigned char ch = 0;

    if (fread(image_buffer, sizeof(char), 8, fptr_stego_image) != 8)
    {
        return e_failure;
    }

    for (int i = 0; i < 8; i++)
    {
        ch |= (image_buffer[i] & 1) << i;
    }

    *data = ch;

    return e_success;
}

/* Decode an integer from 32 image bytes */

static Status decode_size_from_lsb(int *size, FILE *fptr_stego_image)
{
    unsigned char image_buffer[32];
    unsigned int value = 0;

    if (fread(image_buffer, sizeof(char), 32, fptr_stego_image) != 32)
    {
        return e_failure;
    }

    for (int i = 0; i < 32; i++)
    {
        value |= ((unsigned int)(image_buffer[i] & 1)) << i;
    }

    *size = (int)value;

    return e_success;
}

/* Decode and verify the magic string */

static Status decode_magic_string(DecodeInfo *decInfo)
{
    char decoded_magic[3] = {0};

    for (int i = 0; i < 2; i++)
    {
        if (decode_byte_from_lsb(&decoded_magic[i],
                                 decInfo->fptr_stego_image) == e_failure)
        {
            return e_failure;
        }
    }

    if (strcmp(decoded_magic, MAGIC_STRING) == 0)
    {
        return e_success;
    }

    printf("ERROR: Magic string does not match.\n");

    return e_failure;
}

/* Decode the secret file extension size */

static Status decode_secret_file_extn_size(DecodeInfo *decInfo,
                                           int *extn_size)
{
    return decode_size_from_lsb(extn_size, decInfo->fptr_stego_image);
}

/* Decode the secret file extension */

static Status decode_secret_file_extn(DecodeInfo *decInfo, int extn_size)
{
    if (extn_size <= 0 ||
        extn_size >=(int) sizeof(decInfo->extn_secret_file))
    {
        return e_failure;
    }

    for (int i = 0; i < extn_size; i++)
    {
        if (decode_byte_from_lsb(&decInfo->extn_secret_file[i],
                                 decInfo->fptr_stego_image) == e_failure)
        {
            return e_failure;
        }
    }

    decInfo->extn_secret_file[extn_size] = '\0';

    return e_success;
}

/* Decode the secret file size */

static Status decode_secret_file_size(DecodeInfo *decInfo)
{
    return decode_size_from_lsb(&decInfo->size_secret_file,
                                decInfo->fptr_stego_image);
}

/* Decode the secret file contents */

static Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char ch;

    for (int i = 0; i < decInfo->size_secret_file; i++)
    {
        if (decode_byte_from_lsb(&ch, decInfo->fptr_stego_image) == e_failure)
        {
            return e_failure;
        }

        if (fwrite(&ch, sizeof(char), 1, decInfo->fptr_output) != 1)
        {
            return e_failure;
        }
    }

    return e_success;
}

/* Main decoding function */

Status do_decoding(DecodeInfo *decInfo)
{
    int extn_size;

    /* Step 1: Open stego image */

    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    if (decInfo->fptr_stego_image == NULL)
    {
        perror("fopen");
        return e_failure;
    }

    /* Step 2: Skip the 54-byte BMP header */

    if (fseek(decInfo->fptr_stego_image, 54, SEEK_SET) != 0)
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    /* Step 3: Decode and verify magic string */

    if (decode_magic_string(decInfo) == e_failure)
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    /* Step 4: Decode extension size */

    if (decode_secret_file_extn_size(decInfo, &extn_size) == e_failure)
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    /* Step 5: Decode extension */

    if (decode_secret_file_extn(decInfo, extn_size) == e_failure)
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    /* Step 6: Decode secret file size */

    if (decode_secret_file_size(decInfo) == e_failure ||
        decInfo->size_secret_file < 0)
    {
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    /* Step 7: Choose output filename if not provided */

    if (decInfo->output_name_provided == 0)
    {
        if (snprintf(decInfo->output_fname,
                     sizeof(decInfo->output_fname),
                     "decoded%s",
                     decInfo->extn_secret_file)
            >= (int)sizeof(decInfo->output_fname))
        {
            fclose(decInfo->fptr_stego_image);
            return e_failure;
        }
    }

    /* Step 8: Open output file */

    decInfo->fptr_output = fopen(decInfo->output_fname, "wb");

    if (decInfo->fptr_output == NULL)
    {
        perror("fopen");
        fclose(decInfo->fptr_stego_image);
        return e_failure;
    }

    /* Step 9: Decode secret file data */

    Status result = decode_secret_file_data(decInfo);

    fclose(decInfo->fptr_stego_image);
    fclose(decInfo->fptr_output);

    if (result == e_failure)
    {
        printf("ERROR: Failed to decode secret file data.\n");
        return e_failure;
    }

    printf("Decoding completed successfully.\n");
    printf("Output file: %s\n", decInfo->output_fname);

    return e_success;
}
