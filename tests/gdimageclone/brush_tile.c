/**
 * Brushes and tiles belong to the caller. gdImageClone() used to create
 * private copies of them which nothing could ever free.
 */
#include "gd.h"
#include "gdtest.h"

int main() {
	gdImagePtr im, brush, tile, clone;

	im = gdImageCreateTrueColor(8, 8);
	brush = gdImageCreateTrueColor(2, 2);
	tile = gdImageCreateTrueColor(4, 4);
	if (!gdTestAssert(im != NULL) || !gdTestAssert(brush != NULL) ||
		!gdTestAssert(tile != NULL)) {
		return 1;
	}
	gdImageSetBrush(im, brush);
	gdImageSetTile(im, tile);

	clone = gdImageClone(im);
	if (gdTestAssert(clone != NULL)) {
		gdTestAssert(clone->brush == brush);
		gdTestAssert(clone->tile == tile);
		gdImageDestroy(clone);
	}

	gdImageDestroy(im);
	gdImageDestroy(brush);
	gdImageDestroy(tile);
	return gdNumFailures();
}
