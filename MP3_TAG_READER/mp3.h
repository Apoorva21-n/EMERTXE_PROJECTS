#ifndef MP3_H
#define MP3_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define FRAME_COUNT 6

typedef struct
{
    FILE *fp;
    char filename[100];
    char title[100];
} MP3Info;


/* View functions */
void view_tags(MP3Info *mp3);


/* Edit functions */
void edit_tags(MP3Info *mp3);


/* Utility functions */
unsigned int swap_size(unsigned int size);

#endif




