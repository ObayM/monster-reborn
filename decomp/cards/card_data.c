/* Card and dialog data files, card properties */
#include "../types/duel.h"
#include "../types/std.h"

GAME_EMPTY_INIT(0x401d70, CardData_StaticInit)

/* runs the card name file's initialization, tail-calling its exit registration */
GAME_FN(0x401da0, CDECLCALL, uint32_t, CardNameFile_StaticInit, (void)) {
    CALL(CardNameFile_Construct);
    return CALL(CardNameFile_RegisterExit);
}

/* constructs the global card name file object */
GAME_FN(0x401db0, CDECLCALL, uint32_t, CardNameFile_Construct, (void)) {
    return CALL(GameFile_Construct, &CardName_File);
}

/* static initializer: registers CardNameFile_Destroy as an atexit callback */
GAME_FN(0x401dc0, CDECLCALL, uint32_t, CardNameFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_CardNameFile_Destroy);
}

/* tail-calls GameFile_Destruct on the global card name file */
GAME_FN(0x401dd0, CDECLCALL, uint32_t, CardNameFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, &CardName_File);
}

GAME_FN(0x401de0, CDECLCALL, uint32_t, CardIndexFile_StaticInit, (void)) {
    CALL(CardIndexFile_Construct);
    return CALL(CardIndexFile_RegisterExit);
}

/* tail-calls GameFile_Construct on the global card index file */
GAME_FN(0x401df0, CDECLCALL, uint32_t, CardIndexFile_Construct, (void)) {
    return CALL(GameFile_Construct, ADDR(CardIndex_File));
}

/* static initializer: registers CardIndexFile_Destroy as an atexit callback */
GAME_FN(0x401e00, CDECLCALL, uint32_t, CardIndexFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_CardIndexFile_Destroy);
}

/* tail-calls GameFile_Destruct on the global card index file */
GAME_FN(0x401e10, CDECLCALL, uint32_t, CardIndexFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, &CardIndex_File);
}

GAME_FN(0x401e20, CDECLCALL, uint32_t, CardDescFile_StaticInit, (void)) {
    CALL(CardDescFile_Construct);
    return CALL(CardDescFile_RegisterExit);
}

/* tail-calls GameFile_Construct on the global card description file */
GAME_FN(0x401e30, CDECLCALL, uint32_t, CardDescFile_Construct, (void)) {
    return CALL(GameFile_Construct, ADDR(CardDesc_File));
}

/* static initializer: registers CardDescFile_Destroy as an atexit callback */
GAME_FN(0x401e40, CDECLCALL, uint32_t, CardDescFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_CardDescFile_Destroy);
}

/* tail-calls GameFile_Destruct on the global card description file */
GAME_FN(0x401e50, CDECLCALL, uint32_t, CardDescFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, &CardDesc_File);
}

GAME_FN(0x401e60, CDECLCALL, uint32_t, CardSortFile_StaticInit, (void)) {
    CALL(CardSortFile_Construct);
    return CALL(CardSortFile_RegisterExit);
}

/* tail-calls GameFile_Construct on the global card sort file */
GAME_FN(0x401e70, CDECLCALL, uint32_t, CardSortFile_Construct, (void)) {
    return CALL(GameFile_Construct, ADDR(CardSort_File));
}

/* registers CardSortFile_Destroy with the C library's atexit */
GAME_FN(0x401e80, CDECLCALL, uint32_t, CardSortFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_CardSortFile_Destroy);
}

/* tail-calls GameFile_Destruct with this = CardSort_File */
GAME_FN(0x401e90, CDECLCALL, uint32_t, CardSortFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, &CardSort_File);
}

/* runs two initialization routines in sequence and returns the second one's result */
GAME_FN(0x401ea0, CDECLCALL, uint32_t, DialogIndexFile_StaticInit, (void)) {
    CALL(DialogIndexFile_Construct);
    return CALL(DialogIndexFile_RegisterExit);
}

/* thunk: tail-calls GameFile_Construct with this = DialogIndex_File */
GAME_FN(0x401eb0, CDECLCALL, uint32_t, DialogIndexFile_Construct, (void)) {
    return CALL(GameFile_Construct, &DialogIndex_File);
}

/* registers DialogIndexFile_Destroy to run at process exit */
GAME_FN(0x401ec0, CDECLCALL, uint32_t, DialogIndexFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_DialogIndexFile_Destroy);
}

/* tail-calls GameFile_Destruct with this = DialogIndex_File */
GAME_FN(0x401ed0, CDECLCALL, uint32_t, DialogIndexFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, &DialogIndex_File);
}

/* runs two initialization routines in sequence and returns the second one's result */
GAME_FN(0x401ee0, CDECLCALL, uint32_t, DialogTextFile_StaticInit, (void)) {
    CALL(DialogTextFile_Construct);
    return CALL(DialogTextFile_RegisterExit);
}

/* thunk: tail-calls GameFile_Construct with this = DialogText_File */
GAME_FN(0x401ef0, CDECLCALL, uint32_t, DialogTextFile_Construct, (void)) {
    return CALL(GameFile_Construct, &DialogText_File);
}

/* registers DialogTextFile_Destroy to run at process exit */
GAME_FN(0x401f00, CDECLCALL, uint32_t, DialogTextFile_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_DialogTextFile_Destroy);
}

/* tail-calls GameFile_Destruct with this = DialogText_File */
GAME_FN(0x401f10, CDECLCALL, uint32_t, DialogTextFile_Destroy, (void)) {
    return CALL(GameFile_Destruct, &DialogText_File);
}

static int len(const char *s) { int n = 0; while (s[n]) n++; return n; }

/* std::string::append, the last one sets the length and the ending zero itself */
static void append(String *s, const char *more, int last)
{
    int n = len(more);
    int all = s->length + n;
    if ((uint32_t)(String_NoPosition - s->length) <= (uint32_t)n) CALL(String_ThrowLengthError);
    if (!n || !(uint8_t)CALL(String_Reserve, s, all, 0)) return;
    __builtin_memcpy(s->text + s->length, more, n);
    if (last) {
        s->length = all;
        s->text[all] = 0;
    } else {
        CALL(String_SetLength, s, all);
    }
}

/* Names the six card and dialog files for a language. */
GAME_FN(0x401f20, CDECLCALL, void, DataFile_SetLanguageNames, (uint32_t language))
{
    static const uint32_t files[6] = {
        ADDR(CardName_File), ADDR(CardIndex_File), ADDR(CardDesc_File),
        ADDR(CardSort_File), ADDR(DialogIndex_File), ADDR(DialogText_File)
    };
    language &= 0xffff;
    for (uint32_t i = 0; i < 6; i++) {
        String s;
        const char *name = (const char *)DataFile_BaseNames[i];
        FIELD(uint32_t, &s, 0) = i * 4;
        CALL(String_Tidy, &s, 0);
        int n = len(name);
        if ((uint8_t)CALL(String_Reserve, &s, n, 1)) {
            __builtin_memcpy(s.text, name, n);
            CALL(String_SetLength, &s, n);
        }

        if (language == 0) CALL(String_AppendN, &s, STR(0x5eb4f0, "JPN"), len((char *)STR(0x5eb4f0, "JPN")));
        else if (language <= 5) append(&s, (char *)(STR(0x5eb4f0, "JPN") - language * 4), 0);
        append(&s, (char *)STR(0x5eb4d4, ".bin"), 1);

        CALL_THIS(FIELD(uint32_t, GAME_VAR(uint32_t, files[i]), 0x1c), files[i], &s);
        Text_Release(s.text);
    }
}

/* one 0x40-byte name per card id in the card data file */
GAME_FN(0x402290, CDECLCALL, uint32_t, Card_Name, (uint32_t id)) {
    uint32_t names = CALL(GameFile_GetData, (uint32_t *)ADDR(CardName_File));
    return names + (id & 0xffff) * 0x40;
}

/* the address of the text belonging to the card with this number */
GAME_FN(0x4022b0, CDECLCALL, uint32_t, Card_Text, (uint32_t idx)) {
    uint32_t offset_table = CALL(GameFile_GetData, ADDR(CardIndex_File));
    uint32_t text_data = CALL(GameFile_GetData, ADDR(CardDesc_File));
    return text_data + FIELD(uint32_t, offset_table, (idx & 0xffff) * 4);
}

/* which card it is (CARD_ID.bin), the same number for every picture of it */
GAME_FN(0x4022e0, CDECLCALL, uint16_t, Card_Kind, (uint32_t idx)) {
    if ((CardId_FileMade & 1) == 0) {
        CardId_FileMade |= 1;
        CALL(DataFile_Init, &CardId_File, (const char *)STR(0x5eb4f4, "Mege/bin#/CARD_ID.bin"));
        CALL(Exit_Register, AT_CardIdFile_Destroy);
    }
    if ((uint16_t)idx > KIND_NIMBLE_MOMONGA) {
        return 0xffff;
    }
    uint32_t table = CALL(GameFile_GetData, &CardId_File);
    return *(uint16_t *)(table + (idx & 0xffff) * 2);
}

/* constructor: stores vtable, builds a temporary ref-counted string from a C string, passes it to base init */
typedef struct LocalStr {
    uint32_t tag;   /* 0x00  only the low byte is set by the original */
    uint32_t ptr;   /* 0x04 */
    uint32_t len;   /* 0x08 */
    uint32_t cap;   /* 0x0c */
} LocalStr;
_Static_assert(offsetof(LocalStr, ptr) == 4 && offsetof(LocalStr, len) == 8 &&
               offsetof(LocalStr, cap) == 0xc && sizeof(LocalStr) == 0x10, "LocalStr");

/* a file from Mege, opened by name */
GAME_FN(0x402340, THISCALL, uint32_t *, DataFile_Init, (uint32_t *self, const char *src)) {
    LocalStr s = {0};
    uint32_t len;
    uint32_t i;

    CALL(GameFile_Construct, self);
    s.tag = (uint32_t)(uint8_t)(uint32_t)src;
    self[0] = ADDR(DataFile_Vtable);

    len = 0;
    while (src[len] != '\0') len++;

    s.ptr = 0;
    s.len = 0;
    s.cap = 0;
    if ((uint8_t)CALL(String_Reserve, &s, len, 1)) {
        char *buf = (char *)s.ptr;
        for (i = 0; i < len; i++) buf[i] = src[i];
        s.len = len;
        ((char *)s.ptr)[len] = '\0';
    }

    CALL(GameFile_LoadInSearchPaths, self, &s);

    if (s.ptr != 0) {
        uint8_t *p = (uint8_t *)s.ptr - 1;
        uint8_t c = *p;
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, p);
        } else {
            *p = (uint8_t)(c - 1);
        }
    }
    return self;
}

/* deleting destructor: destroys the object, frees it when the caller passed delete */
GAME_FN(0x402420, THISCALL, uint32_t, DataFile_Delete, (void *self, uint8_t flags)) {
    CALL_THIS(0x402440, self);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return (uint32_t)self;
}

/* atexit handler: destroys the CARD_ID.bin file object */
GAME_FN(0x402450, CDECLCALL, uint32_t, CardIdFile_Destroy, (void)) {
    return CALL_THIS(0x402440, &CardId_File);
}

/* the id of the card with this number (CARD_IntID.bin), from 2000 up its second picture */
GAME_FN(0x402460, CDECLCALL, uint32_t, Card_FromKind, (uint32_t kind)) {
    uint32_t atexit_result = 1;
    if ((CardIntId_FileMade & 1) == 0) {
        CardIntId_FileMade |= 1;
        CALL(DataFile_Init, &CardIntId_File, (const char *)STR(0x5eb50c, "Mege/bin#/CARD_IntID.bin"));
        atexit_result = CALL(Exit_Register, AT_CardIntIdFile_Destroy);
    }
    kind &= 0xffff;
    if (kind >= 4000) {
        return atexit_result & 0xffff0000;
    }
    uint32_t table = CALL(GameFile_GetData, &CardIntId_File);
    return *(uint16_t *)(table + (kind % 2000) * 2) + (kind >= 2000);
}

/* atexit handler: destroys the CARD_IntID.bin file object */
GAME_FN(0x4024d0, CDECLCALL, uint32_t, CardIntIdFile_Destroy, (void)) {
    return CALL_THIS(0x402440, &CardIntId_File);
}

/* the 16-bit entry with this index from CARD_Pack.bin, whose file object is loaded on first use */
GAME_FN(0x4024e0, CDECLCALL, uint32_t, CardPack_GetEntry, (int32_t index)) {
    if ((CardPack_FileMade & 1) == 0) {
        CardPack_FileMade |= 1;
        CALL(DataFile_Init, &CardPack_File, STR(0x5eb528, "Mege/bin#/CARD_Pack.bin"));
        CALL(Exit_Register, AT_CardPackFile_Destroy);
    }
    uint32_t table = CALL(GameFile_GetData, &CardPack_File);
    return *(uint16_t *)(table + index * 2);
}

/* atexit handler: destroys the CARD_Pack.bin file object */
GAME_FN(0x402530, CDECLCALL, uint32_t, CardPackFile_Destroy, (void)) {
    return CALL_THIS(0x402440, &CardPack_File);
}

GAME_FN(0x402540, CDECLCALL, uint16_t, Card_SortRank, (int index)) {
    uint32_t table = CALL(GameFile_GetData, ADDR(CardSort_File));
    return *(uint16_t *)(table + index * 2);
}

/* the text of dialog string idx: an offset from the second table points into the first */
GAME_FN(0x402560, CDECLCALL, int32_t, Dialog_Text, (int32_t idx)) {
    uint32_t strings = CALL(GameFile_GetData, ADDR(DialogIndex_File));
    uint32_t offsets = CALL(GameFile_GetData, ADDR(DialogText_File));
    return (int32_t)(offsets + FIELD(uint32_t, strings, idx * 4));
}

GAME_FN(0x402590, CDECLCALL, uint32_t, Card_TypeText, (uint32_t value)) {
    if (value == 0) {
        return ADDR(String_Blank);
    }
    return CALL(Dialog_Text, value + 0x1f4);
}

GAME_FN(0x4025b0, CDECLCALL, uint32_t, Card_AttributeText, (uint32_t value)) {
    if (value == 0) {
        return ADDR(String_Blank);
    }
    return CALL(Dialog_Text, value + 0x212);
}

/* 1 to 0x14 a monster's race, 0x15 trap, 0x16 spell, 0x17 and 0x18 god cards */
GAME_FN(0x4025d0, CDECLCALL, uint32_t, Card_Type, (uint32_t kind)) {
    return (CALL(CardProp_Get, kind) >> 0x14) & 0x1f;
}

/* returns entry `kind & 0x7ff` from the lazily-initialised CARD_Prop.bin table */
GAME_FN(0x4025f0, CDECLCALL, uint32_t, CardProp_Get, (uint32_t kind)) {
    if ((CardProp_FileMade & 1) == 0) {
        CardProp_FileMade |= 1;
        CALL(DataFile_Init, ADDR(CardProp_File), (uint32_t)STR(0x5eb540, "Mege/bin#/CARD_Prop.bin"));
        CALL(Exit_Register, (uint32_t)AT_CardPropFile_Construct);
    }
    uint32_t props = CALL(GameFile_GetData, ADDR(CardProp_File));
    return *(uint32_t *)(props + (kind & 0x7ff) * 4);
}

/* tail-call thunk: invokes thiscall routine CardPropFile_ConstructImpl on global object CardProp_File */
GAME_FN(0x402640, CDECLCALL, uint32_t, CardPropFile_Construct, (void)) {
    return CALL_THIS(0x402440, (uint32_t)&CardProp_File);
}

/* 1 light, 2 dark, 3 water, 4 fire, 5 earth, 6 wind, 8 spell, 9 trap */
GAME_FN(0x402650, CDECLCALL, uint32_t, Card_Attribute, (uint32_t kind)) {
    switch ((uint16_t)CALL(Card_Type, kind)) {
    case TYPE_TRAP:
        return 9;
    case TYPE_SPELL:
        return 8;
    }
    return CALL(CardProp_Get, kind) >> 0x1d;
}

GAME_FN(0x402690, CDECLCALL, uint32_t, Card_IsMonster, (uint32_t kind)) {
    if ((uint16_t)CALL(Card_Type, kind) != 0 && (uint16_t)CALL(Card_Type, kind) < 0x15) {
        return 1;
    }
    return 0;
}

GAME_FN(0x4026c0, CDECLCALL, uint32_t, Card_Level, (uint32_t kind)) {
    uint32_t type = CALL(Card_Type, kind) & 0xffff;
    if (type >= TYPE_TRAP) {
        if (type <= 0x17) {
            return 0;
        }
        if (type == 0x18) {
            return 10;
        }
    }
    return (CALL(CardProp_Get, kind) >> 0x19) & 0xf;
}

/* 1 counter, 2 field, 3 equip, 4 continuous, 5 quick-play, 6 ritual */
GAME_FN(0x402700, CDECLCALL, uint32_t, Card_SpellIcon, (uint32_t kind)) {
    uint32_t type = CALL(Card_Type, kind) & 0xffff;
    if (type == TYPE_TRAP || type == TYPE_SPELL) {
        return (CALL(CardProp_Get, kind) >> 0x11) & 7;
    }
    return 0;
}

/* 0 normal, 1 effect, 2 fusion, 3 ritual, 7 spell, 8 trap, 9 other */
GAME_FN(0x402740, CDECLCALL, uint32_t, Card_Frame, (uint32_t kind)) {
    uint32_t id = CALL(Card_Kind, kind) & 0xffff;
    if (id == 0x776) {
        return 3;
    }
    if (id > 0x776 && id <= 0x778) {
        return 1;
    }
    switch (CALL(Card_Type, kind) & 0xffff) {
    case TYPE_TRAP:
        return 8;
    case TYPE_SPELL:
        return 7;
    case 0x17:
        return 9;
    }
    return (CALL(CardProp_Get, kind) >> 0x12) & 3;
}

GAME_FN(0x4027b0, CDECLCALL, uint32_t, Card_Attack, (uint32_t kind)) {
    uint32_t type = CALL(Card_Type, kind) & 0xffff;
    if ((int32_t)type >= TYPE_TRAP) {
        if (type <= 0x17) {
            return 0;
        }
        if (type == 0x18) {
            return 4000;
        }
    }
    return ((CALL(CardProp_Get, kind) >> 9) & 0x1ff) * 10;
}

/* traps and spells have no defense, the second god card type keeps a fixed one */
GAME_FN(0x402800, CDECLCALL, uint32_t, Card_Defense, (uint32_t card)) {
    uint32_t type = CALL(Card_Type, card) & 0xffff;
    if (type >= TYPE_TRAP) {
        if (type <= 0x17) {
            return 0;
        }
        if (type == 0x18) {
            return 4000;
        }
    }
    return (CALL(CardProp_Get, card) & 0x1ff) * 10;
}
