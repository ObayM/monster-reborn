#include "../types/music_player.h"

/* assigns the first count bytes of from to s, following the sharing rules of std::string */
static void assign(String *s, const char *from, uint32_t count)
{
    if (count > 0xfffffffd) CALL(String_ThrowLengthError);
    uint8_t *users = (uint8_t *)s->text - 1;
    if (s->text && *users && *users != 0xff) {
        if (!count) {
            --*users;
            String_Reset(s);
            return;
        }
        CALL(String_Grow, s, count);
    } else if (!count) {
        CALL(String_Tidy, s, 1);
        return;
    } else if (s->room > 0x1f || s->room < count) {
        CALL(String_Tidy, s, 1);
        CALL(String_Grow, s, count);
    }
    __builtin_memcpy(s->text, from, count);
    s->length = count;
    s->text[count] = 0;
}

/* stops the current music, opens name for it and remembers the name; 1 when that failed */
GAME_FN(0x4948a0, THISCALL, uint32_t, MusicPlayer_Open, (MusicPlayer *self, const char *name))
{
    VCALL(self, MUSICPLAYER_STOP);
    void *music = self->music.ptr;
    uint32_t music_vtbl = FIELD(uint32_t, music, 0);
    uint32_t mode = VCALL(self, MUSICPLAYER_IS_LOOPING);
    uint8_t opened = CALL_THIS(FIELD(uint32_t, music_vtbl, 0), music, name, mode);
    uint32_t count = 0;
    while (name[count]) count++;
    assign(&self->name, name, count);
    VCALL(self, MUSICPLAYER_SET_POSITION, 0);
    return !opened;
}
