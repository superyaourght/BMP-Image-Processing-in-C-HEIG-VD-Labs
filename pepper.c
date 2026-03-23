/*
 * File: pepper.c
 * Description:
 *   Program that applies a median filter to a BMP image.
 *
 *   The filter uses a 3x3 neighborhood to reduce noise,
 *   especially salt-and-pepper noise, on grayscale images.
 *
 * Features:
 *   - Loads a BMP image
 *   - Applies a median filter
 *   - Preserves border pixels unchanged
 *   - Saves the filtered image
 *
 * Notes:
 *   - Only supports 24-bit uncompressed BMP images
 *   - Assumes the image is grayscale or that one channel is enough
 *     to compute the median
 */

#include <stdio.h>
#include <stdlib.h>
#include "bmp.h"

void bubble_sort(unsigned char *arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                unsigned char temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.bmp> <output.bmp>\n", argv[0]);
        return 1;
    }

    BMPImage *input = NULL;
    BMPImage *output = NULL;

    input = bmp_load(argv[1]);
    if (!input) goto cleanup;

    // Format verification
    if (input->header.bpp != 24 || input->header.planes != 1 || input->header.compression != 0) {
        fprintf(stderr, "Error, only 24 bits uncompressed bmp images are supported.\n");
        goto cleanup;
    }

    // Allocation of output image
    output = malloc(sizeof(BMPImage));
    if (!output) {
        perror("Error, allocation output image");
        goto cleanup;
    }
    output->data = NULL;
    output->header = input->header;

    size_t dataSize = bmp_compute_data_size(&input->header);
    output->data = malloc(dataSize);
    if (!output->data) {
        perror("Error, memmory allocation output pixels");
        goto cleanup;
    }

    int width = input->header.width;
    int height = abs(input->header.height);
    int rowSize = ((width * 3 + 3) / 4) * 4;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int offset = y * rowSize + x * 3;

            // Copy of borders without modifications
            if (x == 0 || y == 0 || x == width - 1 || y == height - 1) {
                output->data[offset] = input->data[offset];
                output->data[offset + 1] = input->data[offset + 1];
                output->data[offset + 2] = input->data[offset + 2];
                continue;
            }

            // Compute the median on a 3x3 neighborhood (one channel is enough because the image is grayscale)
            unsigned char values[9];
            int idx = 0;
            for (int dy = -1; dy <= 1; dy++) {
                for (int dx = -1; dx <= 1; dx++) {
                    int n_offset = (y + dy) * rowSize + (x + dx) * 3;
                    values[idx++] = input->data[n_offset]; // Blue channel = grey
                }
            }

            bubble_sort(values, 9);
            unsigned char median = values[4];

            // Apply median to all channels
            output->data[offset] = median;       // Blue
            output->data[offset + 1] = median;   // Green
            output->data[offset + 2] = median;   // Red
        }
    }

    if (!bmp_save(argv[2], output)) {
        fprintf(stderr, "Error, saving filtered image.\n");
        goto cleanup;
    }

    printf("Filtering done!\n");

cleanup:
    bmp_free(input);
    bmp_free(output);
    return 0;
}
