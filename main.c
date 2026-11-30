#include <stdio.h>
#include <stdlib.h>

/*
    PROJECT SPECS:
    - converts a grayscale image from 8-bit integers (0-255) to double precision values (0.0-1.0)
    - input: height, width, pixels row by row
    - output: converted pixels, 2 decimal places
*/

// implemented in assembly
// pixels are stored row by row in one continuous block
extern void imgCvtGrayIntToDouble (int height, int width, const unsigned char *in, double *out);


int main (void) {
    
    int height, width;

    // reads size, should be positive and read successfully
    if (scanf("%d %d", &height, &width) != 2 || height <= 0 || width <= 0) {
        fprintf(stderr, "invalid input\n");
        return 1;
    }

    // total pixels, one continuous block for input and one for output
    // input uses 1 byte per pixel, output uses double (8 bytes)
    size_t n = (size_t) height * (size_t) width;
    unsigned char *in = malloc (n * sizeof *in);
    double *out = malloc (n * sizeof *out);

    // stop if allocation/s failed
    if (in == NULL || out == NULL) {
        fprintf(stderr, "memory allocation failed\n");
        free(in);
        free(out);
        return 1;
    }

    // read every pixel into an int first so range can be checked before narrowed to a byte
    for (size_t i = 0; i < n; i++) {
        int value;
        if (scanf("%d", &value) != 1 || value < 0 || value > 255) {
            fprintf(stderr, "invalid pixel value\n");
            free(in);
            free(out);
            return 1;
        }
        in[i] = (unsigned char)value;
        scanf(" ,");    // skip a comma if there is one
    }

    // convert
    imgCvtGrayIntToDouble(height, width, in, out);

    // print as grid
    for (int r = 0; r < height; r++) {
        for (int c = 0; c < width; c++)
            printf("%s%.2f", c ? " " : "", out[(size_t)r * width + c]);
        printf("\n");
    }

    free(in);
    free(out);
    return 0;
}