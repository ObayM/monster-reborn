#include "../decomp.h"

GAME_FN(0x4686e0, THISCALL, void, sub_4686e0, (uint8_t *self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)) {
    uint32_t firstCount = 0;
    uint32_t idx = FIELD(uint32_t, self, 0x204);
    uint8_t *block = self + (idx << 4);
    uint8_t *rec = (uint8_t *)FIELD(uint32_t, block, 0x24);
    uint8_t *endp = (uint8_t *)FIELD(uint32_t, block, 0x28);

    while (rec != endp) {
        uint32_t obj = FIELD(uint32_t, rec, 4);
        if (FIELD(uint32_t, (void *)obj, 0x44) != 0 ||
            GAME_VAR(uint32_t, 0x5f3398) == obj) {
            uint32_t card = FIELD(uint32_t, (void *)obj, 0x50);
            if (CALL_CDECL(0x5be190, card) == 0) {
                CALL_THIS(0x4757c0, GAME_VAR(uint32_t, 0x5f3384) + 0x61d4,
                          0xa, 0x190, 0x12c);
                CALL_CDECL(0x5c03d0, 0x10000001u, 0);
                uint32_t g = GAME_VAR(uint32_t, 0x5f33e4);
                FIELD(uint32_t, (void *)g, 0x108) = 0;
                FIELD(uint8_t, (void *)g, 0x10c) = 1;
            }

            uint32_t arg1val = *(uint32_t *)arg1;
            uint32_t idx2 = FIELD(uint32_t, self, 0x204);
            uint32_t obj2 = FIELD(uint32_t, rec, 4);
            uint32_t card2 = FIELD(uint32_t, (void *)obj2, 0x50);
            uint32_t r = CALL_THIS(0x467920, self, card2, idx2, arg1val);
            if ((uint8_t)r != 0) {
                firstCount++;
            }
        }

        rec += 0x10;
        idx = FIELD(uint32_t, self, 0x204);
        block = self + (idx << 4);
        endp = (uint8_t *)FIELD(uint32_t, block, 0x28);
    }

    uint8_t cVar5 = (uint8_t)CALL_THIS(0x4679b0, self, *(uint32_t *)arg1, firstCount);
    uint8_t skipVector = (cVar5 == 0);

    if (FIELD(uint32_t, self, 0x8ec) == 1) {
        uint32_t r640 = CALL_THIS(0x468640, self, *(uint32_t *)arg1, firstCount, arg3);
        if (r640 == 0) {
            return;
        }
    }

    if (skipVector) {
        return;
    }

    uint32_t idxStart = FIELD(uint32_t, self, 0x204);
    uint32_t secondCount = 0;
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *elem = frame + 0x10;
    uint8_t *vec = frame + 0x18;

    block = self + (idxStart << 4);
    rec = (uint8_t *)FIELD(uint32_t, block, 0x24);

    vec[0] = (uint8_t)arg4;
    FIELD(uint32_t, vec, 4) = 0;
    FIELD(uint32_t, vec, 8) = 0;
    FIELD(uint32_t, vec, 12) = 0;
    endp = (uint8_t *)FIELD(uint32_t, block, 0x28);

    while (rec != endp) {
        uint32_t obj = FIELD(uint32_t, rec, 4);
        int pred = (FIELD(uint32_t, (void *)obj, 0x44) != 0 ||
                    GAME_VAR(uint32_t, 0x5f3398) == obj);
        uint8_t ok = 0;

        if (pred) {
            uint32_t idxNow = FIELD(uint32_t, self, 0x204);
            uint32_t card = FIELD(uint32_t, (void *)obj, 0x50);
            ok = (uint8_t)CALL_THIS(0x467920, self, card, idxNow, *(uint32_t *)arg1);
        }

        if (!pred || ok == 0) {
            rec += 0x10;
        } else {
            uint32_t obj2 = FIELD(uint32_t, rec, 4);
            if (FIELD(uint32_t, (void *)obj2, 0x44) != 0) {
                FIELD(uint32_t, (void *)obj2, 0x44) = 0;
            }

            uint32_t p = CALL_CDECL(0x54a1d0, 4);
            if (p != 0) {
                uint32_t obj3 = FIELD(uint32_t, rec, 4);
                *(uint32_t *)p = FIELD(uint32_t, (void *)obj3, 0x50);
            } else {
                p = 0;
            }

            FIELD(uint32_t, elem, 4) = p;
            elem[0] = (p != 0) ? 1 : 0;

            uint32_t pos = FIELD(uint32_t, vec, 8);
            CALL_THIS(0x45bdf0, vec, pos, 1, elem);

            if (elem[0] != 0) CALL_CDECL(0x54a2d0, FIELD(uint32_t, elem, 4));

            uint32_t idxCall = FIELD(uint32_t, self, 0x204);
            CALL_THIS(0x466e80, self, idxCall, rec, arg1, *(uint8_t *)arg2);

            secondCount++;
            if (FIELD(uint32_t, self, 0x204) == 3) {
                rec += 0x10;
            }
        }

        uint32_t idxBottom = FIELD(uint32_t, self, 0x204);
        block = self + (idxBottom << 4);
        endp = (uint8_t *)FIELD(uint32_t, block, 0x28);
    }

    if (secondCount != 0) {
        uint32_t oldArg1Val = *(uint32_t *)arg1;
        uint32_t savedIdx = FIELD(uint32_t, self, 0x204);
        uint32_t tmp[4] = {0, 0, 0, 0};

        CALL_THIS(0x462f00, tmp, vec);
        CALL_FAST(0x462ca0, self + 0x964, vec,
                  tmp[0], tmp[1], tmp[2], tmp[3],
                  savedIdx, oldArg1Val);

        CALL_THIS(0x4667c0, self, FIELD(uint32_t, self, 0x204));
        CALL_THIS(0x4667c0, self, *(uint32_t *)arg1);

        if ((uint8_t)arg4 == 0) {
            GAME_VAR(uint32_t, 0x5f33a0) = 0;
            FIELD(uint32_t, self, 0xbf4) = 0;
            FIELD(uint8_t, self, 0x208) = 0;
        }

        GAME_VAR(uint8_t, 0x5f33ac) = 1;
        CALL_CDECL(0x5c03d0, 0x1000000fu, 0);
    }

    {
        uint8_t *begin = (uint8_t *)FIELD(uint32_t, vec, 4);
        uint8_t *last = (uint8_t *)FIELD(uint32_t, vec, 8);
        uint8_t *p = begin;
        while (p != last) {
            if (*p != 0) {
                uint32_t q = FIELD(uint32_t, p, 4);
                CALL_CDECL(0x54a2d0, q);
            }
            p += 8;
        }
        CALL_CDECL(0x54a2d0, FIELD(uint32_t, vec, 4));
    }
}
