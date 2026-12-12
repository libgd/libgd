/**
 * gdImageFillToBorder() used to recurse without end when a clipping
 * rectangle kept it from painting the pixels it visited.
 */
#include "gd.h"
#include "gdtest.h"

int main() {
	gdImagePtr im;

	im = gdImageCreateTrueColor(64, 64);
	if (!gdTestAssert(im != NULL)) {
		return 1;
	}

	gdImageSetClip(im, 10, 10, 20, 20);
	gdImageFillToBorder(im, 15, 15, 0xff0000, 0x00ff00);
	gdTestAssert(gdImageGetPixel(im, 10, 10) == 0x00ff00);
	gdTestAssert(gdImageGetPixel(im, 20, 20) == 0x00ff00);
	gdTestAssert(gdImageGetPixel(im, 9, 15) == 0);
	gdTestAssert(gdImageGetPixel(im, 21, 15) == 0);
	gdTestAssert(gdImageGetPixel(im, 15, 9) == 0);
	gdTestAssert(gdImageGetPixel(im, 15, 21) == 0);

	gdImageDestroy(im);
	return gdNumFailures();
}
