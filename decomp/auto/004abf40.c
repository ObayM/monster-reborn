#include "../decomp.h"

/* runs two virtual hooks, then forwards via an object service or falls back through a virtual method */
GAME_FN(0x4abf40, THISCALL, uint32_t, Surface_CreateBackBuffer, (uint32_t *self, uint32_t *p1, char *p2)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    uint32_t *slot1 = (uint32_t *)(frame + 0x10);
    uint32_t *slot2 = (uint32_t *)(frame + 0x14);
    uint32_t *voc;
    uint32_t *obj;
    uint32_t p1v;
    char *p2v;
    uint32_t r;

    (void)p1; (void)p2;
    CALL_THIS(((uint32_t *)self[0])[0x5c / 4], self);
    CALL_THIS(((uint32_t *)self[0])[0xd8 / 4], self);
    r = CALL(ThreadTable_GetDisplay);
    if (FIELD(uint32_t, r, 8) == 0) {
        return 1;
    }
    p1v = *slot1;
    p2v = (char *)*slot2;
    if (*p2v != '\0') {
        uint8_t flag = FIELD(uint8_t, self, 0x68);
        *slot2 = (flag != 0 ? 0x800u : 0u) + 4;
        obj = (uint32_t *)CALL(Surface_GetDirectDraw, (uint32_t *)p1v);
        r = CALL_STD(((uint32_t *)obj[0])[0x30 / 4], obj, slot2, (uint8_t *)self + 4);
        if (r == 0) {
            voc = (uint32_t *)((uint32_t *)p1v)[0];
            CALL_THIS(voc[0x38 / 4], (uint32_t *)p1v, (uint8_t *)self + 0x3c, (uint8_t *)self + 0x40);
            CALL(Surface_FillRect, self, 0);
            CALL(Surface_InitFromDirectDraw, self);
            return 0;
        }
        *p2v = '\0';
    }
    voc = (uint32_t *)((uint32_t *)p1v)[0];
    CALL_THIS(voc[0x38 / 4], (uint32_t *)p1v, slot1, slot2);
    CALL_THIS(((uint32_t *)self[0])[0xe0 / 4], self, *slot1, *slot2, 0, 0);
    return 0;
}
