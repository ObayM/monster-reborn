#include "../decomp.h"

/* picks an item index via this+0x60, then sets this+0xbc to 1 if (x,y) lies inside the item's rect */
GAME_FN(0x447d80, THISCALL, uint32_t, HitTest_447d80, (uint32_t self, int32_t x, int32_t y)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *slotA = (uint32_t *)(frame + 0x8);
    uint32_t *slotB = (uint32_t *)(frame + 0xc);
    uint32_t *slotC = (uint32_t *)(frame + 0x10);
    uint32_t sub = self + 0x10;
    uint32_t obj60;
    uint32_t obj;
    uint32_t eax;

    *slotA = 0;
    obj60 = FIELD(uint32_t, self, 0x60);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj60, 0), 0), obj60, slotA);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, sub, 0), 8), sub, *slotA, 0xffffffffu);
    FIELD(uint32_t, FIELD(uint32_t, sub, 0x28), *slotA * 4) = 0;
    obj = FIELD(uint32_t, FIELD(uint32_t, sub, 0x60), *slotA * 8 + 4);
    CALL_THIS(FIELD(uint32_t, FIELD(uint32_t, obj, 0), 0x38), obj, slotB, slotC);

    eax = FIELD(uint32_t, self, 0xac);
    if (x > (int32_t)eax) {
        eax += *slotB;
        if (x < (int32_t)eax) {
            eax = FIELD(uint32_t, self, 0xb4);
            if (y > (int32_t)eax) {
                eax += *slotC;
                if (y < (int32_t)eax) {
                    FIELD(uint8_t, self, 0xbc) = 1;
                    return (eax & 0xffffff00u) | 1u;
                }
            }
        }
    }
    FIELD(uint8_t, self, 0xbc) = 0;
    return eax & 0xffffff00u;
}
