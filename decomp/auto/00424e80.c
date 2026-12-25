#include "../decomp.h"

/* builds a four-word span descriptor and issues draw commands through two objects */
GAME_FN(0x424e80, CDECLCALL, uint32_t, Status_DrawGradientSpan,
        (uint32_t draw, uint32_t grad, int32_t x, uint32_t color, int32_t height))
{
    /* span[0] colour, span[1] row count, span[2..5] the descriptor handed to the draw calls */
    uint32_t span[6];
    int32_t orig_height, count, quarter, rows, first_rows, rows_now, row, limit, quarter_now, shade;
    uint32_t y, scaled, left, base, level;

    if (height <= 0)
        return 0;

    orig_height = height;

    /* the gradient object fills in span and may write back through &height, so height is re-read after every call */
    CALL_THIS(*(uint32_t *)(*(uint32_t *)grad + 0x38), grad,
              (uint32_t)&height, (uint32_t)&span[0]);

    count = height;
    quarter = count / 4;
    rows = (int32_t)(((uint32_t)quarter + (uint32_t)count) * (uint32_t)orig_height) >> 8;
    span[1] = (uint32_t)rows;
    first_rows = (int32_t)((uint32_t)rows - (uint32_t)quarter);

    if (first_rows > 0) {
        span[2] = 0;
        span[3] = 0;
        span[4] = (count < first_rows) ? (uint32_t)count : (uint32_t)first_rows;
        span[5] = span[0];

        CALL_THIS(*(uint32_t *)(*(uint32_t *)draw + 0x08), draw,
                  grad, (uint32_t)x, color,
                  (uint32_t)&span[2], 0, 0);

        count = height;
    }

    row = first_rows < 0 ? 0 : first_rows;
    y = (uint32_t)row + (uint32_t)x;
    scaled = (uint32_t)rows - (uint32_t)row;
    left = (scaled << 8) - scaled;
    base = 1u - (uint32_t)x;

    rows_now = rows;
    for (;;) {
        limit = (count < rows_now) ? count : rows_now;
        if (row >= limit)
            break;

        level = span[0];
        span[4] = base + y;
        span[5] = level;
        span[2] = (uint32_t)row;
        span[3] = 0;

        quarter_now = count / 4;
        shade = (int32_t)left / quarter_now;

        CALL_THIS(*(uint32_t *)(*(uint32_t *)draw + 0x10), draw,
                  grad, y, color, (uint32_t)shade,
                  (uint32_t)&span[2], 0, 0);

        count = height;
        rows_now = (int32_t)span[1];
        row += 1;
        left -= 0xff;
        y += 1;
    }

    return 0;
}
