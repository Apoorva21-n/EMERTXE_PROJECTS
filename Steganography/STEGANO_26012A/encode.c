#include <stdio.h>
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

uint get_file_size(FILE *fptr)
{
    // Find the size of secret file data
    fseek(fptr,0,SEEK_END);
    uint size=ftell(fptr);
    rewind(fptr);
    // return secret file size
    return size;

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
    // step 1 -> check argv[2] is having .bmp or not
        //yes -> store the file name into encInfo -> src_image_fname = argv[2]
        //no - > return e_failure

    // step 2 -> check argv[3] is having extn there or not 
        // yes - > store the file name into encInfo -> secret_fname = argv[3]
        // no -> return e_failure
    // step 3 -> check argv[4] is NULL or not
        //yes -> check argv[4] is having .bmp or not
                //yes -> store the file name into encInfo -> stego_image_fname = argv[4]
                //no - > return e_failure
        
        //no -> store default name the encInfo -> stego_image_fname = "stego.bmp"

    // return e_success;

    if (strstr(argv[2], ".bmp") != NULL)
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        return e_failure;
    }

    if (strrchr(argv[3], '.') != NULL)
    {
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file,strrchr(argv[3], '.'));
    }
    else
    {
        return e_failure;
    }

    if (argv[4] != NULL)
    {
        if (strstr(argv[4], ".bmp") != NULL)
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            return e_failure;
        }
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }

    return e_success;


}

Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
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
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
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

Status check_capacity(EncodeInfo *encInfo)
{
    // Magic                 = 2 × 8 = 16
    // Extension size        = 4 × 8 = 32
    // Extension             = 4 × 8 = 32
    // Secret size           = 4 × 8 = 32
    // Secret data           = 9 × 8 = 72

    //step 1 -> encInfo -> image_capacity = call get_image_size_for_bmp(encoInfo -> fptr_src_image)

    //step 2 -> encInfo -> size_secret_file = call get_file_size(encInfo -> fptr_secret)

    //step 3 -> check encInfo -> image_capacity > 16 + 32 + (strlen(encInfo -> extn_secret_file) * 8) + 32 + (encInfo -> size_secret_file * 8)
                //t -> return e_success;
                //f -> return e_failure
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    if (encInfo->image_capacity >= 16 + 32 +
        (strlen(encInfo->extn_secret_file) * 8) +
        32 + (encInfo->size_secret_file * 8))
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
   
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    // step 1 -> rewind source file pointer
    // declare one character buffer of size 54

    // step 2 -> read 54 bytes from source file fread()

    // step 3 -> write 54 bytes to dest file fwrite()

    // return e_success

    rewind(fptr_src_image);

    char buffer[54];

    fread(buffer, sizeof(char), 54, fptr_src_image);

    fwrite(buffer, sizeof(char), 54, fptr_dest_image);

    return e_success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
     char buffer[8];

    for(size_t i=0;i<strlen(magic_string);i++)
    {
        //step 1 -> read 8 bytes from source file
        fread(buffer,sizeof(char),8,encInfo->fptr_src_image);
        //step 2 -> call encode_byte_to_lsb(magic_string[i], buffer)
        encode_byte_to_lsb(magic_string[i],buffer);
        //step 3 -> write the buffer into dest file
        fwrite(buffer,sizeof(char),8,encInfo->fptr_stego_image);
    }
    return e_success;
    // repeat this for strlen(magic_string) times from step 1
}
Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    char buffer[32];

        fread(buffer,sizeof(char),32,encInfo->fptr_src_image);
        encode_size_to_lsb(size,buffer);
        fwrite(buffer,sizeof(char),32,encInfo->fptr_stego_image);

    //step 1 -> read 32 bytes from source file

    //step 2 -> call encode_size_to_lsb(size, buffer)
    return e_success;
    //step 3 -> write the buffer into dest file
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char buffer[8];

    for(size_t i=0;i<strlen(file_extn);i++)
    {
    fread(buffer,sizeof(char),8,encInfo->fptr_src_image);
    //step 1 -> read 8 bytes from source file
    encode_byte_to_lsb(file_extn[i],buffer);
    //step 2 -> call encode_byte_to_lsb(file_extn[i], buffer)
    fwrite(buffer,sizeof(char),8,encInfo->fptr_stego_image);
    //step 3 -> write the buffer into dest file
    }
    return e_success;
    // repeat this for strlen(file_extn) times from step 1   
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
     char buffer[32];

    //step 1 -> read 32 bytes from source file
        fread(buffer,sizeof(char),32,encInfo->fptr_src_image);
    //step 2 -> call encode_size_to_lsb(file_size, buffer)
        encode_size_to_lsb(file_size,buffer);
    //step 3 -> write the buffer into dest file
    fwrite(buffer,sizeof(int),8,encInfo->fptr_stego_image);
    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    // Move pointer to beginning of secret file

    //step 1 -> read secret data from file and store it into encInfo -> secret_data
     char buffer[8];
    char ch;
    for(int i=0;i<encInfo->size_secret_file;i++)
    {
    fread(&ch,sizeof(char),1,encInfo->fptr_secret);
    //step 2 -> read 8 bytes from source file
    fread(buffer,sizeof(char),8,encInfo->fptr_src_image);
    //step 3 -> call encode_byte_to_lsb(encInfo -> secret_data[i], buffer)
    encode_byte_to_lsb(ch,buffer);
    //step 4 -> write the buffer into dest file
    fwrite(buffer,sizeof(char),8,encInfo->fptr_stego_image);
    // repeat this for size_secret_file times from step 2
    }
    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;

    while(fread(&ch, 1, 1, fptr_src) == 1)   // Read remaining bytes
    {
        fwrite(&ch, 1, 1, fptr_dest);       // Write to destination
    }

    if(ftell(fptr_src) == ftell(fptr_dest))  // Check if both pointers match
    {
        return e_success;
    }
    return e_failure;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    // Repeat for 8 bits
     // Extract LSB from data
    for(int i=0;i<8;i++)
    {
        // Clear LSB of image byte
        char data_bit=data&1;
        // Put data bit into image LSB
        image_buffer[i] = (image_buffer[i] & 0xFE) | data_bit;
        // Shift data right
        data = data >> 1;
    }

    return e_success;



}

Status encode_size_to_lsb(int size, char *imageBuffer)
{
    // write logic to encode the int
    if (imageBuffer == NULL) {
        return e_failure;
    }

    // Repeat for 32 bits (size of an integer)
    for (int i = 0; i < 32; i++)
    {
        // 1. Extract the LSB from the size integer
        int size_bit = size & 1;

        // 2. Clear the LSB of the image byte and put the size bit into it
        imageBuffer[i] = (imageBuffer[i] & 0xFE) | size_bit;

        // 3. Shift the size integer right to bring the next bit into position
        size = size >> 1;
    }
    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    //step 1 -> check open_files(encInfo) is returning e_success or not
    if(open_files(encInfo))
    {
        //yes -> print success and goto next step
        printf("success\n");
    }
    else
    {
        //no -> print error return e_failure
        printf("Error\n");
        return e_failure;
    }

    //step 2 -> check check_capacity(encInfo) is returning e_success or not
    if(check_capacity(encInfo))
    {
        //yes -> print success and goto next step
        printf("Success\n");
    }
    else
    {
        //no -> print error return e_failure 
        perror("");
        return e_failure;
    }

    //step 3 -> call copy_bmp_header(encInfo -> fptr_src_image, encInfo -> fptr_stego_image)is returning e_success or not
        if(copy_bmp_header(encInfo -> fptr_src_image, encInfo -> fptr_stego_image))
        {
            //yes -> print success and goto next step
            printf("Success\n");
        }  
        else
        {
            //no -> print error return e_failure
        perror("");
        return e_failure;
        }

    //step 4 -> call encode_magic_string(MAGIC_STRING, encInfo)
        encode_magic_string(MAGIC_STRING, encInfo);
    //step 5 -> call encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file), encInfo)
        encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file), encInfo);
    //step 6 -> call encode_secret_file_extn(encInfo -> extn_secret_file, encInfo)
        encode_secret_file_extn(encInfo -> extn_secret_file, encInfo);

    //step 7 -> call encode_secret_file_size(encInfo ->  size_secret_file, encInfo)
        encode_secret_file_size(encInfo ->  size_secret_file, encInfo);
    //step 8 -> call encode_secret_file_data(encInfo)
        encode_secret_file_data(encInfo);
    //step 9 -> copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image)is returning e_success or not
            if(copy_remaining_img_data(encInfo -> fptr_src_image, encInfo -> fptr_stego_image))
            {
                //yes -> print success
                printf("Success\n");
            }
            else
            {
                //no -> print error return e_failure
                perror("");
                return e_failure;
            }
    


    return e_success;

}