#include "../decomp.h"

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
