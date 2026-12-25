#include "../decomp.h"

/* takes a std::string by value, builds a substring temp from it, passes that to Mutex_Create, and runs Thread_Wait if that returns 0 or 1; then releases the argument's refcounted buffer */
GAME_FN(0x54d580, THISCALL, void, sub_54d580, (uint32_t self, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)) {
    uint32_t s[4];
    uint32_t t[4];
    uint32_t r;
    uint32_t p;
    uint8_t c;

    s[0] = a0; s[1] = a1; s[2] = a2; s[3] = a3;
    t[0] = (uint8_t)a0;
    t[1] = 0; t[2] = 0; t[3] = 0;

    CALL(String_AssignSub, (uint32_t)t, (uint32_t)s, 0, GAME_VAR(uint32_t, String_NoPosition));
    r = CALL(Mutex_Create, self, t[0], t[1], t[2], t[3]);
    if (r == 0 || r == 1) {
        if (r == 1) {
            CALL(Thread_Wait, self);
        }
    }
    p = s[1];
    if (p != 0) {
        c = FIELD(uint8_t, p, (uint32_t)-1);
        if (c != 0 && c != 0xff) {
            FIELD(uint8_t, p, (uint32_t)-1) = (uint8_t)(c - 1);
            return;
        }
        CALL(Mem_Free, p - 1);
    }
}
