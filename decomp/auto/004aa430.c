#include "../decomp.h"

/* iterate the global list: call vfunc 0xd0 on flagged objects, then on all objects */
GAME_FN(0x4aa430, CDECLCALL, uint32_t, sub_4aa430, (void)) {
    uint32_t it;
    uint32_t head;

    head = GAME_VAR(uint32_t, 0x5f6d7c);
    it = FIELD(uint32_t, (void *)head, 0);
    while (it != GAME_VAR(uint32_t, 0x5f6d7c)) {
        uint32_t obj = FIELD(uint32_t, (void *)it, 0xc);
        if (FIELD(uint8_t, (void *)obj, 0x54) != 0) {
            CALL_THIS(FIELD(uint32_t, (void *)FIELD(uint32_t, (void *)obj, 0), 0xd0), obj);
        }
        CALL(TreeIter_Next_4ac600, &it);
    }
    head = GAME_VAR(uint32_t, 0x5f6d7c);
    it = FIELD(uint32_t, (void *)head, 0);
    while (it != GAME_VAR(uint32_t, 0x5f6d7c)) {
        uint32_t obj = FIELD(uint32_t, (void *)it, 0xc);
        CALL_THIS(FIELD(uint32_t, (void *)FIELD(uint32_t, (void *)obj, 0), 0xd0), obj);
        CALL(TreeIter_Next_4ac600, &it);
    }
    return 0;
}
