/*
 * File: compare.c
 * Description:
 *   Program that compares two BMP images pixel by pixel.
 *
 *   If differences are found, the output image highlights
 *   the differing pixels in red.
 *
 * Features:
 *   - Loads two BMP input images
 *   - Checks compatibility of image format and dimensions
 *   - Compares pixels one by one
 *   - Generates an output image showing differences
 *
 * Notes:
 *   - Only supports compatible 24-bit uncompressed BMP images
 *   - Differing pixels are replaced by red in the result image
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bmp.h"

int main(int argc, char *argv[]) {

    if (argc != 4) {
        fprintf(stderr, "Usage: %s <input.bmp> <ref.bmp> <output.bmp>\n", argv[0]);
        return 1;
    }

    const char *inputPath = argv[1];
    const char *refPath = argv[2];
    const char *outputPath = argv[3];

    BMPImage *inputImg = NULL;
    BMPImage *refImg = NULL;
    BMPImage *resultImg = NULL;
    int identical = 1;

    inputImg = bmp_load(inputPath);
    if (!inputImg) goto cleanup;

    refImg = bmp_load(refPath);
    if (!refImg) goto cleanup;

    // Check images are compatible
    if (inputImg->header.width != refImg->header.width ||
        inputImg->header.height != refImg->header.height ||
        inputImg->header.bpp != 24 || refImg->header.bpp != 24 ||
        inputImg->header.planes != 1 || refImg->header.planes != 1 ||
        inputImg->header.compression != 0 || refImg->header.compression != 0) {
        fprintf(stderr, "Images are not compatible (dimensions, bpp, plans or compression).\n");
        goto cleanup;
    }

    // Create result image
    resultImg = malloc(sizeof(BMPImage));
    if (!resultImg) {
        perror("Errorr, allocation resultImg");
        goto cleanup;
    }
    memcpy(&resultImg->header, &inputImg->header, sizeof(BMPHeader));
    resultImg->data = NULL;

    size_t dataSize = bmp_compute_data_size(&resultImg->header);
    resultImg->data = malloc(dataSize);
    if (!resultImg->data) {
        perror("Error, memmory allocation resultImg->data");
        goto cleanup;
    }
    memcpy(resultImg->data, inputImg->data, dataSize);

    // Pixels comparaison
    int rowSize = ((inputImg->header.width * 3 + 3) / 4) * 4;
    for (int y = 0; y < abs(inputImg->header.height); y++) {
        for (int x = 0; x < inputImg->header.width; x++) {
            int offset = y * rowSize + x * 3;

            unsigned char *pix1 = &inputImg->data[offset];
            unsigned char *pix2 = &refImg->data[offset];
            unsigned char *outPix = &resultImg->data[offset];

            if (pix1[0] != pix2[0] || pix1[1] != pix2[1] || pix1[2] != pix2[2]) {
                // Different pixels : switch with red
                outPix[0] = 0;   // Blue
                outPix[1] = 0;   // Green
                outPix[2] = 255; // Red
                identical = 0;
            }
        }
    }

    // Sauvegarde
    if (!bmp_save(outputPath, resultImg)) {
        fprintf(stderr, "Error, saving output file.\n");
        goto cleanup;
    }

    printf("Comparaison done : images are %s.\n", identical ? "identiqual" : "différent");

cleanup:
    bmp_free(inputImg);
    bmp_free(refImg);
    bmp_free(resultImg);
    return EXIT_SUCCESS;
}
