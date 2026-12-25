/* Edition, language, region and audio paths */
#include "../types/game_file.h"

/* Which of the three games this is: Yugi, Kaiba or Joey. */
GAME_FN(0x40f2d0, CDECLCALL, uint32_t, Edition_Get, (void)) {
    return Edition_Current;
}

/* the first id of this edition's card range: (edition + 11) * 100 */
GAME_FN(0x40f2e0, CDECLCALL, int32_t, Edition_GetIdBase, (void)) {
    return ((int32_t)CALL(Edition_Get) + 11) * 100;
}

/* a std::string being built by hand: the first byte is the shared-users slot of its text buffer */
typedef struct TempString TempString;

struct TempString {
    char head;          /* 0x00 */
    char pad[3];
    char *text;         /* 0x04 */
    uint32_t length;    /* 0x08 */
    uint32_t room;      /* 0x0c */
};
_Static_assert(offsetof(TempString, text) == 4 && offsetof(TempString, length) == 8 && offsetof(TempString, room) == 0xc, "TempString");

/* appends a nul-terminated text to a string being built, growing it as needed */
static void TempString_Append(TempString *str, const char *text) {
    uint32_t count = 0;
    while (text[count] != 0) count++;
    if (String_NoPosition - str->length <= count) {
        CALL(String_ThrowLengthError);
    }
    if (count != 0) {
        uint32_t new_length = str->length + count;
        if ((uint8_t)CALL(String_Reserve, str, new_length, 0) != 0) {
            char *dest = str->text + str->length;
            uint32_t i;
            for (i = 0; i < count; i++) dest[i] = text[i];
            str->length = new_length;
            str->text[new_length] = 0;
        }
    }
}

/* builds "Audio/" + edition dir + separator + language name into a temp string, assigns it to out, returns out */
GAME_FN(0x40f300, CDECLCALL, char *, Audio_BuildPath, (char *out, int32_t idx)) {
    TempString str;
    uint32_t count = 0;
    uint32_t edition;
    const char *base = (const char *)STR(0x5eb638, "Audio/");

    str.head = (char)idx;
    str.text = 0;
    str.length = 0;
    str.room = 0;
    while (base[count] != 0) count++;
    CALL(String_AssignN, &str, base, count);

    edition = CALL(Edition_Get);
    TempString_Append(&str, (const char *)GAME_VAR(uint32_t, ADDR(Edition_Names) + edition * 4));
    TempString_Append(&str, (const char *)ADDR(Path_Separator));
    TempString_Append(&str, (const char *)GAME_VAR(uint32_t, ADDR(Language_Names) + (uint32_t)idx * 4));

    *out = str.head;
    CALL(String_Tidy, out, 0);
    CALL(String_AssignSub, out, &str, 0, String_NoPosition);

    if (str.text != 0) {
        uint8_t users = (uint8_t)str.text[-1];
        if (users != 0 && users != 0xff) {
            str.text[-1] = (char)(users - 1);
            return out;
        }
        CALL(Mem_Free, str.text - 1);
    }
    return out;
}

/* picks a value from the first byte of Region.dat (or 1 if unavailable) and passes it mod 6 to Language_Set */
GAME_FN(0x40f510, CDECLCALL, uint32_t, Region_Init, (void)) {
    GameFile file;
    String name;
    uint8_t value = 1;
    uint32_t length = 0;
    const char *source = (const char *)STR(0x5eb640, "Region.dat");
    uint32_t result;
    uint8_t failed;

    CALL(GameFile_Construct, &file);
    while (source[length] != '\0') length++;

    String_Reset(&name);
    if ((uint8_t)CALL(String_Reserve, &name, length, 1) != 0) {
        char *text = name.text;
        uint32_t i;
        for (i = 0; i < length; i++) text[i] = source[i];
        name.length = length;
        name.text[length] = '\0';
    }

    result = CALL(GameFile_LoadInSearchPaths, &file, &name);
    failed = (result == 0);

    if (name.text != NULL) {
        char *text = name.text;
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = users - 1;
        }
    }
    name.text = NULL;
    name.length = 0;
    name.room = 0;

    if (failed) {
        uint8_t *data = (uint8_t *)CALL(GameFile_GetData, &file);
        Config_HasRegionFile = 1;
        value = data[0] >> 4;
    }
    CALL(Language_Set, value % 6);
    return CALL(GameFile_Destruct, &file);
}

/* returns id plus 2 when Language_Get says no language is set yet */
GAME_FN(0x40f650, CDECLCALL, int32_t, Language_AdjustId, (int32_t id)) {
    if ((uint16_t)CALL(Language_Get) == 0) return id + 2;
    return id;
}

/* static initializer, once */
GAME_FN(0x47b4f0, CDECLCALL, uint32_t, Language_StaticInit, (void))
{
    if (!(StaticInit_Guard & 1)) StaticInit_Guard |= 1;
    guest_shift(4);   /* a jmp */
    return CALL(Language_RegisterExit);
}

/* static initializer: registers Static_DoNothing as an atexit/onexit callback */
GAME_FN(0x47b510, CDECLCALL, uint32_t, Language_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_Static_DoNothing);
}

/* switches everything to language i */
GAME_FN(0x47b520, CDECLCALL, void, Language_Apply, (uint32_t i))
{
    /* the original pops no arguments until the last call, and the depth shows in leftovers that get saved */
    char *name = (char *)Language_Names[i];
    CALL(Language_Set, i);
    CALL(Locale_Configure, 0, name, i);
    CALL(DataFile_SetLanguageNames, i, 0, name, i);
    CALL(TextLayoutFactory_SetLanguage, i, i, 0, name, i);
    name = (char *)Language_Names[i];   /* the calls may have changed the table */
    Language_FallbackLetter = 'e';
    Language_Letter = name[0];
}
