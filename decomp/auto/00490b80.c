#include "../decomp.h"

/* Stops an opened music player through its control interface and waits until the player thread is done. */
GAME_FN(0x490b80, THISCALL, uint8_t, Music_Stop, (void *thisPtr, uint32_t unusedArg)) {
    /* the dword in front of the interface at Music + 0x6c steps back to the object's base */
    uint32_t base = (uint32_t)thisPtr - *(uint32_t *)((uint8_t *)thisPtr - 4);

    if (*(uint8_t *)(base - 0x56) == 0) {
        return 0;
    }

    uint32_t music = base - 0x6c;
    uint32_t vtable = *(uint32_t *)music;

    if ((uint8_t)CALL_THIS(*(uint32_t *)(vtable + 0x14), music) != 0) {
        vtable = *(uint32_t *)music;
        CALL_THIS(*(uint32_t *)(vtable + 8), music);

        vtable = *(uint32_t *)music;
        uint32_t finished = CALL_THIS(*(uint32_t *)(vtable + 0x1c), music, 100);

        while (finished == 0) {
            vtable = *(uint32_t *)music;
            finished = CALL_THIS(*(uint32_t *)(vtable + 0x1c), music, 100);
        }
    }

    return 1;
}
