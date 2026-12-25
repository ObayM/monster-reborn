#include "../decomp.h"

/* append a value (returned by 0x45c590) to the 8-byte-element vector for slot idx, growing if needed */
GAME_FN(0x45c640, CDECLCALL, void, Vec8_PushSlot, (uint32_t idx)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *v = (uint8_t *)(0x5f32a8 + (idx << 4));
    uint32_t cnt, begin, endp, cap, edi, n, unclamped, nw, ebx, ebp, oldbegin, count;
    uint64_t r;

    cnt = *(uint32_t *)(0x5f32c8 + idx * 4);
    cnt += 1;
    *(uint32_t *)(0x5f32c8 + idx * 4) = cnt;
    CALL(sub_45c600, idx, cnt);
    r = CALL64(sub_45c590, idx, *(uint32_t *)(0x5f32c8 + idx * 4) - 1);
    FIELD(uint32_t, frame, 0x10) = (uint32_t)r;
    FIELD(uint32_t, frame, 0x14) = (uint32_t)(r >> 32);

    endp = FIELD(uint32_t, v, 8);
    cap = FIELD(uint32_t, v, 0xc);
    edi = endp;

    if ((uint32_t)(((int32_t)(cap - endp)) >> 3) >= 1) {
        CALL_THIS(AT_CopyRange8_45c9e0, v, edi, endp, edi + 8);
        endp = FIELD(uint32_t, v, 8);
        count = (uint32_t)(1 - (((int32_t)(endp - edi)) >> 3));
        CALL_THIS(AT_Array8_FillCopy, v, endp, count, (uint32_t)(frame + 0x10));
        endp = FIELD(uint32_t, v, 8);
        if (edi != endp) {
            do {
                FIELD(uint32_t, edi, 0) = FIELD(uint32_t, frame, 0x10);
                FIELD(uint32_t, edi, 4) = FIELD(uint32_t, frame, 0x14);
                edi += 8;
            } while (edi != endp);
            endp = FIELD(uint32_t, v, 8);
        }
        FIELD(uint32_t, v, 8) = endp + 8;
        return;
    }

    begin = FIELD(uint32_t, v, 4);
    if (begin == 0 || (uint32_t)(((int32_t)(endp - begin)) >> 3) <= 1)
        n = 1;
    else
        n = (uint32_t)(((int32_t)(endp - begin)) >> 3);

    if (begin == 0)
        unclamped = 0;
    else
        unclamped = (uint32_t)(((int32_t)(endp - begin)) >> 3);

    unclamped += n;
    FIELD(uint32_t, frame, 0xc) = unclamped;
    n = ((int32_t)unclamped < 0) ? 0 : unclamped;
    nw = CALL(new_54a1d0, n * 8);
    ebx = nw;
    ebp = FIELD(uint32_t, v, 4);
    while (ebp != edi) {
        CALL(CopyTwoDwords_496510, ebx, ebp);
        ebp += 8;
        ebx += 8;
    }
    CALL_THIS(AT_Array8_FillCopy, v, ebx, 1, (uint32_t)(frame + 0x10));
    ebx += 8;
    CALL_THIS(AT_CopyRange8_45c9e0, v, edi, FIELD(uint32_t, v, 8), ebx);
    CALL_THIS(AT_sub_45c9d0, v, FIELD(uint32_t, v, 4), FIELD(uint32_t, v, 8));
    CALL(sub_54a2d0, FIELD(uint32_t, v, 4));
    oldbegin = FIELD(uint32_t, v, 4);
    FIELD(uint32_t, v, 0xc) = nw + FIELD(uint32_t, frame, 0xc) * 8;
    if (oldbegin == 0) {
        FIELD(uint32_t, v, 4) = nw;
        FIELD(uint32_t, v, 8) = nw + 8;
    } else {
        uint32_t c = (uint32_t)(((int32_t)(FIELD(uint32_t, v, 8) - oldbegin)) >> 3);
        FIELD(uint32_t, v, 4) = nw;
        FIELD(uint32_t, v, 8) = nw + c * 8 + 8;
    }
}
