#include "../decomp.h"

/* computes a set of flag bits for the card/slot entry at index idx */
GAME_FN(0x40cb50, CDECLCALL, uint32_t, Selection_BuildEntryFlags, (uint32_t idx)) {
    uint32_t *entry = (uint32_t *)(ADDR(Selection_Cards) + idx * 4);
    uint32_t type = *(uint8_t *)(ADDR(Selection_Marks) + idx * 2) & 0x1f;
    uint32_t flags = type;
    uint32_t r;

    r = CALL(Card_IsMonster, *entry & 0xfff);
    if (r != 0 && (type == 0x10 || type == 4)) {
        r = CALL(Card_CanBeRevived, entry);
        if (r == 0)
            flags |= 0x40;
        r = (*entry >> 0x13) & 3;
        if (r == 1)
            flags |= 0x100;
        else if (r == 2)
            flags |= 0x80;
    }
    if (type == 0x10) {
        uint32_t v = *entry;
        uint32_t key = ((v >> 0xc) & 1) + ((v >> 0x18) & 0x7f) * 2;
        uint32_t loc = CALL(Card_FindLocation, key);
        if (((loc >> 8) & 0xff) == 0xf) {
            uint32_t index = (loc >> 0x10) + 1698u * (loc & 1);
            uint8_t b = *(uint8_t *)(ADDR(Player_BanishedHow) + index * 2);
            if (b == 0x40) {
                flags |= 0x200;
            } else if (b == 0x80) {
                flags = (flags & 0x1f) | 0x400;
            }
        }
    }
    if (((~(uint32_t)Duel_Seats) & 1) == ((*entry >> 0xc) & 1))
        return flags | 0x800;
    return flags & ~0x800u;
}
