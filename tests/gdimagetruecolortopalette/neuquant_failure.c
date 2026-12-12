/**
 * A failed NeuQuant conversion must leave the truecolor image untouched:
 * the rows allocated for the palette result used to stay attached to it,
 * and were leaked by the next conversion.
 */
#include "gd.h"
#include "gdtest.h"

int main() {
	gdImagePtr im, pal;

	im = gdImageCreateTrueColor(8, 8);
	if (!gdTestAssert(im != NULL)) {
		return 1;
	}
	gdImageFilledRectangle(im, 0, 0, 3, 7, 0xff0000);
	gdImageTrueColorToPaletteSetMethod(im, GD_QUANT_NEUQUANT, 0);

	/* NeuQuant rejects a request for no colors at all */
	gdTestAssert(gdImageTrueColorToPalette(im, 0, 0) == 0);
	gdTestAssert(gdImageTrueColor(im));
	gdTestAssert(im->pixels == NULL);
	gdTestAssert(gdImageGetPixel(im, 0, 0) == 0xff0000);

	pal = gdImageCreatePaletteFromTrueColor(im, 0, 0);
	gdTestAssert(pal == NULL);

	gdTestAssert(gdImageTrueColorToPalette(im, 0, 16) != 0);
	gdTestAssert(!gdImageTrueColor(im));

	gdImageDestroy(im);
	return gdNumFailures();
}
