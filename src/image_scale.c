#include "image_scale.h"
#include "src/image_loader.h"
#include <string.h>

Image* scale_image(Image* image, int width, int height)
{
    int numberOfColorValues = image->height * image->width * image->channels;
    char imageData[numberOfColorValues - 1];

    memcpy(imageData, image->data, sizeof(char) * numberOfColorValues);

    for (int row = 0; row < image->height; row++) {
        for (int column = 0; column < image->width; column++) {
            for (int channel = 0; channel < image->channels; channel++) {
                image->data[row * column * channel] = imageData[row * column * channel];
            }
        
        }
    
    }
    image->width = width;
    image->height = height;
    return image;
}
