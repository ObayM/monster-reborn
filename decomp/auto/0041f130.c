#include "../decomp.h"

/* Lazily creates the 0x94-byte object for slot 0x3c (or 0x4c when id==0xb4), links its list head, then calls 41ed80 on it */
GAME_FN(0x41f130, THISCALL, uint32_t, CardArt_GetHandPicture, (uint8_t *self, int32_t id)) {
    uint8_t *obj;
    uint8_t *head;
    uint32_t vt;
    uint32_t cur;

    if (id == 0xb4) {
        cur = FIELD(uint32_t, self, 0x4c);
        if (cur == 0) {
            obj = (uint8_t *)CALL(Mem_Alloc, 0x94);
            if (obj != NULL) {
                uint32_t owner = FIELD(uint32_t, self, 0x4);
                uint32_t g = (uint32_t)CardArt_FullList;
                CALL(Surface_Construct, obj);
                FIELD(uint32_t, obj, 0x80) = 0xb4;
                FIELD(uint32_t, obj, 0x84) = 0x8000;
                FIELD(uint8_t, obj, 0x88) = 1;
                FIELD(uint32_t, obj, 0x8c) = g;
                FIELD(uint32_t, obj, 0x90) = owner;
                FIELD(uint32_t, obj, 0x0) = ADDR(CardPicture_Vtable);
            }
            vt = FIELD(uint32_t, self, 0x48);
            head = self + 0x48;
            CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 4), head);
            if (obj != NULL) {
                FIELD(uint32_t, head, 4) = (uint32_t)obj;
                FIELD(uint32_t, head, 0xc) = (uint32_t)head;
                FIELD(uint32_t, head, 8) = (uint32_t)head;
            }
        }
        return CALL(CardPicture_Prepare, (void *)FIELD(uint32_t, self, 0x4c));
    } else {
        cur = FIELD(uint32_t, self, 0x3c);
        if (cur == 0) {
            obj = (uint8_t *)CALL(Mem_Alloc, 0x94);
            if (obj != NULL) {
                uint32_t owner = FIELD(uint32_t, self, 0x4);
                uint32_t g = (uint32_t)CardArt_FullList;
                CALL(Surface_Construct, obj);
                FIELD(uint32_t, obj, 0x80) = 0;
                FIELD(uint32_t, obj, 0x84) = 0x8000;
                FIELD(uint8_t, obj, 0x88) = 1;
                FIELD(uint32_t, obj, 0x8c) = g;
                FIELD(uint32_t, obj, 0x90) = owner;
                FIELD(uint32_t, obj, 0x0) = ADDR(CardPicture_Vtable);
            }
            vt = FIELD(uint32_t, self, 0x38);
            head = self + 0x38;
            CALL_THIS(FIELD(uint32_t, (uint8_t *)vt, 4), head);
            if (obj != NULL) {
                FIELD(uint32_t, head, 4) = (uint32_t)obj;
                FIELD(uint32_t, head, 0xc) = (uint32_t)head;
                FIELD(uint32_t, head, 8) = (uint32_t)head;
            }
        }
        return CALL(CardPicture_Prepare, (void *)FIELD(uint32_t, self, 0x3c));
    }
}
