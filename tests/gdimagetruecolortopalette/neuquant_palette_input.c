#include "gd.h"
#include "gdtest.h"
#include <limits.h>

int main(void)
{
	gdImagePtr im;
	gdImagePtr pal;
	int x, y;

	/* Palette images have no tpixels; gdImageNeuQuant() used to
	 * dereference it unconditionally and crash. */
	im = gdImageCreate(32, 32);
	if (!gdTestAssert(im != NULL)) {
		return gdNumFailures();
	}
	gdImageColorAllocate(im, 255, 0, 0);
	gdImageColorAllocate(im, 0, 255, 0);
	gdImageColorAllocate(im, 0, 0, 255);
	gdImageColorAllocate(im, 128, 128, 128);
	for (y = 0; y < gdImageSY(im); y++) {
		for (x = 0; x < gdImageSX(im); x++) {
			gdImageSetPixel(im, x, y, (x + y) % 4);
		}
	}

	pal = gdImageNeuQuant(im, 16, 3);
	if (!gdTestAssert(pal != NULL)) {
		gdImageDestroy(im);
		return gdNumFailures();
	}
	gdTestAssert(gdImageSX(pal) == gdImageSX(im));
	gdTestAssert(gdImageSY(pal) == gdImageSY(im));
	gdTestAssert(pal->colorsTotal == 16);
	gdImageDestroy(pal);
	gdImageDestroy(im);

	/* An out-of-range sample_factor must not overflow in learn(). */
	im = gdImageCreateTrueColor(32, 32);
	if (!gdTestAssert(im != NULL)) {
		return gdNumFailures();
	}
	pal = gdImageNeuQuant(im, 16, INT_MAX);
	gdTestAssert(pal != NULL);
	if (pal) {
		gdImageDestroy(pal);
	}
	gdImageDestroy(im);

	gdTestAssert(gdImageNeuQuant(NULL, 16, 3) == NULL);

	return gdNumFailures();
}
