/* Gradient bar of the duel status */
#include "../types/std.h"

/* span: the colour, the row count, then the four-word descriptor handed to the draw calls */
struct Span {
    uint32_t color;
    uint32_t rows;
    uint32_t start;
    uint32_t zero;
    uint32_t count;
    uint32_t fill;
};

/* builds a four-word span descriptor and issues draw commands through two objects */
GAME_FN(0x424e80, CDECLCALL, uint32_t, Status_DrawGradientSpan,
        (void *draw, void *grad, int32_t x, uint32_t color, int32_t height))
{
    struct Span span;

    if (height <= 0)
        return 0;

    int32_t orig_height = height;

    /* the gradient fills in span and may write back through &height, so height is re-read after every call */
    VCALL(grad, 0x38, &height, &span);

    int32_t count = height;
    int32_t quarter = count / 4;
    int32_t rows = (int32_t)(((uint32_t)quarter + (uint32_t)count) * (uint32_t)orig_height) >> 8;
    span.rows = (uint32_t)rows;
    int32_t first_rows = (int32_t)((uint32_t)rows - (uint32_t)quarter);

    if (first_rows > 0) {
        span.start = 0;
        span.zero = 0;
        span.count = count < first_rows ? (uint32_t)count : (uint32_t)first_rows;
        span.fill = span.color;

        VCALL(draw, 0x08, grad, x, color, &span.start, 0, 0);

        count = height;
    }

    int32_t row = first_rows < 0 ? 0 : first_rows;
    uint32_t y = (uint32_t)row + (uint32_t)x;
    uint32_t left = ((uint32_t)rows - (uint32_t)row) * 0xff;
    uint32_t base = 1u - (uint32_t)x;
    int32_t rows_now = rows;

    while (row < (count < rows_now ? count : rows_now)) {
        uint32_t fill = span.color;
        span.count = base + y;
        span.fill = fill;
        span.start = (uint32_t)row;
        span.zero = 0;

        int32_t shade = (int32_t)left / (count / 4);

        VCALL(draw, 0x10, grad, y, color, shade, &span.start, 0, 0);

        count = height;
        rows_now = (int32_t)span.rows;
        row += 1;
        left -= 0xff;
        y += 1;
    }

    return 0;
}
