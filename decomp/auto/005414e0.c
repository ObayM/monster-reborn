#include "../types/std.h"

/* the byte in front of a string's text counts other owners: 0 means there is no counter,
 * 0xff means the buffer is already private */
static int Path_TextShared(const char *text)
{
    return text[-1] != 0 && (uint8_t)text[-1] != 0xff;
}

/* the text pointer of the global path; string calls can move the buffer, so it is read again after each */
static char *Path_Text(void)
{
    return GAME_VAR(char *, ADDR(Path_CurrentDirText));
}

/* normalizes the global path string (Path_CurrentDir): strips a leading quote, drops a file name
 * when the path holds a dot, and appends a trailing backslash if missing */
GAME_FN(0x5414e0, CDECLCALL, void, Path_SetCurrentDir, (String *path)) {
    uint32_t self = ADDR(Path_CurrentDir);

    if (path->length == 0)
        return;
    CALL(String_AssignSub, self, path, 0, String_NoPosition);

    /* force the text private so it cannot move under us */
    char *text = Path_Text();
    const char *first;
    if (text == 0) {
        first = (const char *)ADDR(String_Empty);
    } else {
        if (Path_TextShared(text))
            CALL(String_Reserve, self, Path_CurrentDirLength, 0);
        text = Path_Text();
        if (text)
            text[-1] = (char)0xff;
        first = Path_Text();
    }

    uint32_t dotPos;
    if (*first == '"') {
        text = Path_Text();
        if (text != 0 && Path_TextShared(text)) {
            /* copy the shared buffer away before it is edited; text still points at the old one */
            uint32_t count = 0;
            CALL(String_Tidy, self, 1);
            while (text[count] != 0)
                count++;
            CALL(String_AssignN, self, text, count);
        }
        text = Path_Text();
        if (Path_CurrentDirLength != 0) {
            uint32_t len = Path_CurrentDirLength;
            CALL(Mem_MoveBytes, text, text + 1, len - 1);
            uint32_t newLen = Path_CurrentDirLength - 1;
            if ((uint8_t)CALL(String_Reserve, self, newLen, 0) != 0) {
                text = Path_Text();
                Path_CurrentDirLength = newLen;
                text[newLen] = 0;
            }
        }
        /* looks for a dot, the mark of a file name; the one-character "." is built on the stack */
        uint32_t dot = ((uint32_t)(uintptr_t)path & ~0xffu) | '.';
        dotPos = CALL(String_Find, self, &dot, 0, 1);
    } else {
        dotPos = String_NoPosition;
    }

    if (dotPos != String_NoPosition) {
        CALL(Path_StripFileName, self);
        return;
    }

    /* make the text private again and look at its last character */
    text = Path_Text();
    if (text) {
        if (Path_TextShared(text))
            CALL(String_Reserve, self, Path_CurrentDirLength, 0);
        text = Path_Text();
        if (text) {
            text[-1] = (char)0xff;
            text = Path_Text();
        }
    }
    uint32_t len = Path_CurrentDirLength;
    char *end = text ? text + len : 0;
    char last = end[-1];
    if (last == '\\' || last == '/')
        return;
    if (String_NoPosition - len < 2) {
        CALL(String_ThrowLengthError);
        len = Path_CurrentDirLength;
    }
    uint32_t newLen = len + 1;
    if ((uint8_t)CALL(String_Reserve, self, newLen, 0) != 0) {
        text = Path_Text();
        *(text + Path_CurrentDirLength) = '\\';
        text = Path_Text();
        Path_CurrentDirLength = newLen;
        text[newLen] = 0;
    }
}
