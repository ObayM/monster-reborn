#include "../decomp.h"

/* append a value (fetched via 0x45c590) to the 8-byte-element vector for slot idx, growing it if full */
GAME_FN(0x45c640, CDECLCALL, void, Vec8_PushSlot_45c640, (uint32_t idx)) {
    uint32_t val[2];
    uint8_t *v = (uint8_t *)0x5f32a8 + (idx << 4);
    uint32_t cnt = *(uint32_t *)(0x5f32c8 + idx * 4);
    uint64_t r;
    uint32_t edi, endp, cap, begin, newcap, n, nw, ebx, ebp, oldbegin;

    cnt += 1;
    *(uint32_t *)(0x5f32c8 + idx * 4) = cnt;
    CALL_CDECL(0x45c600, idx, cnt);
    r = ((uint64_t (__attribute__((cdecl)) *)(uint32_t, uint32_t))0x45c590)(idx, *(uint32_t *)(0x5f32c8 + idx * 4) - 1);
    val[0] = (uint32_t)r;
    val[1] = (uint32_t)(r >> 32);

    endp = FIELD(uint32_t, v, 8);
    cap = FIELD(uint32_t, v, 0xc);
    edi = endp;
    if ((uint32_t)((int32_t)(cap - endp) >> 3) >= 1) {
        CALL_THIS(0x45c9e0, v, edi, endp, edi + 8);
        endp = FIELD(uint32_t, v, 8);
        CALL_THIS(0x45ca20, v, endp, 1 - ((int32_t)(endp - edi) >> 3), (uint32_t)val);
        endp = FIELD(uint32_t, v, 8);
        if (edi != endp) {
            do {
                FIELD(uint32_t, edi, 0) = val[0];
                FIELD(uint32_t, edi, 4) = val[1];
                edi += 8;
            } while (edi != endp);
            endp = FIELD(uint32_t, v, 8);
        }
        FIELD(uint32_t, v, 8) = endp + 8;
        return;
    }

    begin = FIELD(uint32_t, v, 4);
    if (begin == 0 || (uint32_t)((int32_t)(endp - begin) >> 3) <= 1)
        n = 1;
    else
        n = (uint32_t)((int32_t)(endp - begin) >> 3);
    if (begin == 0)
        newcap = 0;
    else
        newcap = (uint32_t)((int32_t)(endp - begin) >> 3);
    newcap += n;
    n = ((int32_t)newcap < 0) ? 0 : newcap;
    nw = CALL_CDECL(0x54a1d0, n * 8);
    ebx = nw;
    ebp = FIELD(uint32_t, v, 4);
    while (ebp != edi) {
        CALL_CDECL(0x496510, ebx, ebp);
        ebp += 8;
        ebx += 8;
    }
    CALL_THIS(0x45ca20, v, ebx, 1, (uint32_t)val);
    ebx += 8;
    CALL_THIS(0x45c9e0, v, edi, FIELD(uint32_t, v, 8), ebx);
    CALL_THIS(0x45c9d0, v, FIELD(uint32_t, v, 4), FIELD(uint32_t, v, 8));
    CALL_CDECL(0x54a2d0, FIELD(uint32_t, v, 4));
    FIELD(uint32_t, v, 0xc) = nw + newcap * 8;
    oldbegin = FIELD(uint32_t, v, 4);
    if (oldbegin == 0) {
        FIELD(uint32_t, v, 4) = nw;
        FIELD(uint32_t, v, 8) = nw + 8;
    } else {
        uint32_t c = (uint32_t)((int32_t)(FIELD(uint32_t, v, 8) - oldbegin) >> 3);
        FIELD(uint32_t, v, 4) = nw;
        FIELD(uint32_t, v, 8) = nw + c * 8 + 8;
    }
}
