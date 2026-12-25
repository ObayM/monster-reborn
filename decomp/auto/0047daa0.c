#include "../decomp.h"

/* scene list screen init: reset list control, load list/list_scene.txt, clear state fields */
GAME_FN(0x47daa0, THISCALL, uint32_t, Scene_Init, (uint8_t *self)) {
    uint8_t *obj = FIELD(uint8_t *, self, 0xc);
    CALL(sub_5664f0, obj + 0x410);
    obj = FIELD(uint8_t *, self, 0xc);
    CALL_THIS(FIELD(uint32_t *, FIELD(uint8_t *, obj, 0x248), 0x18), obj + 0x248);

    uint8_t *list = self + 0x37c;
    CALL(sub_413db0, list, STR(0x5ec700, "list/list_scene.txt"));

    int32_t i = 0;
    int32_t n = (int32_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t *, list, 0), 0x24), list);
    if (n > 0) {
        do {
            CALL_THIS(FIELD(uint32_t, FIELD(uint32_t *, list, 0), 0x8), list, i, 0xffffffff);
            i++;
            n = (int32_t)CALL_THIS(FIELD(uint32_t, FIELD(uint32_t *, list, 0), 0x24), list);
        } while (i < n);
    }

    FIELD(uint32_t, self, 0x408) = 0;
    FIELD(uint32_t, self, 0x40c) = 0;
    FIELD(uint32_t, self, 0x42c) = 0xfffffff7;
    FIELD(uint32_t, self, 0x410) = 0;
    FIELD(uint32_t, self, 0x424) = 0xffffffff;
    CALL(sub_47f610, self, 0, 1);

    int32_t v = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), 0x4c);
    FIELD(int32_t, self, 0x41c) = v / 1000;
    v = FIELD(int32_t, FIELD(uint8_t *, self, 0x384), 0x4c);
    FIELD(int32_t, self, 0x420) = v % 1000;

    CALL(sub_4834a0);
    GAME_VAR(uint8_t, 0xa53ccd) |= 0x40;
    uint32_t r = CALL(Trunk_HasOlderCards);
    FIELD(uint8_t, self, 0x43d) = (r != 0);
    FIELD(uint8_t, self, 0x43c) = 0;
    CALL(sub_47dbb0, self);
    return CALL(Sound_Play, 0x20000003, 0xf);
}
