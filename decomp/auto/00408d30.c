#include "../decomp.h"

/* advances a small state machine and initializes/updates a table entry from packed globals */
GAME_FN(0x408d30, CDECLCALL, void, sub_408d30, (void)) {
    uint16_t ax = GAME_VAR(uint16_t, 0x00a550a2);
    uint32_t d = GAME_VAR(uint32_t, 0x00a550a4);
    uint32_t A = (uint32_t)(ax & 0xff);
    uint32_t B = (uint32_t)((ax >> 8) & 0xff);
    uint32_t C = (uint32_t)((d >> 8) & 0xff);
    uint32_t b4 = (uint32_t)(d & 0xff);
    uint32_t state = GAME_VAR(uint32_t, Command_State);
    uint32_t low = state & 0x7f;

    if (low == 0) {
        uint32_t next = state ^ (((state + 1) ^ state) & 0x7f);
        GAME_VAR(uint32_t, Command_State) = next;
        return;
    }

    uint32_t t = A & 1;
    uint32_t offset = 144u * B + 3396u * t;

    if (low == 1) {
        uint32_t src = Place_Card + offset;
        CALL(CopyWord_5675c0, (uint32_t *)0x00a558b0, (uint32_t *)(uintptr_t)src);

        uint16_t raw = *(uint16_t *)(uintptr_t)(Place_Flags + offset);
        uint32_t edx = (uint32_t)(uint16_t)((uint32_t)raw << 13);
        edx |= (B & 0x1f);
        edx = (edx << 1) | (A & 1);
        uint16_t w8 = (uint16_t)edx;

        uint32_t u0 = ORIG_STACK(uint32_t, 0x4);
        uint8_t b0 = (uint8_t)u0;

        uint32_t ebx = b4;
        ebx ^= b0;
        ebx &= 1;
        ebx ^= u0;
        ebx &= 0xc001;
        ebx |= (C & 0x1f) << 1;
        uint16_t m0 = (uint16_t)ebx;

        uint32_t tmp = (((uint32_t)m0 ^ (uint32_t)w8) & 0x3fff) ^ (uint32_t)w8;
        uint16_t m1 = (uint16_t)tmp;
        if ((int32_t)C >= 5) {
            m1 = (uint16_t)(m1 & 0xbfff);
        }
        if (C == 0xe || C == 0xf) {
            m1 = (uint16_t)((m1 & 0xc07f) | 0x8040);
        }

        uint32_t a = GAME_VAR(uint32_t, 0x00a558b0) & 0xfff;
        CALL(Command_ShowCardMove, a, &w8, &m1);

        state = GAME_VAR(uint32_t, Command_State);
        state = state ^ (((state + 1) ^ state) & 0x7f);
        GAME_VAR(uint32_t, Command_State) = state;
        return;
    }

    CALL(MemZero, (void *)(uintptr_t)(Place_Card + offset), 0x90u);
    state = GAME_VAR(uint32_t, Command_State) & 0xffffbfff;
    GAME_VAR(uint32_t, Command_State) = state;
}
