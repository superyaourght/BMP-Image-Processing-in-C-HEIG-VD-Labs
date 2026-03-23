/*
 * File: gray.c
 * Description:
 *   Program that converts a BMP image to grayscale.
 *
 *   Each pixel is transformed by replacing its RGB values
 *   with the average of the red, green, and blue channels.
 *
 * Features:
 *   - Loads a BMP image
 *   - Converts each pixel to grayscale
 *   - Saves the processed image
 *
 * Notes:
 *   - Only supports 24-bit uncompressed BMP images with one plane
 */

#include <stdio.h>
#include <stdlib.h>
#include "bmp.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.bmp> <output.bmp>\n", argv[0]);
        return 1;
    }

    const char *inputPath = argv[1];
    const char *outputPath = argv[2];

    BMPImage *image = bmp_load(inputPath);
    if (!image) {
        return 1;
    }

    // Basic verifications on image
    if (image->header.bpp != 24 || image->header.planes != 1 || image->header.compression != 0) {
        fprintf(stderr, "Error, only 24 bits uncompressed bmp images are supported.\n");
        goto cleanup;
    }

    size_t rowSize = (size_t)((image->header.width * 3 + 3) / 4) * (size_t)4;
    size_t height = (size_t)abs(image->header.height);

    // Conversion in grayscale
    for (size_t y = 0; y < height; y++) {
        for (int x = 0; x < image->header.width; x++) {
            size_t offset = (size_t)(y * rowSize) + (size_t)(x * 3);

            unsigned char *pixel = &image->data[offset];
            unsigned char blue = pixel[0];
            unsigned char green = pixel[1];
            unsigned char red = pixel[2];

            unsigned char gray = (red + green + blue) / 3;
            pixel[0] = pixel[1] = pixel[2] = gray;
        }
    }

    if (!bmp_save(outputPath, image)) {
        fprintf(stderr, "Error, saving image.\n");
        goto cleanup;
    }

    printf("Conversion done!\n");

cleanup:
    bmp_free(image);
    return EXIT_SUCCESS;
}
