#include "../decomp.h"

/* counts the card kinds the pack data marks, and how many of those have their flag byte set */
GAME_FN(0x47da30, CDECLCALL, uint32_t, CardAlbum_CountCards, (uint32_t *outFlagged, uint32_t *outMatched))
{
    uint32_t matched = 0;
    uint32_t flagged = 0;
    uint8_t *flag = (uint8_t *)ADDR(Trunk_CardFlags);

    for (int32_t kind = 1; flag < (uint8_t *)ADDR(Trunk_CardFlagsEnd); kind++, flag += 2) {
        uint32_t entry = CALL(CardPack_GetEntry, kind);
        uint32_t mask = CALL(CardPack_GetMask);

        if ((uint16_t)(entry & mask) != 0) {
            matched++;
            if (*flag != 0)
                flagged++;
        }
    }

    *outFlagged = flagged;
    *outMatched = matched;
    return (uint32_t)(uintptr_t)outMatched;
}
