#include "../decomp.h"

/* checks two type/ID values against a game-data lookup and reports whether the pair is allowed */
GAME_FN(0x467920, THISCALL, uint32_t, DeckTable_CanMoveCard, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3)) {
    uint32_t eax;

    if (a2 == a3) {
        return a2 & 0xffffff00u;
    }

    if (a3 != 3) {
        if ((CALL_THIS(AT_DeckTable_IsDeckRow, self, a2) & 0xffu) == 0 ||
            (CALL_THIS(AT_DeckTable_IsDeckRow, self, a3) & 0xffu) == 0) {
            if (CALL(DeckTable_IsUnderCopyLimit, self, a1) == 0) {
                return 0;
            }
        }
    }

    eax = (CALL(Card_Frame, a1) & 0xffffu) - 2u;

    if (eax == 0) {
        if (a3 != 2 && a3 != 3) {
            return 0;
        }
    } else if (a3 == 2) {
        return eax & 0xffffff00u;
    }

    return (eax & 0xffffff00u) | 1u;
}
