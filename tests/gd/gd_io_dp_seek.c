#include "gd.h"
#include "gd_io.h"
#include <string.h>

/* A far seek on a dynamic-pointer context must not leave
 * logicalSize > realSize, which exposed uninitialized heap
 * bytes through gdDPExtractData. The gap must read as zeros. */
int main(void)
{
    gdIOCtxPtr ctx;
    unsigned char *data;
    int size = 0;
    int i;

    ctx = gdNewDynamicCtx(16, NULL);
    if (ctx == NULL) {
        return 1;
    }
    if (ctx->putBuf(ctx, "ABCD", 4) != 4) {
        return 2;
    }
    if (!ctx->seek(ctx, 100000)) {
        return 3;
    }
    data = gdDPExtractData(ctx, &size);
    if (data == NULL || size != 100000 || memcmp(data, "ABCD", 4) != 0) {
        return 4;
    }
    for (i = 4; i < size; i++) {
        if (data[i] != 0) {
            return 5;
        }
    }
    gdFree(data);
    ctx->gd_free(ctx);

    return 0;
}
