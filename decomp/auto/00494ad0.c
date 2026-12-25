#include "../types/music_player.h"

/* tells the Music object that its file went away, through vtable slot 0x30 */
static uint32_t MusicPlayer_Notify(MusicPlayer *player)
{
    uint32_t *music = (uint32_t *)player->music.ptr;
    uint32_t vtable = *(uint32_t *)music;
    return CALL_THIS(((uint32_t *)vtable)[12], music);
}

/* stops the music and resets the name to the blank text */
GAME_FN(0x494ad0, THISCALL, uint32_t, MusicPlayer_Close, (MusicPlayer *player))
{
    uint32_t length;
    String *name;
    uint32_t text;
    uint32_t room;
    uint32_t i, j, words;
    uint8_t refcount;
    const uint8_t *blank;
    uint8_t *dst;

    VCALL(player, MUSICPLAYER_STOP);

    blank = (const uint8_t *)ADDR(String_Blank);
    length = 0;
    while (blank[length] != 0) {
        length++;
    }

    if (length > 0xfffffffdU) {
        CALL(String_ThrowLengthError);
    }

    name = &player->name;
    text = (uint32_t)name->text;

    if (text != 0) {
        refcount = *(uint8_t *)(text - 1);
        if (refcount != 0 && refcount != 0xff) {
            if (length == 0) {
                *(uint8_t *)(text - 1) = (uint8_t)(refcount - 1);
                CALL(String_Tidy, name, 0);
                return MusicPlayer_Notify(player);
            }
            CALL(String_Grow, name, length);
            goto copy;
        }
    }

    if (length == 0) {
        CALL(String_Tidy, name, 1);
        return MusicPlayer_Notify(player);
    }

    room = name->room;
    if (room > 0x1fU || room < length) {
        CALL(String_Tidy, name, 1);
        CALL(String_Grow, name, length);
    }

copy:
    dst = (uint8_t *)name->text;
    words = length >> 2;
    for (i = 0; i < words; i++) {
        *(uint32_t *)(dst + (i << 2)) = *(const uint32_t *)(blank + (i << 2));
    }
    j = length & 3U;
    for (i = 0; i < j; i++) {
        dst[(words << 2) + i] = blank[(words << 2) + i];
    }

    text = (uint32_t)name->text;
    name->length = length;
    *(uint8_t *)(text + length) = 0;
    return MusicPlayer_Notify(player);
}
