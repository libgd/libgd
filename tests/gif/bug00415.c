#include "gdtest.h"
#include <gd.h>

int main() {
	gdImagePtr im1, im2;

	im1 = gdImageCreate(100, 100);
	gdImageColorAllocate(im1, 0, 0, 0);
	im2 = gdImageCreate(10, 10);
	gdImageColorAllocate(im2, 255, 255, 255);

	FILE *fp = gdTestTempFp();
	if (!fp)
		return 4;
	gdImageGifAnimBegin(im1, fp, 0, 0);
	gdImageGifAnimAdd(im1, fp, 1, 0, 0, 100, 1, NULL);
	gdImageGifAnimAdd(im2, fp, 1, 0, 0, 100, 1, im1);
	// replacing `im2` with `NULL` in the following line succeeds
	gdImageGifAnimAdd(im1, fp, 1, 0, 0, 100, 1, im2);
	gdImageGifAnimEnd(fp);
	fclose(fp);

	/* Same colour in a smaller previous frame: the optimized-frame
	   scan must not read past the previous image, including in the
	   transparent-colour pass. */
	{
		gdImagePtr im3 = gdImageCreate(64, 64);
		gdImagePtr im4 = gdImageCreate(1, 1);
		int black3 = gdImageColorAllocate(im3, 0, 0, 0);
		gdImageColorAllocate(im4, 0, 0, 0);
		gdImageColorTransparent(im3, black3);
		fp = gdTestTempFp();
		if (!fp)
			return 4;
		gdImageGifAnimBegin(im3, fp, 1, 0);
		gdImageGifAnimAdd(im3, fp, 1, 0, 0, 100, 1, im4);
		gdImageGifAnimEnd(fp);
		fclose(fp);
		gdImageDestroy(im3);
		gdImageDestroy(im4);
	}

	gdImageDestroy(im1);
	gdImageDestroy(im2);

	return 0;
}