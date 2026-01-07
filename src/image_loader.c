#include "image_loader.h"

void load_image(Image *img, const char *filename) {
    img->data = stbi_load(filename, &img->width, &img->height, &img->channels, 0);
    if (!img->data) {
        printf("Failed to load %s: %s\n", filename, stbi_failure_reason());
    }
}

void free_image(Image *img) {
    stbi_image_free(img->data);
}
