#include "../decomp.h"

/* assigns a ref-counted string stored at this+0x28 from another string object */
typedef struct StrObj {
    uint32_t field0; /* 0x00 */
    uint8_t *data;   /* 0x04 */
    uint32_t len;    /* 0x08 */
    uint32_t cap;    /* 0x0c */
} StrObj;
_Static_assert(offsetof(StrObj, data) == 4 && offsetof(StrObj, len) == 8 && offsetof(StrObj, cap) == 0xc, "StrObj");

GAME_FN(0x544e00, THISCALL, void, Font_SetFace, (uint8_t *thisPtr, StrObj *arg)) {
    StrObj *self = (StrObj *)(thisPtr + 0x28);

    uint32_t argLen = arg->len;
    uint8_t *argRaw = arg->data;
    uint8_t *argEff = argRaw ? argRaw : (uint8_t *)ADDR(String_Empty);
    uint32_t selfLen = self->len;
    uint8_t *selfData = self->data;

    uint32_t cmpLen = selfLen < argLen ? selfLen : argLen;
    int cmpResult = 0;
    for (uint32_t i = 0; i < cmpLen; i++) {
        uint8_t a = selfData[i];
        uint8_t b = argEff[i];
        if (a != b) {
            cmpResult = (a < b) ? -1 : 1;
            break;
        }
    }

    if (cmpResult == 0 && selfLen == argLen) {
        return;
    }

    uint32_t maxN = String_NoPosition;
    uint32_t ebx = argLen;
    if (maxN < ebx) ebx = maxN;

    if (self == arg) {
        if (self->len < ebx) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, self);
        uint32_t rem = self->len - ebx;
        uint32_t chunk = maxN;
        if (rem < maxN) chunk = rem;
        if (chunk != 0) {
            uint8_t *data = self->data;
            uint32_t count = rem - chunk;
            CALL(Mem_MoveBytes, data + ebx, data + ebx + chunk, count);
            uint32_t newLen = self->len - chunk;
            if ((CALL(String_Reserve, self, newLen, 0) & 0xff) != 0) {
                CALL(String_SetLength, self, newLen);
            }
        }
        CALL(Str_Unshare, self);
        return;
    }

    if (ebx != 0 && ebx == argLen) {
        uint8_t *argTmp = argRaw ? argRaw : (uint8_t *)ADDR(String_Empty);
        if (argTmp[-1] < 0xfe) {
            uint8_t *selfData2 = self->data;
            if (selfData2 != 0) {
                uint8_t ref = selfData2[-1];
                if (ref == 0 || ref == 0xff) {
                    CALL(Mem_Free, selfData2 - 1);
                } else {
                    selfData2[-1] = (uint8_t)(ref - 1);
                }
            }
            self->data = 0;
            self->len = 0;
            self->cap = 0;
            uint8_t *newData = arg->data;
            if (newData == 0) newData = (uint8_t *)ADDR(String_Empty);
            self->data = newData;
            self->len = arg->len;
            self->cap = arg->cap;
            newData[-1] = (uint8_t)(newData[-1] + 1);
            return;
        }
    }

    if ((CALL(String_Reserve, self, ebx, 1) & 0xff) != 0) {
        uint8_t *src = arg->data;
        if (src == 0) src = (uint8_t *)ADDR(String_Empty);
        uint8_t *dst = self->data;
        uint32_t dw = ebx >> 2;
        for (uint32_t k = 0; k < dw; k++) {
            *(uint32_t *)(dst + k * 4) = *(uint32_t *)(src + k * 4);
        }
        uint32_t bi = dw * 4;
        uint32_t remb = ebx & 3;
        for (uint32_t k = 0; k < remb; k++) {
            dst[bi + k] = src[bi + k];
        }
        CALL(String_SetLength, self, ebx);
    }
}
