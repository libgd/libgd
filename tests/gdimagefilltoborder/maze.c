/* A fill to a border along a long, winding path reaches the end of the path. */
#include "gd.h"
#include "gdtest.h"

#define SIZE 1000

int main()
{
	gdImagePtr im;
	int white, red, x;

	im = gdImageCreateTrueColor(SIZE, SIZE);
	white = gdTrueColor(255, 255, 255);
	red = gdTrueColor(255, 0, 0);

	/* Walls on every other column, open at the bottom and the top in turn, leave a path one
	 * pixel wide that runs down and up the whole image. */
	for (x = 1; x < SIZE; x += 2) {
		if (x % 4 == 1) {
			gdImageLine(im, x, 0, x, SIZE - 2, white);
		} else {
			gdImageLine(im, x, 1, x, SIZE - 1, white);
		}
	}

	gdImageFillToBorder(im, 0, 0, white, red);

	gdTestAssert(gdImageGetPixel(im, SIZE - 2, 0) == red);
	gdTestAssert(gdImageGetPixel(im, SIZE - 2, SIZE - 1) == red);

	gdImageDestroy(im);
	return gdNumFailures();
}
