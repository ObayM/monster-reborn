#include "../types/std.h"

/* the text of a LAN player's name by slot, or an empty one */
GAME_FN(0x44bab0, CDECLCALL, uint32_t, Lan_GetName, (int32_t index)) {
    String *entry = (String *)(ADDR(Lan_MyName) + index * 0x10);
    if (!entry->text) {
        return ADDR(String_Empty);
    }
    return (uint32_t)entry->text;
}
