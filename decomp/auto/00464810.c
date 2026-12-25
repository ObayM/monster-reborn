#include "../decomp.h"

/* vector-of-16-byte-elements reserve: grows the buffer for the sub-vector at this+(idx+2)*16 */
GAME_FN(0x464810, THISCALL, void, DeckTable_ReserveRow, (uint32_t self, int32_t idx, uint32_t room)) {
    uint32_t vec = (uint32_t)(idx + 2) * 16 + self;
    uint32_t have;
    if (FIELD(uint32_t, vec, 4) == 0) {
        have = 0;
    } else {
        have = (uint32_t)(((int32_t)(FIELD(uint32_t, vec, 0xc) - FIELD(uint32_t, vec, 4))) >> 4);
    }
    if (have < room) {
        uint32_t count = room;
        if ((int32_t)count < 0) count = 0;
        uint32_t fresh = CALL(Mem_Alloc, count << 4);
        uint32_t end = FIELD(uint32_t, vec, 8);
        uint32_t src = FIELD(uint32_t, vec, 4);
        uint32_t dst = fresh;
        while (src != end) {
            CALL(SharedRef_CopyTile, dst, src);
            src += 0x10;
            dst += 0x10;
        }
        end = FIELD(uint32_t, vec, 8);
        src = FIELD(uint32_t, vec, 4);
        while (src != end) {
            CALL_THIS(FIELD(uint32_t, src, 0) ? *(uint32_t *)FIELD(uint32_t, src, 0) : 0, src, 0);
            src += 0x10;
        }
        CALL(Mem_Free, FIELD(uint32_t, vec, 4));
        uint32_t old = FIELD(uint32_t, vec, 4);
        FIELD(uint32_t, vec, 0xc) = (room << 4) + fresh;
        if (old == 0) {
            FIELD(uint32_t, vec, 4) = fresh;
            FIELD(uint32_t, vec, 8) = fresh;
            return;
        }
        uint32_t last = FIELD(uint32_t, vec, 8);
        FIELD(uint32_t, vec, 4) = fresh;
        FIELD(uint32_t, vec, 8) = ((uint32_t)(((int32_t)(last - old)) >> 4) << 4) + fresh;
    }
}
