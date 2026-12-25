#include "../decomp.h"

/* append a value (returned by Hand_GetCardPos) to the 8-byte-element vector for slot idx, growing if needed */
GAME_FN(0x45c640, CDECLCALL, void, Hand_AddCardPos, (uint32_t idx)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint8_t *v = (uint8_t *)(ADDR(Hand_Positions) + (idx << 4));
    uint32_t cnt, begin, endp, cap, edi, n, unclamped, nw, ebx, ebp, oldbegin, count;
    uint64_t r;

    cnt = *(uint32_t *)(ADDR(Hand_CardCount) + idx * 4);
    cnt += 1;
    *(uint32_t *)(ADDR(Hand_CardCount) + idx * 4) = cnt;
    CALL(Hand_SetCardCount, idx, cnt);
    r = CALL64(Hand_GetCardPos, idx, *(uint32_t *)(ADDR(Hand_CardCount) + idx * 4) - 1);
    FIELD(uint32_t, frame, 0x10) = (uint32_t)r;
    FIELD(uint32_t, frame, 0x14) = (uint32_t)(r >> 32);

    endp = FIELD(uint32_t, v, 8);
    cap = FIELD(uint32_t, v, 0xc);
    edi = endp;

    if ((uint32_t)(((int32_t)(cap - endp)) >> 3) >= 1) {
        CALL_THIS(AT_Vector8_CopyRange, v, edi, endp, edi + 8);
        endp = FIELD(uint32_t, v, 8);
        count = (uint32_t)(1 - (((int32_t)(endp - edi)) >> 3));
        CALL_THIS(AT_Vector8_FillCopy, v, endp, count, (uint32_t)(frame + 0x10));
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
    nw = CALL(Mem_Alloc, n * 8);
    ebx = nw;
    ebp = FIELD(uint32_t, v, 4);
    while (ebp != edi) {
        CALL(ComMap_CopyPair, ebx, ebp);
        ebp += 8;
        ebx += 8;
    }
    CALL_THIS(AT_Vector8_FillCopy, v, ebx, 1, (uint32_t)(frame + 0x10));
    ebx += 8;
    CALL_THIS(AT_Vector8_CopyRange, v, edi, FIELD(uint32_t, v, 8), ebx);
    CALL_THIS(AT_Vector8_DestroyNothing, v, FIELD(uint32_t, v, 4), FIELD(uint32_t, v, 8));
    CALL(Mem_Free, FIELD(uint32_t, v, 4));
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
