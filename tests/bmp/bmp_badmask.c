/* A BI_BITFIELDS BMP whose red mask (0x80010000) is not a contiguous
 * run of bits must be rejected.  Scaling the extracted value by the
 * length of the lowest run produced a red channel of 8356095, which
 * overflowed the signed shift in gdTrueColorAlpha() (UBSan:
 * "left shift of 8356095 by 16 places cannot be represented in
 * type 'int'"). */

#include "gd.h"
#include "gdtest.h"

#include <string.h>

static void put32(unsigned char *p, unsigned int v)
{
	p[0] = v & 0xFF;
	p[1] = (v >> 8) & 0xFF;
	p[2] = (v >> 16) & 0xFF;
	p[3] = (v >> 24) & 0xFF;
}

static void put16(unsigned char *p, unsigned int v)
{
	p[0] = v & 0xFF;
	p[1] = (v >> 8) & 0xFF;
}

/* 1x1, 32bpp, BI_BITFIELDS, with the given channel masks. */
static gdImagePtr load_with_masks(unsigned int red, unsigned int green,
				  unsigned int blue)
{
	unsigned char bmp[70];

	memset(bmp, 0, sizeof(bmp));
	memcpy(bmp, "BM", 2);
	put32(bmp + 2, sizeof(bmp)); /* file size */
	put32(bmp + 10, 66);	     /* pixel data offset */
	put32(bmp + 14, 40);	     /* BITMAPINFOHEADER */
	put32(bmp + 18, 1);	     /* width */
	put32(bmp + 22, 1);	     /* height */
	put16(bmp + 26, 1);	     /* planes */
	put16(bmp + 28, 32);	     /* depth */
	put32(bmp + 30, 3);	     /* BI_BITFIELDS */
	put32(bmp + 34, 4);	     /* image size */
	put32(bmp + 54, red);
	put32(bmp + 58, green);
	put32(bmp + 62, blue);
	put32(bmp + 66, 0x80010000U); /* pixel */

	return gdImageCreateFromBmpPtr(sizeof(bmp), bmp);
}

int main()
{
	gdImagePtr im;

	/* Non-contiguous red mask: rejected. */
	im = load_with_masks(0x80010000U, 0x0000FF00U, 0x000000FFU);
	gdTestAssert(im == NULL);
	if (im) {
		gdImageDestroy(im);
	}

	/* Ordinary contiguous masks: still accepted. */
	im = load_with_masks(0x00FF0000U, 0x0000FF00U, 0x000000FFU);
	gdTestAssert(im != NULL);
	if (im) {
		gdImageDestroy(im);
	}

	return gdNumFailures();
}
