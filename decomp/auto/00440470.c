#include "../decomp.h"

/* Forwards a target to a handler chain, either via the 0x34 slot when [0x14] is set, or after a 0x30 setup call, per-item 0x14 calls and a final flush. */
GAME_FN(0x440470, THISCALL, uint32_t, ChoiceDialog_Draw, (void *self, uint32_t target)) {
    uint32_t *vtable = FIELD(uint32_t *, self, 0x00);

    if (FIELD(uint32_t, self, 0x14) != 0) {
        return CALL_THIS(vtable[0x34 / 4], self, target);
    }

    CALL_THIS(vtable[0x30 / 4], self, target,
              FIELD(uint32_t, self, 0x1c), FIELD(uint32_t, self, 0x20), 0);

    if (FIELD(int32_t, self, 0xe8) > 0) {
        uint8_t *array = FIELD(uint8_t *, self, 0xf8);
        int32_t i = 0;
        uint32_t offset = 0;
        do {
            uint32_t obj = *(uint32_t *)(array + offset + 4);
            uint32_t *obj_vtable = *(uint32_t **)obj;
            CALL_THIS(obj_vtable[0x14 / 4], (void *)obj, target);
            i++;
            offset += 0x10;
        } while (i < FIELD(int32_t, self, 0xe8));
    }

    return CALL(Dialog_DrawText, self, target);
}
