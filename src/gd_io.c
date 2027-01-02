/*
 * io.c
 *
 * Implements the simple I/O 'helper' routines.
 *
 * Not really essential, but these routines were used extensively in GD,
 * so they were moved here. They also make IOCtx calls look better...
 *
 * Written (or, at least, moved) 1999, Philip Warner.
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "gd.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Use this for commenting out debug-print statements. */
/* Just use the first '#define' to allow all the prints... */
/*#define IO_DBG(s) (s) */
#define IO_DBG(s)

#define GD_IO_EOF_CHK(r)                                                                           \
    if (r == EOF) {                                                                                \
        return 0;                                                                                  \
    }

void gdPutC(const unsigned char c, gdIOCtx *ctx)
{
    if (ctx != NULL && ctx->putC != NULL) {
        (ctx->putC)(ctx, c);
    }
}

void gdPutWord(int w, gdIOCtx *ctx)
{
    IO_DBG(printf("Putting word...\n"));
    gdPutC((unsigned char)(w >> 8), ctx);
    gdPutC((unsigned char)(w & 0xFF), ctx);
    IO_DBG(printf("put.\n"));
}

void gdPutInt(int w, gdIOCtx *ctx)
{
    IO_DBG(printf("Putting int...\n"));
    gdPutC((unsigned char)(w >> 24), ctx);
    gdPutC((unsigned char)((w >> 16) & 0xFF), ctx);
    gdPutC((unsigned char)((w >> 8) & 0xFF), ctx);
    gdPutC((unsigned char)(w & 0xFF), ctx);
    IO_DBG(printf("put.\n"));
}

int gdGetC(gdIOCtx *ctx)
{
    if (ctx == NULL || ctx->getC == NULL) {
        return EOF;
    }
    return ((ctx->getC)(ctx));
}

int gdGetByte(int *result, gdIOCtx *ctx)
{
    int r;

    r = gdGetC(ctx);
    if (r == EOF) {
        return 0;
    }

    *result = r;

    return 1;
}

int gdGetWord(int *result, gdIOCtx *ctx)
{
    int r;

    r = gdGetC(ctx);
    if (r == EOF) {
        return 0;
    }

    *result = r << 8;

    r = gdGetC(ctx);
    if (r == EOF) {
        return 0;
    }

    *result += r;

    return 1;
}

int gdGetWordLSB(signed short int *result, gdIOCtx *ctx)
{
    int high = 0, low = 0;
    low = gdGetC(ctx);
    if (low == EOF) {
        return 0;
    }

    high = gdGetC(ctx);
    if (high == EOF) {
        return 0;
    }

    if (result) {
        *result = (high << 8) | low;
    }

    return 1;
}

int gdGetInt(int *result, gdIOCtx *ctx)
{
    int r;
    uint32_t value;

    r = gdGetC(ctx);
    if (r == EOF) {
        return 0;
    }

    value = (uint32_t)r << 24;

    r = gdGetC(ctx);
    if (r == EOF) {
        return 0;
    }

    value |= (uint32_t)r << 16;

    r = gdGetC(ctx);
    if (r == EOF) {
        return 0;
    }

    value |= (uint32_t)r << 8;

    r = gdGetC(ctx);
    if (r == EOF) {
        return 0;
    }

    value |= (uint32_t)r;
    *result = (int32_t)value;

    return 1;
}

int gdGetIntLSB(signed int *result, gdIOCtx *ctx)
{
    int c;
    uint32_t r;

    c = gdGetC(ctx);
    if (c == EOF) {
        return 0;
    }
    r = (uint32_t)c;

    c = gdGetC(ctx);
    if (c == EOF) {
        return 0;
    }
    r |= (uint32_t)c << 8;

    c = gdGetC(ctx);
    if (c == EOF) {
        return 0;
    }
    r |= (uint32_t)c << 16;

    c = gdGetC(ctx);
    if (c == EOF) {
        return 0;
    }
    r |= (uint32_t)c << 24;

    if (result) {
        *result = (int32_t)r;
    }

    return 1;
}

int gdPutBuf(const void *buf, int size, gdIOCtx *ctx)
{
    if (ctx == NULL || ctx->putBuf == NULL) {
        return 0;
    }
    return (ctx->putBuf)(ctx, buf, size);
    IO_DBG(printf("put.\n"));
}

int gdGetBuf(void *buf, int size, gdIOCtx *ctx)
{
    if (ctx == NULL || ctx->getBuf == NULL) {
        return 0;
    }
    return (ctx->getBuf)(ctx, buf, size);
}

/* A context need not support seeking, the source and sink context from
   gdNewSSCtx() does not. Report that as a failed seek or tell instead of
   calling through a null pointer, so readers that need to reposition the
   input fail cleanly on such a context. */
int gdSeek(gdIOCtx *ctx, const int pos)
{
    if (ctx == NULL || ctx->seek == NULL) {
        return 0;
    }
    return ((ctx->seek)(ctx, pos));
}

long gdTell(gdIOCtx *ctx)
{
    if (ctx == NULL || ctx->tell == NULL) {
        return -1;
    }
    return ((ctx->tell)(ctx));
}
