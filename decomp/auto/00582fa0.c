#include "../decomp.h"

typedef struct FlagEntry FlagEntry;
struct FlagEntry {
    uint16_t value; /* 0x00 */
    uint16_t flags; /* 0x02 */
};
_Static_assert(offsetof(FlagEntry, value) == 0 && offsetof(FlagEntry, flags) == 2, "FlagEntry");

/* validates an entry's side/flags and checks a side-dependent condition */
GAME_FN(0x582fa0, CDECLCALL, uint32_t, sub_582fa0, (FlagEntry *entry, uint32_t unused, int32_t param3)) {
    uint32_t word;
    uint32_t side;
    uint32_t r;
    (void)unused;

    if (param3 != 0) {
        return 0;
    }

    side = entry->flags & 1u;
    if (CALL(Player_CanBanishGrave, side) == 0) {
        return 0;
    }

    word = entry->flags;
    side = word & 1u;
    if ((*(const uint8_t *)(Place_FlagsHigh + side * 0xd44u + ((word >> 1) & 0x1fu) * 0x90u) & 2u) == 0) {
        return 0;
    }

    if (CALL(Player_HasMark, side, 0x60fu) != 0) {
        r = CALL(Field_CountMonsters, side);
        return ((int32_t)r > 1) ? 1u : 0u;
    }

    r = CALL(Card_Kind, (uint32_t)entry->value, 0u);
    r = CALL(Selection_Build, side, r, 0u);
    return ((int32_t)r > 0) ? 1u : 0u;
}
