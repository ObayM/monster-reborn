#include "../decomp.h"

/* splits/tiles a draw operation across a range using virtual callbacks */
GAME_FN(0x558880, CDECLCALL, uint32_t, sub_558880,
        (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5,
         uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9, uint32_t a10)) {
    int32_t cnt = (int32_t)a5;

    if (cnt <= 0) {
        return 0;
    }

    if (cnt >= 0x100 && a7 <= 3u) {
        uint32_t vt = *(volatile uint32_t *)a2;

        switch (a7) {
        case 0:
            return CALL_THIS(*(uint32_t *)(vt + 0x0c), a2, a1, a3, a4, 0, 0, a10);
        case 1:
            return CALL_THIS(*(uint32_t *)(vt + 0x08), a2, a1, a3, a4, 0, 0, a10);
        case 2:
            return CALL_THIS(*(uint32_t *)(vt + 0x20), a2, a1, a3, a4, a8, 0, 0, a10);
        default:
            return CALL_THIS(*(uint32_t *)(vt + 0x4c), a2, a1, a3, a4, 0, 0, a10);
        }
    }

    /* the a1 slot receives the height and the a5 slot counts the position */
    uint32_t obj = a1;
    uint32_t width;
    CALL_THIS(*(uint32_t *)(*(uint32_t *)obj + 0x38), obj, &width, &a1);

    int32_t n = (int32_t)(a1 + a9 + 1u) / (int32_t)a9;
    int32_t total = (int32_t)(((uint32_t)n + a9) * (uint32_t)cnt) / 256;
    uint32_t rect[4];
    rect[0] = 0;
    rect[2] = width;
    if (n <= 0) {
        return 0;
    }

    a5 = 0;
    int32_t i = 0, rem = total;
    do {
        if (i >= total) {
            break;
        }
        uint32_t chunk = rem > (int32_t)a9 ? a9 : (uint32_t)rem;
        uint32_t start, end;
        if ((uint8_t)a6 != 0) {
            start = a5;
            end = a5 + chunk;
        } else {
            end = a1 - a5;
            start = end - chunk;
        }
        if ((int32_t)end > (int32_t)a1) {
            end = a1 - 1u;
        }
        if ((int32_t)start < 0) {
            start = 0;
        }
        rect[1] = start;
        rect[3] = end;

        uint32_t y = start + a4;
        switch (a7) {
        case 0:
            CALL_THIS(*(uint32_t *)(*(uint32_t *)a2 + 0x0c), a2, obj, a3, y, rect, 0, a10);
            break;
        case 1:
            CALL_THIS(*(uint32_t *)(*(uint32_t *)a2 + 0x08), a2, obj, a3, y, rect, 0, a10);
            break;
        case 2:
            CALL_THIS(*(uint32_t *)(*(uint32_t *)a2 + 0x20), a2, obj, a3, y, a8, rect, 0, a10);
            break;
        case 3:
            CALL_THIS(*(uint32_t *)(*(uint32_t *)a2 + 0x4c), a2, obj, a3, y, rect, 0, a10);
            break;
        }

        i++;
        rem--;
        a5 += a9;
    } while (i < n);

    return 0;
}
