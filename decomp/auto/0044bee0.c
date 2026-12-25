#include "../decomp.h"

/* Sets the mode and loads the decks it needs. */
GAME_FN(0x44bee0, CDECLCALL, uint32_t, Duel_SetUp, (uint32_t mode, uint32_t name_arg)) {
    uint8_t *store = GAME_VAR(uint8_t *, ADDR(DeckStore_Instance));
    uint32_t result = 0;
    uint32_t deck_name_words[4];
    uint32_t cpu_name_words[4];
    uint32_t empty_alloc = 0;
    uint32_t error, name_len;
    const char *deck_file = (const char *)STR(0x5eb6dc, "deck.ydc");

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
        *(uint8_t *)&deck_name_words[0] = (uint8_t)name_arg;
        CALL(String_Tidy, deck_name_words, 0);
        name_len = 0;
        while (deck_file[name_len] != 0) name_len++;
        if ((uint8_t)CALL(String_Reserve, deck_name_words, name_len, 1)) {
            uint8_t *dst = (uint8_t *)deck_name_words[1];
            for (i = 0; i < name_len; i++) dst[i] = ((const uint8_t *)deck_file)[i];
            CALL(String_SetLength, deck_name_words, name_len);
        }
        error = CALL(DeckStore_LoadMyDeck, store, deck_name_words[0], deck_name_words[1], deck_name_words[2],
                     deck_name_words[3]);
        if (error != 0) return error;
        CALL(String_Construct, deck_name_words, name_arg, &empty_alloc);
        result = CALL(DeckStore_LoadDeck, store, 1, deck_name_words[0], deck_name_words[1], deck_name_words[2],
                      deck_name_words[3], 0);
        Duel_SetupSeat = 1;
        Duel_Seed = CALL(Time_GetLocal, 0);
        FIELD(uint32_t, store, 0x88) = 0;
        FIELD(uint8_t, store, 0x8c) = 0;
        CALL(ByteBuffer_BeginWrite, (uint32_t)(store + 0x14));
        CALL(Vector_EraseRefs, (uint32_t)(store + 4), FIELD(uint32_t, store, 8), FIELD(uint32_t, store, 0xc));
        return result;
    }
    case 2: {
        uint32_t new_last;
        Match_DuelCount = (uint8_t)(Match_DuelCount + 1);
        Duel_Mode = 1;
        Duel_SetupSeat = 1;
        Duel_Seed = CALL(Time_GetLocal, 0);
        FIELD(uint32_t, store, 0x88) = 0;
        FIELD(uint8_t, store, 0x8c) = 0;
        CALL(ByteBuffer_BeginWrite, (uint32_t)(store + 0x14));
        new_last = CALL(Vector_AssignRefs, FIELD(uint32_t, store, 0xc), FIELD(uint32_t, store, 0xc),
                        FIELD(uint32_t, store, 8));
        CALL_THIS(AT_Vector_DestroyRefs, (uint32_t)(store + 4), new_last, FIELD(uint32_t, store, 0xc));
        FIELD(uint32_t, store, 0xc) = new_last;
        return result;
    }
    case 3: {
        uint32_t i;
        GAME_VAR(uint8_t, 0x5f325a) = 0;
        GAME_VAR(uint8_t, 0x5f3259) = 0;
        GAME_VAR(uint8_t, ADDR(Match_DuelResults)) = 0;
        Match_DuelCount = 1;
        if (CALL(Save_IsReadOnly) == 0) {
            *(uint8_t *)&deck_name_words[0] = (uint8_t)(uint32_t)(uintptr_t)deck_name_words;
            CALL(String_Tidy, deck_name_words, 0);
            name_len = 0;
            while (deck_file[name_len] != 0) name_len++;
            if ((uint8_t)CALL(String_Reserve, deck_name_words, name_len, 1)) {
                uint8_t *dst = (uint8_t *)deck_name_words[1];
                for (i = 0; i < name_len; i++) dst[i] = ((const uint8_t *)deck_file)[i];
                deck_name_words[2] = name_len;
                ((uint8_t *)deck_name_words[1])[name_len] = 0;
            }
            error = CALL(DeckStore_LoadMyDeck, store, deck_name_words[0], deck_name_words[1], deck_name_words[2],
                         deck_name_words[3]);
            result = error;
            if (error != 0) return error;
        }
        Duel_SetupSeat = CALL(NetPeer_AmHost);
        Duel_Seed = CALL(Time_GetLocal, 0);
        store = GAME_VAR(uint8_t *, ADDR(DeckStore_Instance));
        FIELD(uint32_t, store, 0x88) = 0;
        FIELD(uint8_t, store, 0x8c) = 0;
        CALL(ByteBuffer_BeginWrite, (uint32_t)(store + 0x14));
        {
            uint32_t first = FIELD(uint32_t, store, 8);
            uint32_t end = FIELD(uint32_t, store, 0xc);
            uint32_t p;
            if (first != end) {
                p = first;
                do {
                    uint32_t vtable = *(uint32_t *)p;
                    CALL_THIS(*(uint32_t *)vtable, p, 0);
                    p += 0x10;
                } while (p != end);
            }
            FIELD(uint32_t, store, 0xc) = first;
        }
        return result;
    }
    case 4:
    case 5:
    case 6:
        CALL(String_Construct, deck_name_words, name_arg, &empty_alloc);
        error = CALL(DeckStore_LoadReplay, store, deck_name_words[0], deck_name_words[1], deck_name_words[2],
                     deck_name_words[3], 1);
        return error;
    case 7: {
        uint32_t cpu_file, cpu_file_text, i;
        uint32_t *source, *dest;
        GAME_VAR(uint8_t, 0x5f325a) = 0;
        GAME_VAR(uint8_t, 0x5f3259) = 0;
        GAME_VAR(uint8_t, ADDR(Match_DuelResults)) = 0;
        Match_DuelCount = 1;
        cpu_file = CALL(Deck_GetCpuFileName, cpu_name_words, 0);
        cpu_file_text = CALL(SharedRef_GetNameText, cpu_file);
        CALL(String_Construct, deck_name_words, cpu_file_text, &empty_alloc);
        error = CALL(DeckStore_LoadDeck, store, 1, deck_name_words[0], deck_name_words[1], deck_name_words[2],
                     deck_name_words[3], 0);
        CALL(String_Tidy, cpu_name_words, 1);
        if (error != 0) return error;
        source = (uint32_t *)ADDR(Deck_Opponent);
        dest = (uint32_t *)ADDR(Deck_Main);
        for (i = 0; i < 0x38; i++) dest[i] = source[i];
        *(uint16_t *)(ADDR(Deck_Main) + 0xe0) = *(uint16_t *)(ADDR(Deck_Opponent) + 0xe0);
        CALL(String_Construct, deck_name_words, name_arg, &empty_alloc);
        result = CALL(DeckStore_LoadDeck, store, 1, deck_name_words[0], deck_name_words[1], deck_name_words[2],
                      deck_name_words[3], 0);
        if (result != 0) return result;
        Duel_SetupSeat = CALL(Rand_Range, 2);
        Duel_SetupOrder = CALL(Rand_Range, 2);
        Duel_Seed = CALL(Time_GetLocal, 0);
        FIELD(uint32_t, store, 0x88) = 0;
        FIELD(uint8_t, store, 0x8c) = 0;
        CALL(ByteBuffer_BeginWrite, (uint32_t)(store + 0x14));
        CALL(Vector_EraseRefs, (uint32_t)(store + 4), FIELD(uint32_t, store, 8), FIELD(uint32_t, store, 0xc));
        return result;
    }
    }
    return result;
}
