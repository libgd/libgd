#include <pthread.h>
#include <stdlib.h>

#include "gd.h"
#include "gdtest.h"

#define NUM_THREADS 8
#define NUM_ITERATIONS 200

static char *font_path;

static void *render(void *arg)
{
    int *failures = (int *)arg;
    int i;

    for (i = 0; i < NUM_ITERATIONS; i++) {
        int rect[8];
        gdImagePtr im = gdImageCreateTrueColor(100, 100);

        if (!im) {
            (*failures)++;
            continue;
        }
        if (gdImageStringFT(NULL, rect, 0xffffff, font_path, 12, 0, 10, 50, "Hello") != NULL) {
            (*failures)++;
        }
        if (gdImageStringFT(im, rect, 0xffffff, font_path, 12, 0, 10, 50, "Hello") != NULL) {
            (*failures)++;
        }
        gdImageDestroy(im);
        gdFontCacheShutdown();
    }
    return NULL;
}

int main()
{
    pthread_t threads[NUM_THREADS];
    int failures[NUM_THREADS] = {0};
    int started[NUM_THREADS] = {0};
    int i;

    font_path = gdTestFilePath("freetype/DejaVuSans.ttf");

    for (i = 0; i < NUM_THREADS; i++) {
        started[i] = pthread_create(&threads[i], NULL, render, &failures[i]) == 0;
        gdTestAssert(started[i]);
    }
    for (i = 0; i < NUM_THREADS; i++) {
        if (started[i]) {
            pthread_join(threads[i], NULL);
        }
        gdTestAssert(failures[i] == 0);
    }

    free(font_path);
    gdFontCacheShutdown();
    return gdNumFailures();
}
