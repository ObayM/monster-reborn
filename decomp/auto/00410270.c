#include "../decomp.h"

/* clears state, resets sub-object at +0x14, then destroys (non-deleting) every 16-byte element in the [begin,end) vector at +8/+0xc and sets end = begin */
GAME_FN(0x410270, THISCALL, void, DeckStore_Reset, (uint8_t *self)) {
    uint8_t *end;
    uint8_t *begin;
    uint8_t *p;

    FIELD(uint32_t, self, 0x88) = 0;
    FIELD(uint8_t, self, 0x8c) = 0;
    CALL(ByteBuffer_BeginWrite, self + 0x14);
    end = FIELD(uint8_t *, self, 0xc);
    begin = FIELD(uint8_t *, self, 0x8);
    end = FIELD(uint8_t *, self, 0xc);
    for (p = begin; p != end; p += 0x10) {
        CALL_THIS(FIELD(uint32_t, FIELD(uint8_t *, p, 0), 0), p, 0);
    }
    FIELD(uint8_t *, self, 0xc) = begin;
}
