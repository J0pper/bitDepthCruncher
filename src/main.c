#include <inttypes.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION

#include "image_loader.h"
#include "image_scale.h"
#include "../include/stb_image_write.h"

uint8_t findClosest8BitValue(uint32_t value, uint8_t new_bit_depth)
{
    double normalizedColorValue = (double)value / UINT8_MAX;
    uint8_t interpolatedColorValue = (uint8_t)round(normalizedColorValue * (pow(2, new_bit_depth) - 1));
    // printf("\n");
    // printf("1st %" PRIu32 "\n", value);
    // printf("2nd %lu\n", (unsigned long)value);
    // printf("normalized %lf\n", normalizedColorValue);
    // printf("interpolated %" PRIu8 "\n", interpolatedColorValue);
    // printf("3rd | %" PRIu32 " | %" PRIu8 " | %" PRIu32 "\n", value, UINT8_MAX, interpolatedColorValue);
    // printf("\n");
    return interpolatedColorValue;
}

int main(int argc, char *argv[]) {
    Image baseImage;
    Image hiddenImage;
    load_image(&baseImage, "/home/jeppe/dev/c/bitDepthCruncher/src/image.jpg");
    load_image(&hiddenImage, "/home/jeppe/dev/c/bitDepthCruncher/src/waltersized.jpg");

    printf("Loaded image: %dx%d with %d channels\n", baseImage.width, baseImage.height, baseImage.channels);
    printf("%lu, %lu, %lu\n", sizeof(baseImage.data), sizeof(baseImage.data[0]), sizeof(baseImage) / sizeof(baseImage.data[0]));
    printf("%d %d %d\n", baseImage.data[0], baseImage.data[1], baseImage.data[2]);

    printf("Loaded image: %dx%d with %d channels\n", hiddenImage.width, hiddenImage.height, hiddenImage.channels);
    printf("%lu, %lu, %lu\n", sizeof(hiddenImage.data), sizeof(hiddenImage.data[0]), sizeof(hiddenImage) / sizeof(hiddenImage.data[0]));
    printf("%d %d %d\n", hiddenImage.data[0], hiddenImage.data[1], hiddenImage.data[2]);
    
    int numberOfColorValues = baseImage.width * baseImage.height * baseImage.channels;
    for (int i = 0; i < numberOfColorValues; i++) {
        baseImage.data[i] >>= 1;
        baseImage.data[i] <<= 1;
        baseImage.data[i] |= findClosest8BitValue(hiddenImage.data[i], 2) * 255;
    }

    stbi_write_png("../src/2.png", baseImage.width, baseImage.height, baseImage.channels, baseImage.data, baseImage.width * baseImage.channels);


    Image magicImage;
    load_image(&magicImage, "/home/jeppe/dev/c/bitDepthCruncher/src/2.png");

    numberOfColorValues = magicImage.width * magicImage.height * magicImage.channels;
    for (int i = 0; i < numberOfColorValues; i++) {
        magicImage.data[i] = (magicImage.data[i] & 0b00000001) * 255;
    }

    stbi_write_png("../src/3.png", magicImage.width, magicImage.height, magicImage.channels, magicImage.data, magicImage.width * magicImage.channels);


    
    // printf("%d, %d, %d, %d, %d, %d, %d, %d\n", 255, 255 >> 1, 255 >> 2, 255 >> 3, 255 >> 4, 255 >> 5, 255 >> 6, 255 >> 7, 255 >> 8);

    // Access pixel data here
    free_image(&baseImage);
    free_image(&hiddenImage);
    return 0;
}
