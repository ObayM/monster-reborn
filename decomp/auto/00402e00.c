#include "../types/std.h"

/* Text_Release, keeping the user count in a local the way this function does */
static void release(uint32_t text)
{
    if (text == 0) return;
    uint8_t *users = (uint8_t *)(text - 1);
    uint8_t count = *users;
    if (count == 0 || count == 0xff) CALL(Mem_Free, users);
    else *users = count - 1;
}

/* Plays a voice line, with its bust-up animation if it has one. */
GAME_FN(0x402e00, CDECLCALL, void, BustUp_Play, (int32_t reaction, int32_t sound))
{
    String strings[3];
    String *name = &strings[0];
    String *ending = &strings[1];
    String *number = &strings[2];

    if (sound == 0) return;

    if (reaction == 0) {
        uint32_t cue = CALL(Mem_Alloc, 0x18);
        if (cue != 0) {
            CALL(ScreenObject_Construct, cue, 1);
            FIELD(uint32_t, cue, 0x10) = sound;
            FIELD(uint32_t, cue, 0x14) = 0;
            FIELD(uint32_t, cue, 0) = ADDR(SoundCue_Vtable);
            CALL(Sound_Play, sound, 0);
            CALL(DuelField_AddOverlay, cue);
            return;
        }
        CALL(DuelField_AddOverlay, 0);
        return;
    }

    FIELD(uint8_t, name, 0) = sound;
    CALL(String_Tidy, name, 0);

    const char *prefix;
    uint32_t length, i;
    prefix = (const char *)STR(0x5eb564, "bust_up/reaction");
    length = 0;
    while (prefix[length] != '\0') length++;
    if ((uint8_t)CALL(String_Reserve, name, length, 1)) {
        char *text = (char *)FIELD(uint32_t, name, 4);
        for (i = 0; i < length; i++) text[i] = prefix[i];
        CALL(String_SetLength, name, length);
    }

    uint32_t digits = CALL(String_FromInt64, number, reaction, reaction >> 31, 2);
    uint32_t file = CALL(String_ConcatCStr, ending, digits, ADDR(Text_TxtSuffix));
    CALL(String_AppendSub, name, file, 0, String_NoPosition);
    CALL(String_Tidy, ending, 1);
    release(FIELD(uint32_t, number, 4));

    uint32_t memory = CALL(Mem_Alloc, 0xbc);
    uint32_t overlay;
    if (memory != 0) {
        const char *path = String_Text(name);
        overlay = CALL(BustUpReaction_Construct, memory, path, sound, 1);
    } else {
        overlay = 0;
    }
    CALL(DuelField_AddOverlay, overlay);

    release(FIELD(uint32_t, name, 4));
}
