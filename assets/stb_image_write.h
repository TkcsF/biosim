// stb_image_write - v1.16 - public domain - Sean Barrett
// simplified version for PNG only

#ifndef STB_IMAGE_WRITE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#endif

#ifndef STB_IMAGE_WRITE_H
#define STB_IMAGE_WRITE_H

extern "C" {
    int stbi_write_png(char const *filename, int w, int h, int comp,
                       const void *data, int stride_in_bytes);
}

#endif

#ifdef STB_IMAGE_WRITE_IMPLEMENTATION

#include <stdio.h>
#include <stdlib.h>

static void write32(FILE *f, unsigned int v) {
    fputc((v >> 0) & 0xFF, f);
    fputc((v >> 8) & 0xFF, f);
    fputc((v >> 16) & 0xFF, f);
    fputc((v >> 24) & 0xFF, f);
}

int stbi_write_png(char const *filename, int w, int h, int comp,
                   const void *data, int stride_in_bytes)
{
    FILE *f = fopen(filename, "wb");
    if (!f) return 0;

    // Minimal PNG header
    unsigned char header[8] = {137,80,78,71,13,10,26,10};
    fwrite(header, 1, 8, f);

    // IHDR
    unsigned char ihdr[13];
    ihdr[0] = (w >> 24) & 0xFF;
    ihdr[1] = (w >> 16) & 0xFF;
    ihdr[2] = (w >> 8) & 0xFF;
    ihdr[3] = (w >> 0) & 0xFF;
    ihdr[4] = (h >> 24) & 0xFF;
    ihdr[5] = (h >> 16) & 0xFF;
    ihdr[6] = (h >> 8) & 0xFF;
    ihdr[7] = (h >> 0) & 0xFF;
    ihdr[8] = 8;
    ihdr[9] = 2;
    ihdr[10] = 0;
    ihdr[11] = 0;
    ihdr[12] = 0;

    fwrite("\x00\x00\x00\x0D""IHDR", 1, 8, f);
    fwrite(ihdr, 1, 13, f);
    write32(f, 0); // fake CRC

    // IDAT (raw RGB)
    int size = h * (w * comp + 1);
    fwrite("\x00\x00\x00\x00""IDAT", 1, 8, f);

    for (int y = 0; y < h; ++y) {
        fputc(0);
        fwrite((unsigned char*)data + y * stride_in_bytes, 1, w * comp, f);
    }

    write32(f, 0);

    // IEND
    fwrite("\x00\x00\x00\x00""IEND\xAE\x42\x60\x82", 1, 12, f);

    fclose(f);
    return 1;
}

#endif
