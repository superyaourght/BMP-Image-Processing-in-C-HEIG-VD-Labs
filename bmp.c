/*
 * File: bmp.c
 * Description:
 *   Implementation of BMP image loading, saving, and memory management.
 *
 *   This file provides the core utility functions used by the project
 *   to read BMP files, write BMP files, compute pixel data size,
 *   and release dynamically allocated memory.
 *
 * Features:
 *   - BMP file loading
 *   - BMP file saving
 *   - Pixel data size computation
 *   - Dynamic memory cleanup
 *
 * Notes:
 *   - Supports BMP files with standard pixel storage
 *   - Uses the structures declared in bmp.h
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bmp.h"

size_t bmp_compute_data_size(const BMPHeader *header) {
    if (header->imageSize != 0) {
        return header->imageSize;
    }
    int rowSize = ((header->width * 3 + 3) / 4) * 4;
    return (size_t)rowSize * (size_t)abs(header->height);
}

BMPImage *bmp_load(const char *path) {
    FILE *file = fopen(path, "rb");
    if (!file) {
        perror("Error, opening file");
        return NULL;
    }

    BMPImage *image = malloc(sizeof(BMPImage));
    if (!image) {
        perror("Error, memmory allocation");
        fclose(file);
        return NULL;
    }

    // Reading header
    if (fread(&image->header, sizeof(BMPHeader), 1, file) != 1) {
        perror("Error, BMP header reading");
        free(image);
        fclose(file);
        return NULL;
    }

    // Verification with magic number (given in laboratory presentation)
    if (image->header.magic != 0x4D42) {
        fprintf(stderr, "Not a working BMP file.\n");
        free(image);
        fclose(file);
        return NULL;
    }

    // Memmory allocation for pixel data
    size_t dataSize = image->header.imageSize;
    if (dataSize == 0) {
        // if imageSize is 0, we calculate it
        int rowSize = ((image->header.width * 3 + 3) / 4) * 4;
        dataSize = (size_t)rowSize * (size_t)abs(image->header.height);
    }

    image->data = malloc(dataSize);
    if (!image->data) {
        perror("Error, pixel memmory allocation");
        free(image);
        fclose(file);
        return NULL;
    }

    // Move to data start
    fseek(file, image->header.dataOffset, SEEK_SET);

    if (fread(image->data, 1, dataSize, file) != dataSize) {
        perror("Error, reading BMP pixels");
        free(image->data);
        free(image);
        fclose(file);
        return NULL;
    }

    fclose(file);
    return image;
}

int bmp_save(const char *path, BMPImage *image) {
    FILE *file = fopen(path, "wb");
    if (!file) {
        perror("Error, opening file in writing mode");
        return 0;
    }

    // Write header
    if (fwrite(&image->header, sizeof(BMPHeader), 1, file) != 1) {
        perror("Error, writing BMP header");
        fclose(file);
        return 0;
    }

    // Move to seeked data location
    fseek(file, image->header.dataOffset, SEEK_SET);

    size_t dataSize = image->header.imageSize;
    if (dataSize == 0) {
        int rowSize = ((image->header.width * 3 + 3) / 4) * 4;
        dataSize = (size_t)rowSize * (size_t)abs(image->header.height);
    }

    if (fwrite(image->data, 1, dataSize, file) != dataSize) {
        perror("Error, writing BMP pixels");
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}

void bmp_free(BMPImage *image) {
    if (image) {
        free(image->data);
        free(image);
    }
}
