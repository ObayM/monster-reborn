#include "../decomp.h"

/* draws sparse 4x2 rectangles from p2 onto p1; dense mode draws the whole area directly */
static uint32_t GetVtblEntry_54f410(uint32_t obj, uint32_t off) {
    uint32_t vt = FIELD(uint32_t, (void *)obj, 0);
    return FIELD(uint32_t, (void *)vt, off);
}

GAME_FN(0x54f410, CDECLCALL, uint32_t, DrawSparseRects_54f410,
        (uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4,
         uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8))
{
    uint32_t p1 = a1, p2 = a2, p3 = a3, p4 = a4;
    uint32_t p5 = a5, p6 = a6, p7 = a7, p8 = a8;

    if ((int32_t)p5 <= 0) {
        return 0;
    }

    if ((int32_t)p5 >= 0x100) {
        switch (p6) {
        case 0:
            return CALL_THIS(GetVtblEntry_54f410(p1, 0x0c), p1,
                             p2, p3, p4, 0u, 0u, p8);
        case 1:
            return CALL_THIS(GetVtblEntry_54f410(p1, 0x08), p1,
                             p2, p3, p4, 0u, 0u, p8);
        case 2:
            return CALL_THIS(GetVtblEntry_54f410(p1, 0x20), p1,
                             p2, p3, p4, p7, 0u, 0u, p8);
        case 3:
            return CALL_THIS(GetVtblEntry_54f410(p1, 0x4c), p1,
                             p2, p3, p4, 0u, 0u, p8);
        }
    }

    uint8_t *gf = (uint8_t *)guest_frame();

    FIELD(uint32_t, gf, 0x04) = 0;
    FIELD(uint32_t, gf, 0x08) = 0;
    FIELD(uint32_t, gf, 0x28) = p2;

    CALL_THIS(GetVtblEntry_54f410(p2, 0x38), p2,
              (uint32_t)(gf + 0x04), (uint32_t)(gf + 0x28));

    int32_t height = (int32_t)FIELD(uint32_t, gf, 0x28);
    FIELD(uint32_t, gf, 0x00) = 0;
    if (height <= 0) {
        return 0;
    }

    int32_t width = (int32_t)FIELD(uint32_t, gf, 0x04);
    int32_t y = 0;

    do {
        int32_t x = 0;
        FIELD(uint32_t, gf, 0x24) = 0;

        if (width > 0) {
            FIELD(uint32_t, gf, 0x08) = (uint32_t)y << 8;

            do {
                uint32_t rv = CALL_CDECL(0x5c3c02);
                int32_t rb = (int32_t)(rv & 0xffu);

                int32_t num = (int32_t)FIELD(uint32_t, gf, 0x08);
                int32_t q = num / height;
                int32_t thresh = (int32_t)((uint32_t)q + (p5 + p5 - 0x100u));

                if (rb <= thresh) {
                    FIELD(uint32_t, gf, 0x0c) = 4;

                    int32_t left = x;
                    if (left < 0) {
                        left = 0;
                    }
                    int32_t top = y;
                    if (top < 0) {
                        top = 0;
                    }

                    int32_t spanW;
                    if (left + 4 <= width) {
                        spanW = 4;
                    } else {
                        spanW = width - left;
                    }

                    int32_t spanH;
                    if (top + 2 <= height) {
                        spanH = 2;
                    } else {
                        spanH = height - top;
                    }

                    uint32_t right = (uint32_t)left + (uint32_t)spanW;
                    uint32_t bottom = (uint32_t)top + (uint32_t)spanH;

                    CALL_STD(GAME_VAR(uint32_t, 0x5da2ac),
                             (uint32_t)(gf + 0x10),
                             (uint32_t)left, (uint32_t)top,
                             right, bottom);

                    if (p6 <= 3) {
                        uint32_t xArg = (uint32_t)left + p3;
                        uint32_t yArg = (uint32_t)top + p4;

                        switch (p6) {
                        case 0:
                            CALL_THIS(GetVtblEntry_54f410(p1, 0x0c), p1,
                                      p2, xArg, yArg,
                                      (uint32_t)(gf + 0x10), 0u, p8);
                            break;
                        case 1:
                            CALL_THIS(GetVtblEntry_54f410(p1, 0x08), p1,
                                      p2, xArg, yArg,
                                      (uint32_t)(gf + 0x10), 0u, p8);
                            break;
                        case 2:
                            CALL_THIS(GetVtblEntry_54f410(p1, 0x20), p1,
                                      p2, xArg, yArg, p7,
                                      (uint32_t)(gf + 0x10), 0u, p8);
                            break;
                        case 3:
                            CALL_THIS(GetVtblEntry_54f410(p1, 0x4c), p1,
                                      p2, xArg, yArg,
                                      (uint32_t)(gf + 0x10), 0u, p8);
                            break;
                        }
                    }
                }

                x += 4;
                FIELD(uint32_t, gf, 0x24) = (uint32_t)x;
            } while (x < width);
        }

        y += 2;
        FIELD(uint32_t, gf, 0x00) = (uint32_t)y;
    } while (y < height);

    return 0;
}
