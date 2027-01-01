/**
 * gdImageFill() must terminate when it cannot change every pixel of the
 * region: with a clipping rectangle, and with the special colors.
 */
#include "gd.h"
#include "gdtest.h"

int main() {
	gdImagePtr im;
	int style[2];

	im = gdImageCreateTrueColor(64, 64);
	if (!gdTestAssert(im != NULL)) {
		return 1;
	}

	gdImageSetClip(im, 10, 10, 20, 20);
	gdImageFill(im, 15, 15, 0x00ff00);
	gdTestAssert(gdImageGetPixel(im, 10, 10) == 0x00ff00);
	gdTestAssert(gdImageGetPixel(im, 20, 20) == 0x00ff00);
	gdTestAssert(gdImageGetPixel(im, 9, 15) == 0);
	gdTestAssert(gdImageGetPixel(im, 21, 15) == 0);
	gdTestAssert(gdImageGetPixel(im, 15, 9) == 0);
	gdTestAssert(gdImageGetPixel(im, 15, 21) == 0);

	/* seed outside of the clipping rectangle: nothing to do */
	gdImageFill(im, 40, 40, 0x0000ff);
	gdTestAssert(gdImageGetPixel(im, 40, 40) == 0);

	gdImageSetClip(im, 0, 0, 63, 63);
	style[0] = gdTransparent;
	style[1] = gdTransparent;
	gdImageSetStyle(im, style, 2);
	gdImageFill(im, 0, 0, gdStyled);
	gdImageFill(im, 0, 0, gdTransparent);
	gdTestAssert(gdImageGetPixel(im, 0, 0) == 0);

	/* the plain fill still covers everything it can reach */
	gdImageFill(im, 0, 0, 0x0000ff);
	gdTestAssert(gdImageGetPixel(im, 0, 0) == 0x0000ff);
	gdTestAssert(gdImageGetPixel(im, 63, 63) == 0x0000ff);
	gdTestAssert(gdImageGetPixel(im, 15, 15) == 0x00ff00);

	gdImageDestroy(im);
	return gdNumFailures();
}
