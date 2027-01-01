/* A BI_BITFIELDS BMP whose red mask (0x80010000) is not a contiguous
 * run of bits must be rejected.  Scaling the extracted value by the
 * length of the lowest run produced a red channel of 8356095, which
 * overflowed the signed shift in gdTrueColorAlpha() (UBSan:
 * "left shift of 8356095 by 16 places cannot be represented in
 * type 'int'").
 *
 * The alpha mask is checked the same way when it can be extracted
 * from a pixel, but a V4/V5 BI_RGB header may carry an alpha mask
 * above the pixel depth (e.g. 0xFF000000 for 16bpp); such a file
 * must still load. */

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

/* 1x1 BMP with the given header length, depth, compression and masks.
 * The masks sit at the usual offset right after the 40-byte info
 * header fields; for a 40-byte header with BI_BITFIELDS /
 * BI_ALPHABITFIELDS they follow the header instead, at the same
 * file offset. */
static gdImagePtr load_with_masks(int header_len, int depth, unsigned int enctype,
				  unsigned int red, unsigned int green,
				  unsigned int blue, unsigned int alpha)
{
	unsigned char bmp[160];
	unsigned int pixel_off = 14 + header_len;
	unsigned int row_bytes = ((depth + 31) / 32) * 4;

	if (header_len == 40 && enctype == 3) { /* BI_BITFIELDS: RGB masks */
		pixel_off = 66;
	} else if (header_len == 40 && enctype == 6) { /* BI_ALPHABITFIELDS */
		pixel_off = 70;
	}

	memset(bmp, 0, sizeof(bmp));
	memcpy(bmp, "BM", 2);
	put32(bmp + 2, pixel_off + row_bytes); /* file size */
	put32(bmp + 10, pixel_off);	       /* pixel data offset */
	put32(bmp + 14, header_len);
	put32(bmp + 18, 1); /* width */
	put32(bmp + 22, 1); /* height */
	put16(bmp + 26, 1); /* planes */
	put16(bmp + 28, depth);
	put32(bmp + 30, enctype);
	put32(bmp + 34, row_bytes); /* image size */
	put32(bmp + 54, red);
	put32(bmp + 58, green);
	put32(bmp + 62, blue);
	put32(bmp + 66, alpha);
	put32(bmp + pixel_off, 0xFFFFFFFFU); /* pixel */

	return gdImageCreateFromBmpPtr(pixel_off + row_bytes, bmp);
}

int main()
{
	gdImagePtr im;

	/* Non-contiguous red mask (BI_BITFIELDS): rejected. */
	im = load_with_masks(40, 32, 3, 0x80010000U, 0x0000FF00U, 0x000000FFU, 0);
	gdTestAssert(im == NULL);
	if (im) {
		gdImageDestroy(im);
	}

	/* Ordinary contiguous masks: still accepted. */
	im = load_with_masks(40, 32, 3, 0x00FF0000U, 0x0000FF00U, 0x000000FFU, 0);
	gdTestAssert(im != NULL);
	if (im) {
		gdImageDestroy(im);
	}

	/* Non-contiguous alpha mask (BI_ALPHABITFIELDS): rejected. */
	im = load_with_masks(40, 32, 6, 0x00F00000U, 0x0000F000U, 0x000000F0U,
			     0x80010000U);
	gdTestAssert(im == NULL);
	if (im) {
		gdImageDestroy(im);
	}

	/* Alpha mask overlapping the red mask: rejected. */
	im = load_with_masks(40, 32, 6, 0x00FF0000U, 0x0000FF00U, 0x000000FFU,
			     0x00FF0000U);
	gdTestAssert(im == NULL);
	if (im) {
		gdImageDestroy(im);
	}

	/* Ordinary contiguous alpha mask: accepted. */
	im = load_with_masks(40, 32, 6, 0x00FF0000U, 0x0000FF00U, 0x000000FFU,
			     0xFF000000U);
	gdTestAssert(im != NULL);
	if (im) {
		gdImageDestroy(im);
	}

	/* V4 BI_RGB, 16bpp, alpha mask above the pixel depth: the file
	 * is valid and must still load. */
	im = load_with_masks(108, 16, 0, 0x7C00U, 0x03E0U, 0x001FU, 0xFF000000U);
	gdTestAssert(im != NULL);
	if (im) {
		gdImageDestroy(im);
	}

	/* V4 BI_RGB, 32bpp, non-contiguous alpha mask inside the pixel:
	 * alpha is extracted from the pixel, so this is rejected. */
	im = load_with_masks(108, 32, 0, 0x00F00000U, 0x0000F000U, 0x000000F0U,
			     0x80010000U);
	gdTestAssert(im == NULL);
	if (im) {
		gdImageDestroy(im);
	}

	return gdNumFailures();
}
