#include "../decomp.h"

/* operator new: small things come from a pool of 4096 16-byte blocks, the rest from malloc.
 * The pool's list of free blocks is set up on first use */
GAME_FN(0x54a1d0, CDECLCALL, uint32_t, new_54a1d0, (uint32_t size)) {
    uint32_t lock = 0xa4ee38, blocks = 0xa3ee38, *count = &GAME_VAR(uint32_t, 0xa4ee58), *free_blocks = count + 1;
    if (!(GAME_VAR(uint8_t, 0xa4ee54) & 1)) {
        GAME_VAR(uint8_t, 0xa4ee54) |= 1;
        CALL_THIS(0x496610, lock);
        CALL_CDECL(0x5c387c, 0x54a2c0);
    }
    if (!GAME_VAR(uint8_t, 0xa52e60)) {
        CALL_THIS(0x496670, lock);
        if (!GAME_VAR(uint8_t, 0xa52e60)) {
            *count = 4096;
            for (int i = 0; i < 4096; i++) free_blocks[i] = i;
            GAME_VAR(uint32_t, 0xa52e5c) = blocks;
            GAME_VAR(uint8_t, 0xa52e60) = 1;
            GAME_VAR(uint32_t, 0xa52e64) = lock;
            CALL_CDECL(0x5c387c, 0x54a1c0);
        }
        CALL_THIS(0x496680, lock);
    }

    CALL_THIS(0x496670, lock);
    if (*count && size <= 16) {
        uint32_t block = free_blocks[*count - 1];
        --*count;
        CALL_THIS(0x496680, lock);
        return blocks + block * 16;
    }
    CALL_THIS(0x496680, lock);
    return CALL_CDECL(0x5c5b32, size);
}
