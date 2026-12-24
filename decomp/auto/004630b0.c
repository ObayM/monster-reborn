#include "../decomp.h"

/* searches a vector of objects for one whose generated token matches self.str (case-insensitive), returning its index or -1 */
typedef struct StringObj StringObj;
struct StringObj {
    uint32_t tag;  /* 0x00 */
    uint32_t ptr;  /* 0x04 */
    uint32_t len;  /* 0x08 */
    uint32_t cap;  /* 0x0c */
};
_Static_assert(offsetof(StringObj, ptr) == 4 && offsetof(StringObj, len) == 8 && offsetof(StringObj, cap) == 0xc, "StringObj");

typedef struct MainObj MainObj;
struct MainObj {
    int32_t field0;      /* 0x00 */
    StringObj str;       /* 0x04 */
    uint32_t field14;    /* 0x14 */
    uint32_t field18;    /* 0x18 */
};
_Static_assert(offsetof(MainObj, str) == 4 && offsetof(MainObj, field14) == 0x14 && offsetof(MainObj, field18) == 0x18, "MainObj");

static void ReleaseRef32(uint32_t p) {
    if (p != 0) {
        uint8_t b = *(uint8_t *)(p - 1);
        if (b != 0 && b != 0xff) {
            *(uint8_t *)(p - 1) = (uint8_t)(b - 1);
        } else {
            CALL_CDECL(0x54a2d0, p - 1);
        }
    }
}

GAME_FN(0x4630b0, THISCALL, int32_t, FindMatchIndex_4630b0,
        (MainObj *self, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, int32_t startIndex))
{
    uint8_t *frame = (uint8_t *)guest_frame();
    StringObj *temp1 = (StringObj *)(frame + 0x1c);
    StringObj *temp2 = (StringObj *)(frame + 0x2c);
    StringObj *temp3 = (StringObj *)(frame + 0x3c);
    StringObj *argStr = (StringObj *)(frame + 0x5c);

    int32_t *pCount = (int32_t *)(frame + 0x10);
    uint32_t *pOffset = (uint32_t *)(frame + 0x14);
    int32_t *pCur = (int32_t *)(frame + 0x18);
    int32_t *pStart = (int32_t *)(frame + 0x6c);

    int32_t count;
    int32_t curIndex;
    uint32_t offset;

    if (self->str.len == 0) {
        CALL_THIS(0x403f40, (uint32_t)&self->str, (uint32_t)argStr, 0, GAME_VAR(uint32_t, 0x5da354));
    } else {
        uint32_t thisEnd;
        uint32_t argEnd;
        uint8_t c1;
        uint8_t c2;

        CALL_THIS(0x44ee30, (uint32_t)&self->str);
        thisEnd = self->str.ptr;
        if (thisEnd != 0) {
            thisEnd += self->str.len;
        }

        CALL_THIS(0x44ee30, (uint32_t)argStr);
        argEnd = argStr->ptr;
        if (argEnd != 0) {
            argEnd += argStr->len;
        }

        c1 = *(uint8_t *)(thisEnd - 1);
        c2 = *(uint8_t *)(argEnd - 1);

        if (c1 == c2 || self->field0 >= 15) {
            CALL_THIS(0x403f40, (uint32_t)&self->str, (uint32_t)argStr, 0, GAME_VAR(uint32_t, 0x5da354));
        } else {
            CALL_THIS(0x404140, (uint32_t)&self->str, (uint32_t)argStr, 0, GAME_VAR(uint32_t, 0x5da354));
        }
    }

    *(uint8_t *)temp1 = (uint8_t)(*pStart);
    self->field0 = 0;
    CALL_THIS(0x402850, (uint32_t)temp1, 0);

    {
        uint32_t begin = *(uint32_t *)(self->field18 + 4);
        if (begin == 0) {
            count = 0;
            *pCount = 0;
        } else {
            uint32_t end = *(uint32_t *)(self->field18 + 8);
            count = (int32_t)(end - begin) >> 4;
            *pCount = count;
        }
    }

scan_again:
    curIndex = *pStart;
    *pCur = curIndex;
    if (curIndex >= count) {
        goto exhausted;
    }

    offset = (uint32_t)curIndex << 4;
    *pOffset = offset;

    for (;;) {
        uint32_t id;
        uint32_t pStr;
        uint32_t n;
        uint32_t eaxLen;
        uint32_t i;
        uint32_t retPtr;
        uint32_t tlen;
        uint32_t tptr;
        uint32_t cmpResult;

        if (self->field14 != 0) {
            uint32_t begin = *(uint32_t *)(self->field18 + 4);
            uint32_t elem = *(uint32_t *)(begin + offset + 4);
            id = *(uint32_t *)elem;
        } else {
            uint32_t begin = *(uint32_t *)(self->field18 + 4);
            uint32_t elem = *(uint32_t *)(begin + offset + 4);
            id = *(uint32_t *)(elem + 0x50);
        }

        pStr = CALL_CDECL(0x402290, id);
        n = 0;
        while (*(uint8_t *)(pStr + n) != 0) {
            n++;
        }
        CALL_THIS(0x412b10, (uint32_t)temp1, pStr, n);

        CALL_CDECL(0x47a060, (uint32_t)temp1);

        eaxLen = temp1->len;
        if ((int32_t)eaxLen > 0) {
            i = 0;
            do {
                uint32_t ecx = temp1->ptr;
                uint8_t *src;
                uint8_t *dst;

                if (eaxLen < i || ecx == 0) {
                    src = (uint8_t *)0x5da40c;
                } else {
                    CALL_THIS(0x44ee30, (uint32_t)temp1);
                    ecx = temp1->ptr;
                    eaxLen = temp1->len;
                    src = (uint8_t *)(ecx + i);
                }

                if (eaxLen < i || ecx == 0) {
                    dst = (uint8_t *)0x5da40c;
                } else {
                    CALL_THIS(0x44ee30, (uint32_t)temp1);
                    dst = (uint8_t *)(temp1->ptr + i);
                }

                {
                    int8_t ch = (int8_t)*src;
                    uint32_t lc = CALL_CDECL(0x5c4193, (uint32_t)(int32_t)ch);
                    *dst = (uint8_t)lc;
                }

                eaxLen = temp1->len;
                i++;
            } while ((int32_t)eaxLen > (int32_t)i);
        }

        CALL_THIS(0x421d20, (uint32_t)temp1, (uint32_t)temp2, 0, self->str.len);
        retPtr = CALL_THIS(0x421d20, (uint32_t)temp1, (uint32_t)temp3, 0, self->str.len);

        tlen = *(uint32_t *)(retPtr + 8);
        tptr = *(uint32_t *)(retPtr + 4);
        if (tptr == 0) {
            tptr = 0x5da40c;
        }

        cmpResult = CALL_THIS(0x4796e0, (uint32_t)&self->str, 0, self->str.len, tptr, tlen);

        CALL_THIS(0x402850, (uint32_t)temp3, 1);

        if (cmpResult == 0) {
            CALL_THIS(0x402850, (uint32_t)temp2, 1);
            CALL_THIS(0x402850, (uint32_t)temp1, 1);
            ReleaseRef32(argStr->ptr);
            return (int32_t)*pCur;
        }

        CALL_THIS(0x402850, (uint32_t)temp2, 1);

        {
            int32_t newCur = (int32_t)((uint32_t)curIndex + 1);
            uint32_t newOff = offset + 0x10;
            int cond = (newCur < count);
            *pCur = newCur;
            *pOffset = newOff;
            curIndex = newCur;
            offset = newOff;
            if (!cond) {
                break;
            }
        }
    }

exhausted:
    {
        int32_t s = *pStart;
        if (s != 0) {
            int32_t newCount = (int32_t)((uint32_t)s - 1);
            *pStart = 0;
            *pCount = newCount;
            count = newCount;
            goto scan_again;
        }
    }

    ReleaseRef32(temp1->ptr);
    temp1->ptr = 0;
    temp1->len = 0;
    temp1->cap = 0;
    ReleaseRef32(argStr->ptr);
    return -1;
}
