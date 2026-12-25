#include "../decomp.h"

/* Confirms and destroys an active object when possible, otherwise ticks all entries and records the first with an active field. */
GAME_FN(0x4401c0, THISCALL, uint32_t, ChoiceDialog_HandleInput, (uint8_t *self, uint8_t *arg)) {
    if (FIELD(int32_t, self, 0xf0) >= 0) {
        uint32_t vt = FIELD(uint32_t, arg, 0);
        uint32_t r = CALL_THIS(*(uint32_t *)(vt + 0x34), arg);
        if ((r & 0xff) == 0) {
            r = CALL(Keys_IsPressed, (uint8_t *)(uint32_t)Keys_Object, 0x14);
        }
        if ((r & 0xff) != 0) {
            vt = FIELD(uint32_t, arg, 0);
            CALL_THIS(*(uint32_t *)(vt + 0x18), arg);
            uint32_t value = FIELD(uint32_t, self, 0xf0);
            CALL(Popup_Close, self, value);
            return CALL(Sound_PlayMenu, 2);
        }
    }

    int32_t count = FIELD(int32_t, self, 0xe8);
    int32_t i = 0;
    if (count > 0) {
        uint32_t off = 0;
        do {
            uint32_t container = FIELD(uint32_t, self, 0xf8);
            uint8_t *obj = (uint8_t *)FIELD(uint32_t, (uint8_t *)container, 4 + off);
            uint32_t vt = FIELD(uint32_t, obj, 0);
            CALL_THIS(*(uint32_t *)(vt + 0x30), obj);

            container = FIELD(uint32_t, self, 0xf8);
            obj = (uint8_t *)FIELD(uint32_t, (uint8_t *)container, 4 + off);
            if (FIELD(uint32_t, obj, 0x28) != 0) {
                FIELD(int32_t, self, 0xec) = i;
            }

            count = FIELD(int32_t, self, 0xe8);
            i++;
            off += 0x10;
        } while (i < count);
    }
    return (uint32_t)count;
}
