/**
 * Test that a dynamic IO context refuses to write past INT_MAX
 *
 * A dynamic IO context grows on demand, but the position and the size of the
 * data to append are ints. When the position is close to INT_MAX, `pos + size`
 * overflows to a negative number, the growth check is skipped and the memcpy
 * that follows writes roughly 2 GB past the start of the buffer.
 *
 * A seek to a huge offset is enough to bring the position there: the seek only
 * doubles the buffer and does not reject an offset it cannot cover.
 *
 * See also <https://github.com/libgd/libgd/issues/1053>
 */

#include "gd.h"
#include "gdtest.h"
#include <limits.h>

int main() {
	gdIOCtxPtr ctx;
	char buf[16] = {0};

	ctx = gdNewDynamicCtx(1024, NULL);
	gdTestAssert(ctx != NULL);

	/* Put the position 8 bytes below INT_MAX, so that a 16 byte write can
	 * not be represented as an int offset. */
	gdTestAssert(ctx->seek(ctx, INT_MAX - 7));

	/* This used to overflow bytesNeeded to a negative value and write out of
	 * bounds instead of failing. */
	gdTestAssert(ctx->putBuf(ctx, buf, 16) == -1);

	/* A negative size is rejected as well. */
	gdTestAssert(ctx->putBuf(ctx, buf, -5) == -1);

	/* Writing at a sane position must still work. */
	gdTestAssert(ctx->seek(ctx, 0));
	gdTestAssert(ctx->putBuf(ctx, buf, 16) == 16);

	ctx->gd_free(ctx);

	return gdNumFailures();
}
