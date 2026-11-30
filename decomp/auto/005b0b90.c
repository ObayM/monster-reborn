#include "../decomp.h"

/* picks and sorts candidate slots, then tries each until one succeeds; stores the result at 0xa579a6 */
GAME_FN(0x5b0b90, CDECLCALL, uint32_t, sub_5b0b90, (uint32_t param_1)) {
    int32_t arr[5];
    int32_t n = 0;
    int32_t i, j, k;
    uint32_t p;

    GAME_VAR(uint16_t, 0xa579a6) = (uint16_t)(GAME_VAR(uint16_t, 0xa579a6) & 0xf3f9);
    GAME_VAR(uint16_t, 0xa579a8) = 0;

    for (i = 0; i < 5; i++) {
        if (CALL_CDECL(0x56b730, param_1, i, 1)) {
            arr[n] = i;
            n++;
        }
    }
    if (n == 0)
        return 0;

    p = param_1;
    if (n - 1 > 0) {
        int32_t o = 0;
        do {
            uint32_t best = 0xffffffff;
            int32_t bestidx = o;
            if (o < n) {
                uint32_t sel = p & 1;
                uint32_t base = sel * 0xd44;
                for (j = o; j < n; j++) {
                    int32_t c = arr[j];
                    uint32_t r = CALL_CDECL(0x56f690, p, c);
                    uint32_t w = GAME_VAR(uint16_t, 0xa55d74 + (uint32_t)c * 0x90 + base) & 0xfff;
                    uint32_t v = CALL_CDECL(0x4022e0, w) & 0xffff;
                    uint32_t cls = 2;
                    if (v <= 0x2f9) {
                        if (v == 0x2f9 || v == 0x226 || v == 0x2e8)
                            cls = 3;
                    } else if (v == 0x5f3) {
                        cls = 1;
                    }
                    uint32_t val = ((cls & 0xffff) << 16) | (r & 0xffff);
                    if (val < best) {
                        best = val;
                        bestidx = j;
                    }
                }
            }
            {
                int32_t t = arr[o];
                arr[o] = arr[bestidx];
                arr[bestidx] = t;
            }
            o++;
        } while (o < n - 1);
    }

    for (k = 0; k < n; k++) {
        int32_t c = arr[k];
        CALL_CDECL(0x56f690, p, c);
        if (CALL_CDECL(0x5b0d90, p, c, 1, &param_1)) {
            CALL_CDECL(0x5bde10, 0xa579a6, &param_1, 4);
            GAME_VAR(uint8_t, 0xa579a6) |= 4;
            return 1;
        }
    }
    return 0;
}
