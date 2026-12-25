#include "../decomp.h"

/* Update some game state after a call to Duel_IsNetGame returns 0; builds a temporary string object and a small level/counter state machine. */
GAME_FN(0x446df0, CDECLCALL, void, ResultScreen_RecordDuel, (void)) {
    uint32_t obj[2];
    uint8_t sb = 0;
    uint32_t sptr = 0, slen = 0, scap = 0;
    uint32_t r, len, i;
    const char *src = (const char *)STR(0x5ebac4, "Yu-Gi-Oh! Power of Chaos!!");
    uint32_t eax;
    int32_t limit;

    if (CALL(Duel_IsNetGame) != 0) return;
    CALL(Mutex_Construct, obj);

    len = 0;
    while (src[len] != 0) len++;

    {
        uint32_t tmp[4];
        tmp[0] = sb; tmp[1] = 0; tmp[2] = 0; tmp[3] = 0;
        if ((uint8_t)CALL(String_Reserve, tmp, len, 1) != 0) {
            char *dst = (char *)tmp[1];
            for (i = 0; i < len; i++) dst[i] = src[i];
            tmp[2] = len;
            dst[len] = 0;
        }
        sb = (uint8_t)tmp[0]; sptr = tmp[1]; slen = tmp[2]; scap = tmp[3];
        CALL(Mutex_CreateAndWait, obj, (uint32_t)sb, sptr, slen, scap);
    }
    CALL(Save_Reload);

    if (GAME_VAR(uint32_t, ADDR(Duel_Seats)) & 0x40) {
        if (Streak_LastResult != 1) goto done;
        Streak_Length = 0;
        goto done;
    }

    r = CALL(Duel_GetResult);
    if (r == 1) {
        CALL(Record_AddWin, CALL(Edition_Get));
    } else if (r == 2) {
        CALL(Record_AddLoss, CALL(Edition_Get));
    } else if (r == 3) {
        CALL(Record_AddDraw, CALL(Edition_Get));
    }

    r = CALL(Duel_GetResult);
    if ((Streak_LastResult == 1) == (r == 1)) {
        uint8_t a = Streak_Length;
        Streak_Length = (uint8_t)(a + (a != 0xff));
    } else {
        Streak_Length = 1;
    }

    r = CALL(Duel_GetResult);
    Streak_LastResult = (uint8_t)((r != 1) + 1);
    if (Match_Result == 0) goto done;

    eax = (uint32_t)GAME_VAR(uint8_t, 0xa54db3) + (GAME_VAR(uint32_t, 0xa54db4) & 0xff) * 2;
    if ((int32_t)eax < 1) eax = 1;

    if (Streak_LastResult == 1) {
        uint8_t cl = GAME_VAR(uint8_t, 0xa54db4);
        limit = 9 - (int32_t)((cl == 0) << 1);
        if ((int32_t)eax >= limit) goto done;
        if ((int32_t)(GAME_VAR(uint32_t, ADDR(Streak_Length)) & 0xff) < GAME_VAR(int32_t, ADDR(Packet_Vtable) + eax * 4)) goto done;
        GAME_VAR(uint8_t, 0xa54db3) = (uint8_t)((uint8_t)eax - (uint8_t)(cl << 1) + 1);
    } else {
        int32_t lim2 = (int32_t)((GAME_VAR(uint32_t, 0xa54db4) & 0xff) * 2) + 1;
        uint8_t dl;
        if ((int32_t)eax <= lim2) goto done;
        if ((int32_t)(GAME_VAR(uint32_t, ADDR(Streak_Length)) & 0xff) < GAME_VAR(int32_t, 0x5daf64 + eax * 4)) goto done;
        dl = GAME_VAR(uint8_t, 0xa54db4);
        GAME_VAR(uint8_t, 0xa54db3) = (uint8_t)((uint8_t)eax - (uint8_t)(dl << 1) - 1);
    }
    Streak_Length = 0;

done:
    CALL_CDECL(0x5be090);
    CALL_THIS(0x54d660, obj);
    CALL(Mutex_Destruct, obj);
}
