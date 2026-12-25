#include "../decomp.h"

typedef struct RunString {
    uint32_t alloc; /* 0x00 */
    char *text;     /* 0x04 */
    uint32_t length;/* 0x08 */
    uint32_t room;  /* 0x0c */
} RunString;
_Static_assert(offsetof(RunString, text) == 4 && offsetof(RunString, length) == 8, "RunString");

/* measures wrapped text into a rect, returns status (negated result of the char reader on success) */
GAME_FN(0x45a310, THISCALL, int32_t, TextLayout_NextRun, (uint8_t *self, uint32_t *rect)) {
    RunString run;
    int32_t token[4];
    uint32_t font_data[19];
    uint8_t had_word;
    uint32_t length, index, status, text_address;
    int32_t font_size;
    uint8_t *style;
    int32_t measured_width;

    FIELD(uint8_t, self, 4) = 0;
    FIELD(uint32_t, self, 0x37c) = 0;
    *(uint8_t *)&run = (uint8_t)(uint32_t)rect;
    CALL(String_Tidy, &run, 0);

    length = 0;
    while (((const char *)ADDR(String_Blank))[length] != 0) length++;
    if ((uint8_t)CALL(String_Reserve, &run, length, 1)) {
        for (index = 0; index < length; index++) run.text[index] = ((const char *)ADDR(String_Blank))[index];
        run.length = length;
        run.text[length] = 0;
    }
    had_word = 0;
    status = CALL(TextLayout_NextToken, self, token);
    token[3] = (int32_t)status;
    if (status != 0) {
        CALL(String_Tidy, &run, 1);
        return (int32_t)status;
    }
    for (;;) {
        uint32_t limit = String_NoPosition;
        length = 0;
        while (((char *)token)[length] != 0) length++;
        if (!(limit - run.length > length)) CALL(String_ThrowLengthError);
        if (length != 0) {
            uint32_t new_length = run.length + length;
            if ((uint8_t)CALL(String_Reserve, &run, new_length, 0)) {
                char *out = run.text + run.length;
                for (index = 0; index < length; index++) out[index] = ((char *)token)[index];
                CALL(String_SetLength, &run, new_length);
            }
        }
        if (token[0] == 0x20 || token[0] == 0x2d) {
            if (had_word) goto check_break;
        } else {
            had_word = 1;
        check_break:
            if (token[0] == 0x20 || token[0] == 0x2d || **(char **)(self + 0xe4) == 0x3c) break;
        }
        status = CALL(TextLayout_NextToken, self, token);
        token[3] = (int32_t)status;
        if (status != 0) break;
    }

    style = self + 0x7c;
    CALL(Font_Construct, font_data);
    text_address = run.text ? (uint32_t)run.text : ADDR(String_Empty);
    CALL(TextLayout_SetUpFont, self, font_data, style, text_address);
    font_size = FIELD(int32_t, style, 0x20);
    CALL(Font_SetHeight, font_data, font_size);
    status = CALL(Font_Measure, font_data, &token[1], &token[2]);
    while (status == 0) {
        measured_width = token[1];
        font_size--;
        if (font_size == 1 || measured_width < FIELD(int32_t, style, 4)) {
            char *first;
            WIN32(SetRect, rect, 0, 0, measured_width, token[2]);
            if (run.length == 1) {
                first = run.text;
                if (first) {
                    uint8_t users = (uint8_t)first[-1];
                    if (users != 0 && users != 0xff) {
                        CALL(String_Reserve, &run, 1, 0);
                        first = run.text;
                    }
                    if (first) {
                        first[-1] = (char)0xff;
                        first = run.text;
                    }
                } else {
                    first = (char *)ADDR(String_Empty);
                }
                FIELD(int32_t, self, 0x37c) = (int32_t)*first;
            }
            font_size = -token[3];
            CALL(Font_Destruct, font_data);
            first = run.text;
            if (first) {
                uint8_t users = (uint8_t)first[-1];
                if (users != 0 && users != 0xff) {
                    first[-1] = (char)(users - 1);
                } else {
                    CALL(Mem_Free, first - 1);
                }
            }
            return font_size;
        }
        CALL(Font_SetHeight, font_data, font_size);
        status = CALL(Font_Measure, font_data, &token[1], &token[2]);
    }
    CALL(Font_Destruct, font_data);
    if (run.text) {
        char *first = run.text;
        uint8_t users = (uint8_t)first[-1];
        if (users != 0 && users != 0xff) {
            first[-1] = (char)(users - 1);
            return 3;
        }
        CALL(Mem_Free, first - 1);
    }
    return 3;
}
