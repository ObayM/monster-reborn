#include "../decomp.h"

/* the address of the text belonging to the card with this number */
GAME_FN(0x4022b0, CDECLCALL, uint32_t, Card_Text, (uint32_t idx)) {
    uint32_t offset_table = CALL(GameFile_GetData, 0x5f2578);
    uint32_t text_data = CALL(GameFile_GetData, 0x5f2548);
    return text_data + FIELD(uint32_t, offset_table, (idx & 0xffff) * 4);
}
