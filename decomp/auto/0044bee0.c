#include "../decomp.h"

/* Sets the mode and loads the decks it needs. */
GAME_FN(0x44bee0, CDECLCALL, uint32_t, Duel_SetUp, (uint32_t mode, uint32_t arg)) {
    uint8_t *self = GAME_VAR(uint8_t *, ADDR(DeckStore_Instance));
    uint32_t result = 0;
    uint32_t s[4];
    uint32_t tmp[4];
    uint32_t dummy = 0;
    uint32_t r, len;
    const char *name = (const char *)STR(0x5eb6dc, "deck.ydc");

    Duel_Mode = mode;
    Duel_Version = CALL(Edition_GetIdBase);
    if (mode > 7) return result;

    switch (mode) {
    case 0:
    case 1: {
        uint32_t i;
        GAME_VAR(uint8_t, 0x5f325a) = 0;
        GAME_VAR(uint8_t, 0x5f3259) = 0;
        GAME_VAR(uint8_t, ADDR(Match_DuelResults)) = 0;
        Match_DuelCount = 1;
        *(uint8_t *)&s[0] = (uint8_t)arg;
        CALL(String_Tidy, s, 0);
        len = 0;
        while (name[len] != 0) len++;
        if ((uint8_t)CALL(String_Reserve, s, len, 1)) {
            uint8_t *dst = (uint8_t *)s[1];
            for (i = 0; i < len; i++) dst[i] = ((const uint8_t *)name)[i];
            CALL(String_SetLength, s, len);
        }
        r = CALL(DeckStore_LoadMyDeck, self, s[0], s[1], s[2], s[3]);
        if (r != 0) return r;
        CALL(String_Construct, s, arg, &dummy);
        result = CALL(DeckStore_LoadDeck, self, 1, s[0], s[1], s[2], s[3], 0);
        Duel_SetupSeat = 1;
        Duel_Seed = CALL(Time_GetLocal, 0);
        FIELD(uint32_t, self, 0x88) = 0;
        FIELD(uint8_t, self, 0x8c) = 0;
        CALL(ByteBuffer_BeginWrite, (uint32_t)(self + 0x14));
        CALL(Vector_EraseRefs, (uint32_t)(self + 4), FIELD(uint32_t, self, 8), FIELD(uint32_t, self, 0xc));
        return result;
    }
    case 2: {
        uint32_t v;
        Match_DuelCount = (uint8_t)(Match_DuelCount + 1);
        Duel_Mode = 1;
        Duel_SetupSeat = 1;
        Duel_Seed = CALL(Time_GetLocal, 0);
        FIELD(uint32_t, self, 0x88) = 0;
        FIELD(uint8_t, self, 0x8c) = 0;
        CALL(ByteBuffer_BeginWrite, (uint32_t)(self + 0x14));
        v = CALL(Vector_AssignRefs, FIELD(uint32_t, self, 0xc), FIELD(uint32_t, self, 0xc), FIELD(uint32_t, self, 8));
        CALL_THIS(AT_Vector_DestroyRefs, (uint32_t)(self + 4), v, FIELD(uint32_t, self, 0xc));
        FIELD(uint32_t, self, 0xc) = v;
        return result;
    }
    case 3: {
        uint32_t i;
        GAME_VAR(uint8_t, 0x5f325a) = 0;
        GAME_VAR(uint8_t, 0x5f3259) = 0;
        GAME_VAR(uint8_t, ADDR(Match_DuelResults)) = 0;
        Match_DuelCount = 1;
        if (CALL(Save_IsReadOnly) == 0) {
            *(uint8_t *)&s[0] = (uint8_t)(uint32_t)(uintptr_t)s;
            CALL(String_Tidy, s, 0);
            len = 0;
            while (name[len] != 0) len++;
            if ((uint8_t)CALL(String_Reserve, s, len, 1)) {
                uint8_t *dst = (uint8_t *)s[1];
                for (i = 0; i < len; i++) dst[i] = ((const uint8_t *)name)[i];
                s[2] = len;
                ((uint8_t *)s[1])[len] = 0;
            }
            r = CALL(DeckStore_LoadMyDeck, self, s[0], s[1], s[2], s[3]);
            result = r;
            if (r != 0) return r;
        }
        Duel_SetupSeat = CALL(NetPeer_AmHost);
        Duel_Seed = CALL(Time_GetLocal, 0);
        self = GAME_VAR(uint8_t *, ADDR(DeckStore_Instance));
        FIELD(uint32_t, self, 0x88) = 0;
        FIELD(uint8_t, self, 0x8c) = 0;
        CALL(ByteBuffer_BeginWrite, (uint32_t)(self + 0x14));
        {
            uint32_t first = FIELD(uint32_t, self, 8);
            uint32_t end = FIELD(uint32_t, self, 0xc);
            uint32_t p;
            if (first != end) {
                p = first;
                do {
                    uint32_t vt = *(uint32_t *)p;
                    CALL_THIS(*(uint32_t *)vt, p, 0);
                    p += 0x10;
                } while (p != end);
            }
            FIELD(uint32_t, self, 0xc) = first;
        }
        return result;
    }
    case 4:
    case 5:
    case 6:
        CALL(String_Construct, s, arg, &dummy);
        r = CALL(DeckStore_LoadReplay, self, s[0], s[1], s[2], s[3], 1);
        return r;
    case 7: {
        uint32_t obj, data, i;
        uint32_t *src, *dst;
        GAME_VAR(uint8_t, 0x5f325a) = 0;
        GAME_VAR(uint8_t, 0x5f3259) = 0;
        GAME_VAR(uint8_t, ADDR(Match_DuelResults)) = 0;
        Match_DuelCount = 1;
        obj = CALL(Deck_GetCpuFileName, tmp, 0);
        data = CALL(SharedRef_GetNameText, obj);
        CALL(String_Construct, s, data, &dummy);
        r = CALL(DeckStore_LoadDeck, self, 1, s[0], s[1], s[2], s[3], 0);
        CALL(String_Tidy, tmp, 1);
        if (r != 0) return r;
        src = (uint32_t *)ADDR(Deck_Opponent);
        dst = (uint32_t *)ADDR(Deck_Main);
        for (i = 0; i < 0x38; i++) dst[i] = src[i];
        *(uint16_t *)(ADDR(Deck_Main) + 0xe0) = *(uint16_t *)(ADDR(Deck_Opponent) + 0xe0);
        CALL(String_Construct, s, arg, &dummy);
        result = CALL(DeckStore_LoadDeck, self, 1, s[0], s[1], s[2], s[3], 0);
        if (result != 0) return result;
        Duel_SetupSeat = CALL(Rand_Range, 2);
        Duel_SetupOrder = CALL(Rand_Range, 2);
        Duel_Seed = CALL(Time_GetLocal, 0);
        FIELD(uint32_t, self, 0x88) = 0;
        FIELD(uint8_t, self, 0x8c) = 0;
        CALL(ByteBuffer_BeginWrite, (uint32_t)(self + 0x14));
        CALL(Vector_EraseRefs, (uint32_t)(self + 4), FIELD(uint32_t, self, 8), FIELD(uint32_t, self, 0xc));
        return result;
    }
    }
    return result;
}
