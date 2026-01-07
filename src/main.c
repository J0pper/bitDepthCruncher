#include <stdint.h>
#include <stdio.h>
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include "image_loader.h"
#include "../include/stb_image_write.h"

uint8_t findClosest8BitValue(uint32_t value)
{
    printf("%u %u %u\n", value, UINT8_MAX, (value * UINT8_MAX) / UINT32_MAX);
    return (uint8_t)(value * UINT8_MAX);
}


int main(int argc, char *argv[]) {
    Image img;
    load_image(&img, "/home/jeppe/dev/c/bitDepthCruncher/src/image.jpg");

    printf("Loaded image: %dx%d with %d channels\n", img.width, img.height, img.channels);
    // printf("%lu, %lu, %s\n", sizeof(img), sizeof(img[0]), img);
    
    
    printf("%d\n", UINT8_MAX);
    printf("%d\n", UINT8_MAX / 2);
    printf("%u\n", UINT32_MAX);
    printf("%u\n", UINT32_MAX / 2);
    printf("%u\n", (unsigned)findClosest8BitValue(UINT32_MAX / (UINT8_MAX * 10)));

    // int numberOfPixels = img.width * img.height * img.channels;
    // uint8_t newPixelData[numberOfPixels];
    // for (int i = 0; i < numberOfPixels; i++) {
    //     printf("Pixel component before: %d.     ", img.data[i]);
    //     img.data[i] >>= 1;
    //     img.data[i] <<= 1;
    //     printf("Pixel component after: %d. \n", img.data[i]);
    // }
    //
    // stbi_write_png("../src/1.png", img.width, img.height, img.channels, img.data, img.width * img.channels);
    //
    // // printf("%d, %d, %d, %d, %d, %d, %d, %d\n", 255, 255 >> 1, 255 >> 2, 255 >> 3, 255 >> 4, 255 >> 5, 255 >> 6, 255 >> 7, 255 >> 8);
    //
    // // Access pixel data here
    // free_image(&img);
    return 0;
}
