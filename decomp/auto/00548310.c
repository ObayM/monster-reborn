#include "../decomp.h"

/* resets the object's vtable and tears down a shared global object when its reference count reaches zero */
GAME_FN(0x548310, THISCALL, void, sub_548310, (void *self)) {
    uint32_t count;
    uint8_t flag;
    uint32_t obj;

    *(uint32_t *)self = 0x5dc960;

    count = GAME_VAR(uint32_t, 0x5f6d50) - 1;
    GAME_VAR(uint32_t, 0x5f6d50) = count;
    if (count != 0) {
        return;
    }

    flag = GAME_VAR(uint8_t, 0x5f6d48);
    GAME_VAR(uint8_t, 0x5f6d48) = 0;
    if (flag == 0) {
        GAME_VAR(uint32_t, 0x5f6d4c) = 0;
        return;
    }

    obj = GAME_VAR(uint32_t, 0x5f6d4c);
    GAME_VAR(uint32_t, 0x5f6d4c) = 0;
    if (obj == 0) {
        return;
    }

    CALL_THIS(*(uint32_t *)(*(uint32_t *)obj), (void *)obj, 1);
}
