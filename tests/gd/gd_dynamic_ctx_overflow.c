/**
 * Regression test for #1053.
 *
 * The dynamic (in-memory) gdIOCtx grew its backing buffer with a signed
 * "bytesNeeded = pos + size" computation. A sufficiently large append could
 * overflow that signed int, wrap negative, pass the "do we need to grow?"
 * check and then memcpy() far past the end of the buffer -- a heap
 * out-of-bounds write driven by attacker-controlled input.
 *
 * This test exercises the dynamic context directly (no image codec required):
 *
 *   1. test_normal() writes a known payload across several real buffer grows
 *      and checks the extracted bytes are byte-for-byte correct, so the fix
 *      does not regress ordinary writes.
 *
 *   2. test_overflow_guarded() asks the context to append a size that would
 *      make pos + size overflow INT_MAX. The fix must reject the append
 *      (putBuf reports failure) instead of overflowing and writing out of
 *      bounds; on the unpatched code this append crashes.
 */

#include <limits.h>
#include <string.h>

#include "gd.h"
#include "gdtest.h"

static int test_normal(void)
{
	gdIOCtx *ctx;
	const char *msg = "The quick brown fox jumps over the lazy dog. ";
	size_t mlen = strlen(msg);
	size_t reps = 1000;
	size_t total = mlen * reps;
	size_t i;
	int sz = 0;
	char *data;
	int ok;

	/* A tiny initial size forces several real buffer grows. */
	ctx = gdNewDynamicCtx(4, NULL);
	if (!gdTestAssert(ctx != NULL)) {
		return 1;
	}

	for (i = 0; i < reps; i++) {
		ctx->putBuf(ctx, msg, (int)mlen);
	}

	data = (char *)gdDPExtractData(ctx, &sz);
	ctx->gd_free(ctx);

	ok = (data != NULL)
	     && ((size_t)sz == total)
	     && (memcmp(data, msg, mlen) == 0)
	     && (memcmp(data + total - mlen, msg, mlen) == 0);
	gdFree(data);

	if (!gdTestAssertMsg(ok,
	                     "dynamic ctx round-trip corrupted: extracted %d of %zu bytes\n",
	                     sz, total)) {
		return 1;
	}
	return 0;
}

static int test_overflow_guarded(void)
{
	gdIOCtx *ctx;
	char buf[16];
	int written_ok;
	int written_overflow;

	ctx = gdNewDynamicCtx(1024, NULL);
	if (!gdTestAssert(ctx != NULL)) {
		return 1;
	}

	memset(buf, 0x41, sizeof(buf));

	/* Advance the write position to a small, valid offset. */
	written_ok = ctx->putBuf(ctx, buf, (int)sizeof(buf));

	/* Now ask to append INT_MAX more bytes from the same small buffer.
	 * pos + size overflows a signed int; the fix must reject this before
	 * computing a grow size or copying anything. */
	written_overflow = ctx->putBuf(ctx, buf, INT_MAX);
	ctx->gd_free(ctx);

	if (!gdTestAssertMsg(written_ok == (int)sizeof(buf),
	                     "valid append should succeed: putBuf returned %d\n",
	                     written_ok)) {
		return 1;
	}
	if (!gdTestAssertMsg(written_overflow == -1,
	                     "overflowing append must fail: putBuf returned %d\n",
	                     written_overflow)) {
		return 1;
	}
	return 0;
}

int main(void)
{
	int status = 0;

	status |= test_normal();
	status |= test_overflow_guarded();

	return status;
}
