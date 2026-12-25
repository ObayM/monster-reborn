#include "../pictures.h"

typedef struct { uint8_t alloc, pad[3]; char *ptr; uint32_t len, res; } Str_4a9fd0;

/* std::string's assignment: shares the other one's text when it can, else copies it */
static void assign_4a9fd0(Str_4a9fd0 *to, Str_4a9fd0 *from)
{
    uint32_t n = from->len, npos = GAME_VAR(uint32_t, String_NoPosition);
    if (npos < n) n = npos;
    if (to == from) {
        CALL(String_Erase, to, n, npos);
        CALL(String_Erase, to, 0, 0);
        return;
    }
    if (n && n == from->len) {
        char *text = from->ptr ? from->ptr : (char *)String_Empty;
        if ((uint8_t)text[-1] < 0xfe) {
            CALL(RefString_Release, to, 1);
            text = from->ptr ? from->ptr : (char *)String_Empty;
            to->ptr = text;
            to->len = from->len;
            to->res = from->res;
            text[-1]++;
            return;
        }
    }
    if ((uint8_t)CALL(StrBuf_Reserve, to, n, 1)) {
        const char *text = from->ptr ? from->ptr : (char *)String_Empty;
        char *room = to->ptr;
        for (uint32_t i = 0; i < n; i++) room[i] = text[i];
        CALL(sub_402960, to, n);
    }
}

/* shows the card picked with a click, unless the game's current screen doesn't allow that kind: asks first if it
 * has to, then hands its name on or just moves it */
GAME_FN(0x4a9fd0, THISCALL, uint32_t, sub_4a9fd0, (uint8_t *self))
{
    uint32_t kind = FIELD(uint32_t, self, 0x74), result = 0;
    if (!kind) return 0;
    uint32_t holder = FIELD(uint32_t, self, 4);
    if (!holder || !CALL_STD(VIRTUAL(holder, 0x60), holder)) {
        uint32_t screen = FIELD(uint32_t, CALL(ThreadTable_FindCurrent_494470), 0x94);
        switch (screen) {
        case 2:
            if (kind == 2) {
                if (self[0x7c]) return 0;
            } else if (kind == 4 || kind == 11) return 0;
            break;
        case 3:
            if (kind == 3 || kind == 10) return 0;
            break;
        case 4:
            if (self[0x30] && (uint8_t)CALL_THIS(VIRTUAL(self, 0x3c), self)) break;
            if (kind == 4 || kind == 11) return 0;
            break;
        case 5: case 6: case 7: case 8:
            if (kind == screen || kind == 12) return 0;
            break;
        default:
            return 0;
        }
    }
    if (self[0x7a]) {
        uint32_t made = 0;
        if (FIELD(uint32_t, self, 0x3c) && FIELD(uint32_t, self, 0x40)) {
            uint8_t *box = (uint8_t *)guest_frame() + 0x2c;   /* gets into a list ordered by address */
            CALL(sub_4a9cc0, box);
            uint32_t title = CALL_THIS(VIRTUAL(self, 0x40), self);
            CALL(sub_4abdd0, box, FIELD(uint32_t, self, 0x3c), FIELD(uint32_t, self, 0x40), title);
            made = CALL(Surface_BlitConvert, box, self, 0, 0, 0, 0, 0);
            if (!made) {
                CALL_THIS(VIRTUAL(self, 0xe0), self, FIELD(uint32_t, self, 0x3c), FIELD(uint32_t, self, 0x40), self[0x78], self[0x7c]);
                made = CALL(Surface_BlitConvert, self, box, 0, 0, 0, 0, 0);
            }
            CALL(sub_4a9db0, box);
        }
        if (!made) {
            CALL(sub_4ac1b0, self, FIELD(uint32_t, self, 0x6c));
            CALL(sub_4ac110, self);
            return 0;
        }
    }
    if ((uint8_t)CALL_THIS(VIRTUAL(self, 0x3c), self)) {
        Str_4a9fd0 *name = (Str_4a9fd0 *)(self + 0x44), text;
        text.alloc = ORIG_STACK(uint8_t, 0x27);
        text.ptr = 0;
        text.len = text.res = 0;
        assign_4a9fd0(&text, name);
        uint32_t flag = self[0x54], copy[4];
        CALL(Str_CopyCtor, copy, &text);
        result = CALL_THIS(VIRTUAL(self, 0xdc), self, copy[0], copy[1], copy[2], copy[3], flag);
        assign_4a9fd0(name, &text);
        if (text.ptr) {
            uint8_t shared = text.ptr[-1];
            if (shared && shared != 0xff) text.ptr[-1] = shared - 1;
            else CALL(Mem_Free, text.ptr - 1);
        }
    } else if (FIELD(uint32_t, self, 0x3c) && FIELD(uint32_t, self, 0x40)) {
        CALL_THIS(VIRTUAL(self, 0xe0), self, FIELD(uint32_t, self, 0x3c), FIELD(uint32_t, self, 0x40), self[0x78], self[0x7c]);
    }
    CALL(sub_4ac1b0, self, FIELD(uint32_t, self, 0x6c));
    CALL(sub_4ac110, self);
    return result | CALL_THIS(VIRTUAL(self, 0xd4), self);
}
