#include "../types/deck_file.h"

/* a String handed over by value, as its four words */
#define BY_VALUE(s) ((uint32_t *)&(s))[0], ((uint32_t *)&(s))[1], ((uint32_t *)&(s))[2], ((uint32_t *)&(s))[3]

static uint32_t length_of(const char *text) {
    uint32_t length = 0;
    while (text[length] != 0) length++;
    return length;
}

/* forgets the results of the last match */
static void start_match(void) {
    GAME_VAR(uint8_t, ADDR(Match_DuelResults) + 2) = 0;
    GAME_VAR(uint8_t, ADDR(Match_DuelResults) + 1) = 0;
    GAME_VAR(uint8_t, ADDR(Match_DuelResults)) = 0;
    Match_DuelCount = 1;
}

/* Sets the mode and loads the decks it needs. */
GAME_FN(0x44bee0, CDECLCALL, uint32_t, Duel_SetUp, (uint32_t mode, uint32_t name_arg)) {
    DeckStore *store = GAME_VAR(DeckStore *, ADDR(DeckStore_Instance));
    uint32_t result = 0;
    String deck_name;
    String cpu_name;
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
        start_match();
        deck_name.alloc = (uint8_t)name_arg;
        CALL(String_Tidy, &deck_name, 0);
        name_len = length_of(deck_file);
        if ((uint8_t)CALL(String_Reserve, &deck_name, name_len, 1)) {
            uint8_t *dst = (uint8_t *)deck_name.text;
            for (i = 0; i < name_len; i++) dst[i] = ((const uint8_t *)deck_file)[i];
            CALL(String_SetLength, &deck_name, name_len);
        }
        error = CALL(DeckStore_LoadMyDeck, store, BY_VALUE(deck_name));
        if (error != 0) return error;
        CALL(String_Construct, &deck_name, name_arg, &empty_alloc);
        result = CALL(DeckStore_LoadDeck, store, 1, BY_VALUE(deck_name), 0);
        Duel_SetupSeat = 1;
        Duel_Seed = CALL(Time_GetLocal, 0);
        store->unknown_88 = 0;
        store->unknown_8c = 0;
        CALL(ByteBuffer_BeginWrite, &store->buffer);
        CALL(Vector_EraseRefs, &store->entries, store->entries.first, store->entries.last);
        return result;
    }
    case 2: {
        uint8_t *new_last;
        Match_DuelCount = (uint8_t)(Match_DuelCount + 1);
        Duel_Mode = 1;
        Duel_SetupSeat = 1;
        Duel_Seed = CALL(Time_GetLocal, 0);
        store->unknown_88 = 0;
        store->unknown_8c = 0;
        CALL(ByteBuffer_BeginWrite, &store->buffer);
        new_last = (uint8_t *)CALL(Vector_AssignRefs, store->entries.last, store->entries.last,
                                   store->entries.first);
        CALL_THIS(AT_Vector_DestroyRefs, &store->entries, new_last, store->entries.last);
        store->entries.last = new_last;
        return result;
    }
    case 3: {
        uint32_t i;
        start_match();
        if (CALL(Save_IsReadOnly) == 0) {
            deck_name.alloc = (uint8_t)(uintptr_t)&deck_name;
            CALL(String_Tidy, &deck_name, 0);
            name_len = length_of(deck_file);
            if ((uint8_t)CALL(String_Reserve, &deck_name, name_len, 1)) {
                uint8_t *dst = (uint8_t *)deck_name.text;
                for (i = 0; i < name_len; i++) dst[i] = ((const uint8_t *)deck_file)[i];
                deck_name.length = name_len;
                deck_name.text[name_len] = 0;
            }
            error = CALL(DeckStore_LoadMyDeck, store, BY_VALUE(deck_name));
            result = error;
            if (error != 0) return error;
        }
        Duel_SetupSeat = CALL(NetPeer_AmHost);
        Duel_Seed = CALL(Time_GetLocal, 0);
        store = GAME_VAR(DeckStore *, ADDR(DeckStore_Instance));
        store->unknown_88 = 0;
        store->unknown_8c = 0;
        CALL(ByteBuffer_BeginWrite, &store->buffer);
        {
            uint8_t *first = store->entries.first;
            uint8_t *last = store->entries.last;
            uint8_t *entry;
            for (entry = first; entry != last; entry += sizeof(SharedRef))
                VCALL(entry, 0, 0);
            store->entries.last = first;
        }
        return result;
    }
    case 4:
    case 5:
    case 6:
        CALL(String_Construct, &deck_name, name_arg, &empty_alloc);
        error = CALL(DeckStore_LoadReplay, store, BY_VALUE(deck_name), 1);
        return error;
    case 7: {
        uint32_t cpu_file, cpu_file_text, i;
        uint32_t *source, *dest;
        start_match();
        cpu_file = CALL(Deck_GetCpuFileName, &cpu_name, 0);
        cpu_file_text = CALL(SharedRef_GetNameText, cpu_file);
        CALL(String_Construct, &deck_name, cpu_file_text, &empty_alloc);
        error = CALL(DeckStore_LoadDeck, store, 1, BY_VALUE(deck_name), 0);
        CALL(String_Tidy, &cpu_name, 1);
        if (error != 0) return error;
        source = (uint32_t *)ADDR(Deck_Opponent);
        dest = (uint32_t *)ADDR(Deck_Main);
        for (i = 0; i < 0x38; i++) dest[i] = source[i];
        ((DeckRecord *)ADDR(Deck_Main))->fusion_count = ((DeckRecord *)ADDR(Deck_Opponent))->fusion_count;
        CALL(String_Construct, &deck_name, name_arg, &empty_alloc);
        result = CALL(DeckStore_LoadDeck, store, 1, BY_VALUE(deck_name), 0);
        if (result != 0) return result;
        Duel_SetupSeat = CALL(Rand_Range, 2);
        Duel_SetupOrder = CALL(Rand_Range, 2);
        Duel_Seed = CALL(Time_GetLocal, 0);
        store->unknown_88 = 0;
        store->unknown_8c = 0;
        CALL(ByteBuffer_BeginWrite, &store->buffer);
        CALL(Vector_EraseRefs, &store->entries, store->entries.first, store->entries.last);
        return result;
    }
    }
    return result;
}
