#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

/*
    PROJECT SPECS:
    - converts a grayscale image from 8-bit integers (0-255) to double precision values (0.0-1.0)
    - input: hardcoded height, width, and pixels
    - output: converted pixels, 2 decimal places
*/

// implemented in assembly
// pixels are stored row by row in one continuous block
extern void imgCvtGrayIntToDouble(int height, int width, const unsigned char* in, double* out);


// benchmark the assembly function
void benchmark(int height, int width, int repetitions) {

    size_t n = (size_t)height * width;

    unsigned char* in = malloc(n * sizeof * in);
    double* out = malloc(n * sizeof * out);

    if (in == NULL || out == NULL) {
        printf("memory allocation failed\n");
        free(in);
        free(out);
        return;
    }

    // generate sample image pixels
    for (size_t i = 0; i < n; i++) {
        in[i] = (unsigned char)((i * 37 + 64) % 256);
    }

    // warm up the assembly function
    imgCvtGrayIntToDouble(height, width, in, out);

    // check correctness
    int correct = 1;
    const double tolerance = 1e-12;

    for (size_t i = 0; i < n; i++) {
        double expected = (double)in[i] / 255.0;
        double difference = out[i] - expected;

        if (difference < 0)
            difference = -difference;

        if (difference > tolerance) {
            correct = 0;
            break;
        }
    }

    if (!correct) {
        printf("Correctness Check: FAILED for %d x %d\n", height, width);
        free(in);
        free(out);
        return;
    }

    // get timer frequency
    LARGE_INTEGER frequency;
    LARGE_INTEGER start, end;

    QueryPerformanceFrequency(&frequency);

    double totalTime = 0.0;
    int trials = 30;

    // perform benchmark trials
    for (int t = 0; t < trials; t++) {

        QueryPerformanceCounter(&start);

        for (int r = 0; r < repetitions; r++) {
            imgCvtGrayIntToDouble(height, width, in, out);
        }

        QueryPerformanceCounter(&end);

        double elapsed = (double)(end.QuadPart - start.QuadPart)
            / frequency.QuadPart;

        // average time for one assembly function call
        totalTime += elapsed / repetitions;
    }

    double averageTime = (totalTime / trials) * 1000.0;

    printf("\nImage Size: %d x %d\n", height, width);
    printf("Correctness Check: PASSED\n");
    printf("Average Execution Time: %.6f ms\n", averageTime);

    free(in);
    free(out);
}



int main(void) {

    // image size
    int height = 3;
    int width = 4;

    // sample grayscale image
    unsigned char sample[] = {
        64, 89, 114, 84,
        140, 166, 191, 84,
        216, 242, 38, 84
    };

    // total pixels, one continuous block for input and one for output
    // input uses 1 byte per pixel, output uses double (8 bytes)
    size_t n = (size_t)height * (size_t)width;
    unsigned char* in = malloc(n * sizeof * in);
    double* out = malloc(n * sizeof * out);

    // stop if allocation/s failed
    if (in == NULL || out == NULL) {
        fprintf(stderr, "memory allocation failed\n");
        free(in);
        free(out);
        return 1;
    }

    // copy sample pixels into input array
    for (size_t i = 0; i < n; i++) {
        in[i] = sample[i];
    }

    // convert
    imgCvtGrayIntToDouble(height, width, in, out);

    // print as grid
    printf("Grayscale Image Conversion\n");
    printf("Image Size: %d x %d\n\n", height, width);

    for (int r = 0; r < height; r++) {
        for (int c = 0; c < width; c++)
            printf("%s%.2f", c ? " " : "", out[(size_t)r * width + c]);
        printf("\n");
    }

    // check correctness by comparing assembly output with expected values
    int correct = 1;
    const double tolerance = 1e-12;

    for (size_t i = 0; i < n; i++) {
        double expected = (double)in[i] / 255.0;
        double difference = out[i] - expected;

        if (difference < 0)
            difference = -difference;

        if (difference > tolerance) {
            correct = 0;
            printf("mismatch at pixel %zu: expected %.10f, got %.10f\n",
                i, expected, out[i]);
        }
    }

    // print correctness result
    printf("\nCorrectness Check: %s\n", correct ? "PASSED" : "FAILED");

    // benchmark different image sizes
    printf("\n\nASSEMBLY BENCHMARK RESULTS\n");

    benchmark(10, 10, 10000);
    benchmark(100, 100, 1000);
    benchmark(1000, 1000, 10);

    free(in);
    free(out);

    return correct ? 0 : 1;
}