#include "mp3.h"

unsigned int swap_size(unsigned int size)
{
    return ((size & 0x000000FF) << 24) |
           ((size & 0x0000FF00) << 8)  |
           ((size & 0x00FF0000) >> 8)  |
           ((size & 0xFF000000) >> 24);
}

void view_tags(MP3Info *mp3)
{
    char frame_id[5];
    unsigned int size;
    unsigned int tag_size;
    unsigned int bytes_read = 0;

    fseek(mp3->fp, 6, SEEK_SET);

    /* Read ID3 tag size */
    fread(&tag_size, 4, 1, mp3->fp);
    tag_size = swap_size(tag_size);

    char title[100] = "";
    char artist[100] = "";
    char album[100] = "";
    char year[20] = "";
    char genre[100]="";
    char comment[100]="";
    while(bytes_read < tag_size)
    {
        /* Read frame ID */
        fread(frame_id, 1, 4, mp3->fp);
        frame_id[4] = '\0';

        /* Read frame size */
        fread(&size, 4, 1, mp3->fp);
        size = swap_size(size);

        /* Skip flags */
        fseek(mp3->fp, 2, SEEK_CUR);

        /* Read frame data */
        char data[size + 1];

        fread(data, 1, size, mp3->fp);
        data[size] = '\0';

        /* Title */
        if(strcmp(frame_id, "TIT2") == 0)
        {
            strcpy(title, data + 1);
        }

        /* Artist */
        else if(strcmp(frame_id, "TPE1") == 0)
        {
            strcpy(artist, data + 1);
        }

        /* Album */
        else if(strcmp(frame_id, "TALB") == 0)
        {
            strcpy(album, data + 1);
        }

        /* Year - ID3v2.3 */
        else if(strcmp(frame_id, "TYER") == 0)
        {
            strcpy(year, data + 1);
        }

        /* Year - ID3v2.4 */
        else if(strcmp(frame_id, "TDRC") == 0)
        {
            strcpy(year, data + 1);
        }

        else if(strcmp(frame_id, "TCON") == 0)
        {
            strcpy(genre, data + 1);
        }

        else if(strcmp(frame_id, "TXXX") == 0)
        {
            strcpy(comment, data + 1);
        }

        bytes_read = bytes_read + 10 + size;
    }

    printf("\nMP3 TAG INFORMATION\n");
    printf("-------------------\n");
    printf("Title  : %s\n", title);
    printf("Artist : %s\n", artist);
    printf("Album  : %s\n", album);
    printf("Year   : %s\n", year);
    printf("Genree : %s\n", genre);
    printf("Comment: %s\n",comment);


}