/* Game mode, match results, setting up a duel */
#include "../types/deck_file.h"
#include "../types/duel.h"

/* True in the game modes 0, 1 and 3. */
GAME_FN(0x44b950, CDECLCALL, uint32_t, Duel_KeepsResult, (void)) {
    return Duel_Mode == MODE_DUEL || Duel_Mode == MODE_MATCH || Duel_Mode == MODE_NETWORK;
}

GAME_FN(0x44b970, CDECLCALL, int, Duel_IsMatch, (void)) {
    return Duel_Mode == MODE_MATCH;
}

GAME_FN(0x44b980, CDECLCALL, uint32_t, Duel_IsNetGame, (void)) {
    return Duel_Mode == MODE_NETWORK;
}

GAME_FN(0x44b990, CDECLCALL, uint32_t, Duel_IsMode5Or7, (void)) {
    return Duel_Mode == 5 || Duel_Mode == MODE_DEMO;
}

GAME_FN(0x44b9b0, CDECLCALL, int32_t, Duel_IsMode6, (void)) {
    return Duel_Mode == 6;
}

GAME_FN(0x44b9c0, CDECLCALL, uint32_t, Duel_GetSeed, (void)) {
    return Duel_Seed;
}

/* remembers the duel's random seed */
GAME_FN(0x44b9d0, CDECLCALL, uint32_t, Duel_SetSeed, (uint32_t seed)) {
    Duel_Seed = seed;
    return seed;
}

GAME_FN(0x44b9e0, CDECLCALL, uint32_t, Match_AddResult, (uint32_t result)) {
    return CALL(Match_RecordResult, result);
}

/* 0 while the match goes on, otherwise who won it */
GAME_FN(0x44b9f0, CDECLCALL, uint32_t, Match_GetResult, (void)) {
    return Match_Result;
}

/* from the replay, or this program's own */
GAME_FN(0x44baa0, CDECLCALL, uint32_t, Duel_GetVersion, (void)) {
    return Duel_Version;
}

/* the text of a LAN player's name by slot, or an empty one */
GAME_FN(0x44bab0, CDECLCALL, uint32_t, Lan_GetName, (int32_t index)) {
    String *entry = (String *)(ADDR(Lan_MyName) + index * 0x10);
    if (!entry->text) {
        return ADDR(String_Empty);
    }
    return (uint32_t)entry->text;
}

/* records a duel's outcome and settles the match once the duels are all in */
GAME_FN(0x44baf0, CDECLCALL, void, Match_RecordResult, (uint32_t result)) {
    int32_t tally[4];
    int32_t lead;
    uint8_t count;

    if (CALL(Duel_KeepsResult) == 0) {
        return;
    }
    FIELD(uint8_t, (uint8_t *)0x5f3257, Match_DuelCount) = (uint8_t)result;
    if ((int32_t)CALL(Duel_IsMatch) == 0) {
        Match_Result = result;
        return;
    }
    count = Match_DuelCount;
    tally[0] = 0;
    tally[1] = 0;
    tally[2] = 0;
    tally[3] = 0;
    lead = 0;
    if ((int32_t)count > 0) {
        int32_t i = 0;
        do {
            uint32_t entry = GAME_VAR(uint8_t, ADDR(Match_DuelResults) + i) & 3;
            tally[entry] = tally[entry] + 1;
            i++;
        } while (i < (int32_t)count);
        lead = tally[1];
    }
    lead -= tally[2];
    switch (lead) {
    case 0:
        if (count == 3) Match_Result = 3;
        break;
    case 1:
        if (count == 3) Match_Result = 1;
        break;
    case 2:
        Match_Result = 1;
        break;
    case -2:
        Match_Result = 2;
        break;
    case -1:
        if (count == 3) Match_Result = 2;
        break;
    }
}

/* builds a "Mege/y/file/..." filename string (CPU_ or FUL_ variant) into the output object */
GAME_FN(0x44bbe0, CDECLCALL, uint8_t *, Deck_GetCpuFileName, (uint8_t *out)) {
    if (Level_Stage != 0) {
        int32_t idx = (int32_t)Level_Current +
                      (int32_t)Level_Stage * 2;
        String *name = (String *)((uint8_t *)guest_frame() + 0x20);
        const char *prefix, *file, *ext;
        uint32_t count, pick, len;

        if (idx < 3) {
            idx = 3;
        } else if (idx > 9) {
            idx = 9;
        }

        name->alloc = (uint8_t)(uintptr_t)out;
        CALL(String_Tidy, name, 0);

        prefix = (const char *)STR(0x5ebc8c, "Mege/y/file/FUL_");
        for (len = 0; prefix[len] != 0; len++) {
        }
        CALL(String_AssignN, name, prefix, len);

        count = ((uint32_t *)STR(0x5db080, "YGR"))[idx];
        if (count == 0) {
            pick = 0;
        } else {
            pick = CALL(Random_Next, ADDR(Rand_Twister)) % count;
        }

        file = (const char *)Deck_CpuFileNameTable[(idx - 3) * 7 + (int32_t)pick];
        for (len = 0; file[len] != 0; len++) {
        }
        CALL(String_AppendN, name, file, len);

        ext = (const char *)STR(0x5ebc84, ".ydc");
        for (len = 0; ext[len] != 0; len++) {
        }
        CALL(String_AppendN, name, ext, len);

        String *result = (String *)out;
        result->alloc = name->alloc;
        CALL(String_Tidy, result, 0);
        CALL(String_AssignSub, result, name, 0, String_NoPosition);
        CALL(String_Tidy, name, 1);
        return out;
    } else {
        int32_t idx = (int32_t)Level_Current;
        String *name = (String *)((uint8_t *)guest_frame() + 0x10);
        String *number = (String *)((uint8_t *)guest_frame() + 0x30);
        const char *prefix, *ext;
        uint32_t len, pick, add, room, total, digits;
        int32_t value;

        if (idx < 1) {
            idx = 1;
        } else if (idx > 7) {
            idx = 7;
        }

        name->alloc = (uint8_t)(uintptr_t)out;
        CALL(String_Tidy, name, 0);

        prefix = (const char *)STR(0x5ebc70, "Mege/y/file/CPU_");
        for (len = 0; prefix[len] != 0; len++) {
        }
        if ((uint8_t)CALL(String_Reserve, name, len, 1)) {
            uint8_t *dest = (uint8_t *)name->text;
            uint32_t i;
            for (i = 0; i < len; i++) {
                dest[i] = (uint8_t)prefix[i];
            }
            CALL(String_SetLength, name, len);
        }

        pick = CALL(Random_Next, ADDR(Rand_Twister)) % 5u;
        value = Deck_CpuDeckNumberTable[idx * 5 + (int32_t)pick];
        digits = CALL(String_FromInt64, number, (uint32_t)value,
                      (value < 0) ? 0xffffffffu : 0u, 3);
        CALL(String_AppendSub, name, digits, 0, String_NoPosition);
        CALL(String_Tidy, number, 1);

        ext = (const char *)STR(0x5ebc84, ".ydc");
        for (add = 0; ext[add] != 0; add++) {
        }

        room = String_NoPosition - name->length;
        if (!(room > add)) {
            CALL(String_ThrowLengthError);
        }

        if (add > 0) {
            total = name->length + add;
            if ((uint8_t)CALL(String_Reserve, name, total, 0)) {
                uint32_t oldLen = name->length;
                uint8_t *base = (uint8_t *)name->text;
                uint32_t i;
                for (i = 0; i < add; i++) {
                    base[oldLen + i] = (uint8_t)ext[i];
                }
                name->length = total;
                base[total] = 0;
            }
        }

        String *result = (String *)out;
        result->alloc = name->alloc;
        String_Reset(result);
        CALL(String_AssignSub, result, name, 0, String_NoPosition);

        uint8_t *text = (uint8_t *)name->text;
        if (text != 0) {
            uint8_t users = text[-1];
            if (users != 0 && users != 0xff) {
                text[-1] = (uint8_t)(users - 1);
                return out;
            }
            CALL(Mem_Free, text - 1);
        }
        return out;
    }
}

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
    DeckStore *store = DeckStore_Instance;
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
        store = DeckStore_Instance;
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
