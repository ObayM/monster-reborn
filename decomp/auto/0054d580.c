#include "../decomp.h"

/* takes a std::string by value (four 32-bit halves), builds a substring temp from it, passes that to
 * Mutex_Create, waits if that returns 1, then releases the argument's refcounted buffer */
GAME_FN(0x54d580, THISCALL, void, Mutex_CreateAndWait, (uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)) {
    uint32_t source[4];
    uint32_t temp[4];
    uint32_t result;
    uint32_t text;
    uint8_t users;

    source[0] = a0; source[1] = a1; source[2] = a2; source[3] = a3;
    temp[0] = (uint8_t)a0;
    temp[1] = 0; temp[2] = 0; temp[3] = 0;

    CALL(String_AssignSub, (uint32_t)temp, (uint32_t)source, 0, String_NoPosition);
    result = CALL(Mutex_Create, self, temp[0], temp[1], temp[2], temp[3]);
    if (result == 1) {
        CALL(Mutex_Wait, self);
    }

    text = source[1];
    if (text != 0) {
        users = FIELD(uint8_t, text, (uint32_t)-1);
        if (users != 0 && users != 0xff) {
            FIELD(uint8_t, text, (uint32_t)-1) = (uint8_t)(users - 1);
            return;
        }
        CALL(Mem_Free, text - 1);
    }
}
