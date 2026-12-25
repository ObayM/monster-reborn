#include "../types/std.h"

static void copy_bytes(char *dst, const char *src, uint32_t n) {
    while (n) { *dst++ = *src++; n--; }
}

/* builds the two global strings deck_c/overwrite.txt and deck_c/replay_quest.txt (ref-counted string objects) */
GAME_FN(0x473340, THISCALL, void, QuestionWindow_ConstructLayouts, (uint32_t self)) {
    uint8_t alloc_byte = (uint8_t)(self >> 24);
    String *layouts = (String *)ADDR(QuestionWindow_Layouts);
    String *overwrite = &layouts[0];
    String *replay = &layouts[1];
    const char *overwrite_path = (const char *)STR(0x5ebecc, "deck_c/overwrite.txt");
    const char *replay_path = (const char *)STR(0x5ec64c, "deck_c/replay_quest.txt");

    overwrite->alloc = alloc_byte;
    uint32_t overwrite_len = 0;
    while (overwrite_path[overwrite_len]) overwrite_len++;
    String_Reset(overwrite);
    if (CALL(String_Reserve, overwrite, overwrite_len, 1) & 0xff) {
        copy_bytes(overwrite->text, overwrite_path, overwrite_len);
        overwrite->length = overwrite_len;
        overwrite->text[overwrite_len] = 0;
    }

    replay->alloc = alloc_byte;
    uint32_t replay_len = 0;
    while (replay_path[replay_len]) replay_len++;
    String_Reset(replay);
    uint32_t max_size = CALL_THIS(AT_String_MaxSize, replay);
    if (max_size < replay_len) {
        CALL(String_ThrowLengthError);
    }
    char *text = replay->text;
    if (text != NULL && (uint8_t)text[-1] != 0 && (uint8_t)text[-1] != 0xff) {
        if (replay_len == 0) {
            text[-1]--;
            CALL(String_Tidy, replay, 0);
            return;
        }
        CALL(String_Grow, replay, replay_len);
        text = replay->text;
    } else {
        if (replay_len == 0) {
            CALL(String_Tidy, replay, 1);
            return;
        }
        uint32_t room = replay->room;
        if (!(room <= 0x1f && room >= replay_len)) {
            CALL(String_Tidy, replay, 1);
            CALL(String_Grow, replay, replay_len);
            text = replay->text;
        }
    }
    copy_bytes(text, replay_path, replay_len);
    text = replay->text;
    replay->length = replay_len;
    text[replay_len] = 0;
}
