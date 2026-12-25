#include "../decomp.h"

/* Saves the duel result and updates the win streak and the two bytes that go with it. */
GAME_FN(0x446df0, CDECLCALL, void, ResultScreen_RecordDuel, (void)) {
    uint32_t mutex[2];
    uint8_t name_alloc = 0;
    uint32_t name_text = 0, name_length = 0, name_capacity = 0;
    uint32_t result, length, i;
    const char *name_source = (const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!");
    uint32_t level;
    int32_t win_limit;

    if (CALL(Duel_IsNetGame) != 0) return;
    CALL(Mutex_Construct, mutex);

    length = 0;
    while (name_source[length] != 0) length++;

    {
        uint32_t name[4];
        name[0] = name_alloc;
        name[1] = 0;
        name[2] = 0;
        name[3] = 0;
        if ((uint8_t)CALL(String_Reserve, name, length, 1) != 0) {
            char *destination = (char *)name[1];
            for (i = 0; i < length; i++) destination[i] = name_source[i];
            name[2] = length;
            destination[length] = 0;
        }
        name_alloc = (uint8_t)name[0];
        name_text = name[1];
        name_length = name[2];
        name_capacity = name[3];
        CALL(Mutex_CreateAndWait, mutex, (uint32_t)name_alloc, name_text, name_length, name_capacity);
    }
    CALL(Save_Reload);

    if (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 0x40) {
        if (Streak_LastResult != 1) goto done;
        Streak_Length = 0;
        goto done;
    }

    result = CALL(Duel_GetResult);
    if (result == 1) {
        CALL(Record_AddWin, CALL(Edition_Get));
    } else if (result == 2) {
        CALL(Record_AddLoss, CALL(Edition_Get));
    } else if (result == 3) {
        CALL(Record_AddDraw, CALL(Edition_Get));
    }

    result = CALL(Duel_GetResult);
    if ((Streak_LastResult == 1) == (result == 1)) {
        uint8_t streak = Streak_Length;
        Streak_Length = (uint8_t)(streak + (streak != 0xff));
    } else {
        Streak_Length = 1;
    }

    result = CALL(Duel_GetResult);
    Streak_LastResult = (uint8_t)((result != 1) + 1);
    if (Match_Result == 0) goto done;

    level = (uint32_t)GAME_VAR(uint8_t, 0xa54db3) + (GAME_VAR(uint32_t, 0xa54db4) & 0xff) * 2;
    if ((int32_t)level < 1) level = 1;

    if (Streak_LastResult == 1) {
        uint8_t stage = GAME_VAR(uint8_t, 0xa54db4);
        win_limit = 9 - (int32_t)((stage == 0) << 1);
        if ((int32_t)level >= win_limit) goto done;
        if ((int32_t)(GAME_VAR(uint32_t, ADDR(Streak_Length)) & 0xff) <
            GAME_VAR(int32_t, ADDR(Packet_Vtable) + level * 4)) goto done;
        GAME_VAR(uint8_t, 0xa54db3) = (uint8_t)((uint8_t)level - (uint8_t)(stage << 1) + 1);
    } else {
        int32_t lower_limit = (int32_t)(GAME_VAR(uint32_t, 0xa54db4) & 0xff) * 2 + 1;
        uint8_t stage;
        if ((int32_t)level <= lower_limit) goto done;
        if ((int32_t)(GAME_VAR(uint32_t, ADDR(Streak_Length)) & 0xff) <
            GAME_VAR(int32_t, 0x5daf64 + level * 4)) goto done;
        stage = GAME_VAR(uint8_t, 0xa54db4);
        GAME_VAR(uint8_t, 0xa54db3) = (uint8_t)((uint8_t)level - (uint8_t)(stage << 1) - 1);
    }
    Streak_Length = 0;

done:
    CALL_CDECL(0x5be090);
    CALL_THIS(0x54d660, mutex);
    CALL(Mutex_Destruct, mutex);
}
