    #include "gd.h"
    #include "gdtest.h"

    #include <string.h>

    /* A source and sink context has no seek or tell. Readers that need to
       reposition the input must fail cleanly on it instead of calling
       through a null pointer. */

    typedef struct {
        const unsigned char *data;
        int size;
        int pos;
    } mem_src;

    static int mem_source(void *context, char *buf, int len)
    {
        mem_src *m = (mem_src *)context;
        int remain = m->size - m->pos;

        if (remain <= 0) {
            return 0;
        }
        if (len > remain) {
            len = remain;
        }
        memcpy(buf, m->data + m->pos, len);
        m->pos += len;
        return len;
    }

    int main(void)
    {
        gdImagePtr im;
        gdImagePtr out;
        void *data;
        int size = 0;
        mem_src m;
        gdSource src;
        gdIOCtx *ctx;

        im = gdImageCreateTrueColor(4, 3);
        gdTestAssert(im != NULL);
        gdImageFilledRectangle(im, 0, 0, 3, 2, gdTrueColor(200, 30, 40));
        data = gdImageBmpPtr(im, &size, 0);
        gdTestAssert(data != NULL && size > 0);
        gdImageDestroy(im);

        m.data = (const unsigned char *)data;
        m.size = size;
        m.pos = 0;
        src.source = mem_source;
        src.context = &m;
        ctx = gdNewSSCtx(&src, NULL);
        gdTestAssert(ctx != NULL);
        out = gdImageCreateFromBmpCtx(ctx);
        gdTestAssert(out == NULL);
        ctx->gd_free(ctx);

        m.pos = 0;
        ctx = gdNewSSCtx(&src, NULL);
        gdTestAssert(ctx != NULL);
        out = gdImageReadCtx(ctx);
        gdTestAssert(out == NULL);
        ctx->gd_free(ctx);

        /* The same bytes still decode from a seekable context. */
        ctx = gdNewDynamicCtxEx(size, data, 0);
        gdTestAssert(ctx != NULL);
        out = gdImageReadCtx(ctx);
        gdTestAssert(out != NULL);
        if (out != NULL) {
            gdTestAssert(gdImageSX(out) == 4 && gdImageSY(out) == 3);
            gdImageDestroy(out);
        }
        ctx->gd_free(ctx);

        gdFree(data);
        return gdNumFailures();
    }
