#include "mp3.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void edit_tags(MP3Info *mp3)
{
    printf("Edit option selected\n");
    printf("File : %s\n", mp3->filename);
    printf("New Title : %s\n", mp3->title);

    FILE *src = fopen(mp3->filename, "rb");

    if (src == NULL)
    {
        printf("File open failed\n");
        return;
    }

    FILE *temp = fopen("temp.mp3", "wb");

    if (temp == NULL)
    {
        printf("File open failed\n");
        fclose(src);
        return;
    }

    unsigned char header[10];

    fread(header, 1, 10, src);
    fwrite(header, 1, 10, temp);

    char frame_id[5];
    unsigned char size_bytes[4];
    unsigned char flags[2];

    while (fread(frame_id, 1, 4, src) == 4)
    {
        frame_id[4] = '\0';

        if (frame_id[0] < 'A' || frame_id[0] > 'Z')
        {
            fseek(src, -4, SEEK_CUR);
            break;
        }

        if (fread(size_bytes, 1, 4, src) != 4)
            break;

        if (fread(flags, 1, 2, src) != 2)
            break;

        unsigned int size;

        size = ((size_bytes[0] & 0x7F) << 21) |
               ((size_bytes[1] & 0x7F) << 14) |
               ((size_bytes[2] & 0x7F) << 7) |
               (size_bytes[3] & 0x7F);

        if (strcmp(frame_id, "TIT2") == 0)
        {
            unsigned char *old_data = malloc(size);

            if (old_data == NULL)
            {
                fclose(src);
                fclose(temp);
                return;
            }

            fread(old_data, 1, size, src);

            unsigned char encoding = old_data[0];

            unsigned int new_size = strlen(mp3->title) + 1;

            unsigned char new_size_bytes[4];

            new_size_bytes[0] = (new_size >> 21) & 0x7F;
            new_size_bytes[1] = (new_size >> 14) & 0x7F;
            new_size_bytes[2] = (new_size >> 7) & 0x7F;
            new_size_bytes[3] = new_size & 0x7F;

            fwrite(frame_id, 1, 4, temp);
            fwrite(new_size_bytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);

            fwrite(&encoding, 1, 1, temp);
            fwrite(mp3->title, 1, strlen(mp3->title), temp);

            free(old_data);
        }
        else
        {
            fwrite(frame_id, 1, 4, temp);
            fwrite(size_bytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);

            unsigned char *data = malloc(size);

            if (data == NULL)
            {
                fclose(src);
                fclose(temp);
                return;
            }

            fread(data, 1, size, src);
            fwrite(data, 1, size, temp);

            free(data);
        }
    }

    unsigned char buffer[4096];
    size_t bytes;

    while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0)
    {
        fwrite(buffer, 1, bytes, temp);
    }

    fclose(src);
    fclose(temp);

    remove(mp3->filename);
    rename("temp.mp3", mp3->filename);
}