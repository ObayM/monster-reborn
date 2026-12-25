#include "../decomp.h"

/* Scans five entries of a two-bank game table and reports whether two distinct low IDs (< 7) occur */
GAME_FN(0x5B1D60, CDECLCALL, uint32_t, sub_5b1d60, (uint8_t *param)) {
    uint32_t found = 0;
    uint32_t off = 0;
    uint8_t *base = (uint8_t *)&GAME_VAR(uint32_t, Place_Card);

    do {
        uint32_t bank = (param[2] & 1u) ? 0u : 0xd44u;
        uint32_t index = off + bank;
        uint32_t id = *(uint32_t *)(base + index) & 0xfffu;

        if (id != 0 && (*(uint8_t *)(base + index + 6) & 2u) != 0) {
            uint32_t first = CALL(Card_Attribute, id) & 0xffffu;
            if (first != found) {
                uint32_t second = CALL(Card_Attribute, id);
                if ((second & 0xffffu) < 7u) {
                    if (found != 0) {
                        return 1;
                    }
                    found = CALL(Card_Attribute, id) & 0xffffu;
                }
            }
        }

        off += 0x90;
    } while (off <= 0x240);

    return 0;
}
