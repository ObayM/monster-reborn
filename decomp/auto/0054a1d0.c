#include "../decomp.h"

static inline uint32_t entry_reg_54a1d0(int off) {
    uint32_t v;
    __asm__ volatile("movl %%fs:0x1ff0,%0\n\tmovl (%0,%1),%0" : "=&r"(v) : "r"(off));
    return v;
}

/* small-block pool allocator: sizes <= 16 come from a free-list pool, otherwise falls back to malloc */
GAME_FN(0x54a1d0, CDECLCALL, void *, PoolAlloc_54a1d0, (uint32_t size)) {
    uint32_t cnt, idx;
    uint32_t esi_slot = entry_reg_54a1d0(-8);
    if ((GAME_VAR(uint8_t, 0xa4ee54) & 1) == 0) {
        GAME_VAR(uint8_t, 0xa4ee54) |= 1;
        CALL_THIS(0x496610, 0xa4ee38);
        ORIG_STACK(uint32_t, -4) = 0x54a1ee;
        CALL_CDECL(0x5c387c, 0x54a2c0);
        ORIG_STACK(uint32_t, -8) = 0x54a1f8;
    }
    if (GAME_VAR(uint8_t, 0xa52e60) == 0) {
        CALL_THIS(0x496670, 0xa4ee38);
        ORIG_STACK(uint32_t, -4) = 0x54a20e;
        if (GAME_VAR(uint8_t, 0xa52e60) == 0) {
            uint32_t p = 0xa4ee5c;
            uint32_t i = 0;
            GAME_VAR(uint32_t, 0xa4ee58) = 0x1000;
            do {
                GAME_VAR(uint32_t, p) = i;
                p += 4;
                i++;
            } while ((int32_t)p < (int32_t)0xa52e5c);
            GAME_VAR(uint32_t, 0xa52e5c) = 0xa3ee38;
            GAME_VAR(uint8_t, 0xa52e60) = 1;
            GAME_VAR(uint32_t, 0xa52e64) = 0xa4ee38;
            CALL_CDECL(0x5c387c, 0x54a1c0);
            ORIG_STACK(uint32_t, -8) = 0x54a25a;
        }
        CALL_THIS(0x496680, 0xa4ee38);
        ORIG_STACK(uint32_t, -4) = 0x54a267;
    }
    /* from here the original has pushed esi; the extra argument keeps the callees at its depth */
    ORIG_STACK(uint32_t, -4) = esi_slot;
    CALL_THIS(0x496670, 0xa4ee38, esi_slot);
    ORIG_STACK(uint32_t, -8) = 0x54a272;
    cnt = GAME_VAR(uint32_t, 0xa4ee58);
    if (cnt != 0 && size <= 0x10) {
        idx = GAME_VAR(uint32_t, 0xa4ee58 + cnt * 4);
        cnt--;
        GAME_VAR(uint32_t, 0xa4ee58) = cnt;
        CALL_THIS(0x496680, 0xa4ee38, esi_slot);
        ORIG_STACK(uint32_t, -8) = 0x54a2a4;
        return (void *)((idx << 4) + 0xa3ee38);
    }
    CALL_THIS(0x496680, 0xa4ee38, esi_slot);
    ORIG_STACK(uint32_t, -8) = 0x54a2b2;
    {
        uint32_t r = CALL_CDECL(0x5c5b32, size, esi_slot);
        ORIG_STACK(uint32_t, -12) = 0x54a2b8;
        return (void *)r;
    }
}
