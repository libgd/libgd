/* Regression test for gdSpanHorizontalClip().
 *
 * Intersecting two coverage runs that interleave on the same scanline yields
 * more spans than either input holds, so the result buffer has to be sized
 * from the sum of the input sizes, not from their maximum.
 */

#include "gd_vector2d_private.h"
#include "gd_span_rle.h"
#include "gdhelpers.h"
#include "gdtest.h"

#include <string.h>

static gdSpanRlePtr make_rle(const gdSpan *spans, int count)
{
    gdSpanRlePtr rle = gdSpanRleCreate();

    gdTestAssert(rle != NULL);
    _rle_spans_allocate(rle->spans, count);
    gdTestAssert(rle->spans.data != NULL);
    memcpy(rle->spans.data, spans, (size_t)count * sizeof(*spans));
    rle->spans.size = count;
    return rle;
}

static void assert_span(const gdSpan *span, int x, int len, int y)
{
    gdTestAssert(span->x == x);
    gdTestAssert(span->len == len);
    gdTestAssert(span->y == y);
}

static void test_interleaved_spans(void)
{
    /* {x, y, len, coverage} */
    static const gdSpan a_spans[] = {{0, 0, 3, 255}, {3, 0, 3, 255}};
    static const gdSpan b_spans[] = {{0, 0, 1, 255}, {1, 0, 3, 255}, {4, 0, 3, 255}};
    gdSpanRlePtr a = make_rle(a_spans, 2);
    gdSpanRlePtr b = make_rle(b_spans, 3);
    gdSpanRlePtr result = gdSpanHorizontalClip(a, b);

    gdTestAssert(result != NULL);
    gdTestAssert(result->spans.size == 4);
    gdTestAssert(result->spans.size <= result->spans.capacity);
    assert_span(&result->spans.data[0], 0, 1, 0);
    assert_span(&result->spans.data[1], 1, 2, 0);
    assert_span(&result->spans.data[2], 3, 1, 0);
    assert_span(&result->spans.data[3], 4, 2, 0);
    gdTestAssert(result->x == 0);
    gdTestAssert(result->y == 0);
    gdTestAssert(result->w == 6);
    gdTestAssert(result->h == 1);

    gdSpanRleDestroy(result);
    gdSpanRleDestroy(b);
    gdSpanRleDestroy(a);
}

int main(void)
{
    test_interleaved_spans();
    return gdNumFailures();
}
