#include "../types/std.h"

/* reads one whitespace-delimited token from *pp into a new string at out; a flagged lead byte
 * (table bit 4) makes the next byte be taken unconditionally */
GAME_FN(0x560700, CDECLCALL, uint32_t, Token_Read, (uint8_t *out, uint8_t **pp)) {
    String token;
    String *result = (String *)out;
    uint32_t escaped = 0;
    uint32_t needed;
    uint8_t c;

    token.alloc = (uint8_t)(uintptr_t)pp;
    token.text = NULL;
    token.length = 0;
    token.room = 0;

    for (;;) {
        c = **pp;
        if (escaped) {
            if ((uint32_t)(String_NoPosition - token.length) < 2)
                CALL(String_ThrowLengthError);
            needed = token.length + 1;
            if ((uint8_t)CALL(String_Reserve, &token, needed, 0)) {
                token.text[token.length] = c;
                token.length = needed;
                token.text[needed] = 0;
            }
            escaped = 0;
            (*pp)++;
            continue;
        }
        if (c == ' ' || c == '\t' || c == '\0' || c == '\n' || c == '\r')
            break;
        if (GAME_VAR(uint8_t, ADDR(Codepage_LeadByteFlags) + c) & 4)
            escaped = 1;
        if ((uint32_t)(String_NoPosition - token.length) < 2)
            CALL(String_ThrowLengthError);
        needed = token.length + 1;
        if ((uint8_t)CALL(String_Reserve, &token, needed, 0)) {
            token.text[token.length] = c;
            token.length = needed;
            token.text[needed] = 0;
        }
        (*pp)++;
    }

    result->alloc = token.alloc;
    String_Reset(result);
    CALL(String_AssignSub, result, &token, 0, String_NoPosition);
    Text_Release(token.text);
    return (uint32_t)out;
}
