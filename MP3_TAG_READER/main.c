/* Name : Apoorva Nagekar
Submission date : 11-10-2026
Description: Developed a C-based application to read and edit metadata tags in MP3 audio files. 
Implemented functionality to view song details such as title, artist, album, year, genre, 
and comments, and modify selected tags using file handling operations and ID3 tag parsing.
*/
#include <stdio.h>
#include <string.h>
#include "mp3.h"

int main(int argc, char *argv[])
{
    MP3Info mp3;

    /*Edit option */
    if (argc >= 5 && strcmp(argv[1], "-e") == 0)
    {
        strcpy(mp3.filename, argv[2]);

        if (strcmp(argv[3], "-t") == 0)
        {
            strcpy(mp3.title, argv[4]);
            edit_tags(&mp3);
        }

        return 0;
    }

    strcpy(mp3.filename, "song.mp3");

    mp3.fp = fopen(mp3.filename, "rb");

    if (mp3.fp == NULL)
    {
        printf("ERROR: Unable to open file\n");
        return 1;
    }

    view_tags(&mp3);

    fclose(mp3.fp);

    return 0;
}