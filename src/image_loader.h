// image_loader.h
#ifndef IMAGE_LOADER_H
#define IMAGE_LOADER_H

#include <stdio.h>
#include "../include/stb_image.h"

typedef struct {
    unsigned char *data;
    int width;
    int height;
    int channels;
} Image;

void load_image(Image *img, const char *filename);
void free_image(Image *img);

#endif
