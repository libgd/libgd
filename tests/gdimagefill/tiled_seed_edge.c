/**
 * A tiled fill seeded at x == width or y == height used to pass the
 * bounds check and write past the end of the "visited" buffer.
 */
#include "gd.h"
#include "gdtest.h"

int main() {
	gdImagePtr im, tile;

	im = gdImageCreateTrueColor(16, 16);
	tile = gdImageCreateTrueColor(4, 4);
	if (!gdTestAssert(im != NULL) || !gdTestAssert(tile != NULL)) {
		return 1;
	}
	gdImageFilledRectangle(tile, 0, 0, 3, 3, 0x123456);
	gdImageSetTile(im, tile);

	gdImageFill(im, 16, 3, gdTiled);
	gdImageFill(im, 3, 16, gdTiled);
	gdTestAssert(gdImageGetPixel(im, 3, 3) == 0);

	gdImageFill(im, 3, 3, gdTiled);
	gdTestAssert(gdImageGetPixel(im, 0, 0) == 0x123456);
	gdTestAssert(gdImageGetPixel(im, 15, 15) == 0x123456);

	gdImageDestroy(im);
	gdImageDestroy(tile);
	return gdNumFailures();
}
