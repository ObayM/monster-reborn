#include "../decomp.h"

typedef struct {
    char flag;
    uint32_t *obj;
} TmpHolder_40ed40;

/* resize the 8-byte-element vector at this+0x5c to this->size (field 0x4), growing or destroying trailing elements */
GAME_FN(0x40ed40, THISCALL, void, ImageList_Resize, (uint8_t *self)) {
    TmpHolder_40ed40 tmp;
    uint32_t n, size;
    uint8_t *vec = self + 0x5c;
    uint8_t *begin;

    tmp.flag = 0;
    tmp.obj = NULL;
    begin = FIELD(uint8_t *, self, 0x60);
    n = FIELD(uint32_t, self, 4);

    if (begin == NULL) {
        size = 0;
    } else {
        size = (uint32_t)((int32_t)(FIELD(uint32_t, vec, 8) - (uint32_t)begin) >> 3);
    }

    if (size < n) {
        uint32_t cur;
        if (begin == NULL) {
            cur = 0;
        } else {
            cur = (uint32_t)((int32_t)(FIELD(uint32_t, vec, 8) - (uint32_t)begin) >> 3);
        }
        CALL(Vector_InsertOwnedPtr, vec, FIELD(uint32_t, vec, 8), n - cur, &tmp);
    } else if (begin != NULL) {
        uint8_t *end = FIELD(uint8_t *, vec, 8);
        uint32_t cur = (uint32_t)((int32_t)((uint32_t)end - (uint32_t)begin) >> 3);
        if (n < cur) {
            uint8_t *newend = begin + n * 8;
            uint8_t *p;
            end = FIELD(uint8_t *, vec, 8);
            for (p = newend; p != end; p += 8) {
                if (*p != 0) {
                    uint32_t *o = FIELD(uint32_t *, p, 4);
                    if (o != NULL) {
                        CALL_THIS(((uint32_t *)*o)[0], o, 1);
                    }
                }
            }
            FIELD(uint8_t *, vec, 8) = newend;
        }
    }

    if (tmp.flag != 0 && tmp.obj != NULL) {
        CALL_THIS(((uint32_t *)*tmp.obj)[0], tmp.obj, 1);
    }
}
