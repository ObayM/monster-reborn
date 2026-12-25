#include "../types/duel.h"
#include "../types/std.h"

/* plays the "bust_up/reaction" voice/graphic reaction file for a life-point change, picking one of 6 levels */
GAME_FN(0x403900, CDECLCALL, void, BustUp_OnLifeLoss, (uint32_t player, uint32_t unused, int32_t delta)) {
    String name, number, file;
    uint16_t life;
    int32_t level;
    uint32_t len, i, result, value;
    uint32_t reaction;
    char *text;
    const char *prefix;

    if (player != (~Duel_Seats & 1u)) return;   /* only for the player not on this screen */
    if (delta >= 0) return;
    life = PLAYER_OF(player)->life;
    if (life == 0) return;

    if ((int32_t)((uint32_t)life + (uint32_t)delta) <= 0) {
        level = 5;
    } else if (life <= 4000) {
        int32_t loss = (int32_t)(0u - (uint32_t)delta);
        if (loss > 2000) level = 4;
        else level = (loss <= 1000) + 2;
    } else {
        level = (-1 - delta) / 500 - 1;
        if (level > 3) level = 3;
        else if (level < 0) level = 0;
    }

    name.alloc = (uint8_t)player;
    CALL(String_Tidy, &name, 0);
    prefix = (const char *)STR(0x5eb564, "bust_up/reaction");
    len = 0;
    while (prefix[len] != 0) len++;
    if ((uint8_t)CALL(String_Reserve, &name, len, 1) != 0) {
        for (i = 0; i < len; i++) name.text[i] = prefix[i];
        name.length = len;
        name.text[len] = 0;
    }

    value = (uint32_t)GAME_VAR(int32_t, ADDR(BustUp_LevelLines) + level * 4);
    result = CALL(String_FromInt64, &number, value, (uint32_t)((int32_t)value >> 31), 2);
    result = CALL(String_ConcatCStr, &file, result, ADDR(Text_TxtSuffix));
    CALL(String_AppendSub, &name, result, 0, String_NoPosition);

    text = file.text;
    if (text != 0) {
        uint8_t users = (uint8_t)text[-1];
        if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
        else text[-1] = (char)(users - 1);
    }
    text = number.text;
    file.text = 0;
    file.length = 0;
    file.room = 0;
    if (text != 0) {
        uint8_t users = (uint8_t)text[-1];
        if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
        else text[-1] = (char)(users - 1);
    }

    reaction = CALL(Mem_Alloc, 0xbc);
    if (reaction == 0) {
        result = 0;
    } else {
        const char *file_name = name.text;
        if (file_name == 0) file_name = (const char *)ADDR(String_Empty);
        result = CALL(BustUpReaction_Construct, reaction, file_name, (uint32_t)level + 0x10000045u, 1);
    }
    CALL(DuelField_AddOverlay, result);

    text = name.text;
    if (text != 0) {
        uint8_t users = (uint8_t)text[-1];
        if (users != 0 && users != 0xff) {
            text[-1] = (char)(users - 1);
            return;
        }
        CALL(Mem_Free, text - 1);
    }
}
