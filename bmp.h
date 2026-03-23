/*
 * File: bmp.h
 * Description:
 *   Header file for BMP image manipulation utilities.
 *
 *   This file defines the structures and function prototypes
 *   required to load, save, free, and manipulate BMP images.
 *
 * Features:
 *   - BMP header structure definition
 *   - BMP image structure definition
 *   - Function prototypes for image loading and saving
 *   - Utility function to compute pixel data size
 *
 * Notes:
 *   - Designed for uncompressed 24-bit BMP images
 *   - Pixel data is stored in BGR format
 */

#ifndef BMP_H
#define BMP_H

#include <stdint.h>
#include <stdio.h>

#pragma pack(push, 1)
typedef struct {
    uint16_t magic;
    uint32_t fileSize;
    uint16_t reserved1;
    uint16_t reserved2;
    uint32_t dataOffset;
    uint32_t headerSize;
    int32_t  width;
    int32_t  height;
    uint16_t planes;
    uint16_t bpp;
    uint32_t compression;
    uint32_t imageSize;
    int32_t  xResolution;
    int32_t  yResolution;
    uint32_t colorsUsed;
    uint32_t importantColors;
} BMPHeader;
#pragma pack(pop)

typedef struct {
    BMPHeader header;
    unsigned char *data; // array of pixels (BGR)
} BMPImage;

// Util functions
void bmp_free(BMPImage *image);
int bmp_save(const char *path, BMPImage *image);
size_t bmp_compute_data_size(const BMPHeader *header);
BMPImage *bmp_load(const char *path);


#endif
