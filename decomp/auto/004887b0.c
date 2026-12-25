#include "../decomp.h"

/* starts playback of the test AVI on the embedded video object */
GAME_FN(0x4887b0, THISCALL, uint32_t, MovieScreen_Init, (uint8_t *self)) {
    uint8_t *base = (uint8_t *)*(uint32_t *)(self + 0xc);
    CALL(KeyBindings_IgnoreUntilUpdate, (void *)(base + 0x410));

    base = (uint8_t *)*(uint32_t *)(self + 0xc);
    uint32_t vptr = *(uint32_t *)(base + 0x248);
    CALL_THIS(*(uint32_t *)(vptr + 0x18), (void *)(base + 0x248));

    CALL(Audio_FadeOutMusic, 0);

    uint8_t *obj = self + 0x10;

    vptr = *(uint32_t *)obj;
    CALL_THIS(*(uint32_t *)(vptr + 4), (void *)obj, (uint32_t)STR(0x5ec7e4, "test.avi"));

    vptr = *(uint32_t *)obj;
    CALL_THIS(*(uint32_t *)(vptr + 0x54), (void *)obj, 800, 600, 1);

    vptr = *(uint32_t *)obj;
    CALL_THIS(*(uint32_t *)(vptr + 0x44), (void *)obj, 0, 0);

    vptr = *(uint32_t *)obj;
    uint8_t *p = (uint8_t *)CALL_THIS(*(uint32_t *)(vptr + 0x58), (void *)obj);
    *p = 1;

    vptr = *(uint32_t *)obj;
    p = (uint8_t *)CALL_THIS(*(uint32_t *)(vptr + 0x5c), (void *)obj);
    *p = 1;

    vptr = *(uint32_t *)obj;
    return CALL_THIS(*(uint32_t *)(vptr + 0xc), (void *)obj);
}
