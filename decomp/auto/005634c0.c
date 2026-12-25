#include "../pictures.h"

/* sets the text: works out where every sign goes, line by line, then draws them; returns an error, or 0 */
struct list { uint8_t made; uint8_t *first, *last, *end; };

static void copy_style(uint8_t *self)
{
    uint32_t *to = (uint32_t *)(self + 0x80), *from = (uint32_t *)(self + 0x10);
    for (int i = 0; i < 9; i++) to[i] = from[i];
    for (int i = 0x34; i < 0x64; i += 0x10) CALL(Vector_AssignDwords, self + 0x70 + i, self + i);
    for (int i = 0x64; i < 0x68; i++) self[0x70 + i] = self[i];
    for (int i = 0x68; i < 0x7c; i += 4) FIELD(uint32_t, self, 0x70 + i) = FIELD(uint32_t, self, i);
}

GAME_FN(0x5634c0, THISCALL, uint32_t, Text_Set, (uint8_t *self, int sign))
{
    uint8_t *style = self + 0x7c;
    struct list bold, raised;
    struct rect box, *at;
    int start = 0, widest = 0, indent = 0, shift = 0, line_h = 0, line_w = 0, high = 0, next;
    uint8_t broken = 0;
    uint32_t read, code;

    copy_style(self);
    CALL(Vector_EraseTail32, self + 0x1fc, FIELD(uint32_t, self, 0x200), FIELD(uint32_t, self, 0x204));
    FIELD(uint32_t, self, 0x310) = 0;
    CALL(Vector_EraseOwned, self + 0xec, FIELD(uint32_t, self, 0xf0), FIELD(uint32_t, self, 0xf4));
    CALL(Vector_EraseTail32, self + 0x354, FIELD(uint32_t, self, 0x358), FIELD(uint32_t, self, 0x35c));
    bold.made = raised.made = (uint8_t)sign;
    bold.first = bold.last = bold.end = raised.first = raised.last = raised.end = 0;
    for (;;) {
        int align = FIELD(int, style, 0x5c);
        read = CALL(Text_MeasureNext, self, &box);
        uint8_t breaks = CALL(String_ContainsToken, self, FIELD(uint32_t, self, 0x37c));
        uint8_t full = box.right + line_w + indent > FIELD(int, style, 4);
        if (!read && full && breaks && !broken) {
            code = CALL(TextParser_NextToken, self, &next);
            if (code) next = -1;
            FIELD(int, self, 0x374) = next;
            FIELD(uint32_t, self, 0x378) = code;
            if (code || !(uint8_t)CALL(String_ContainsToken, self, next)) {
                broken = 1;
                full = 0;
            }
        }
        if (full || read == 1 || read == 2) {
            broken = 0;
            if (align == 0) shift = indent;
            else if (align == 1) shift = (FIELD(int, style, 4) - line_w) >> 1;
            else if (align == 2) shift = FIELD(int, style, 4) - line_w;
            int x = shift;
            struct { uint8_t made; struct rect *at; } *signs;
#define SIGNS() (signs = FIELD(void *, self, 0xf0))
#define SIGN_COUNT ((FIELD(int, self, 0xf4) - FIELD(int, self, 0xf0)) >> 3)
            for (uint32_t i = start; SIGNS() && i < (uint32_t)SIGN_COUNT; i++) {
                at = signs[i].at;
                int width = at->right;
                at->left += x;
                at->right += x;
                if (at->right > widest) widest = at->right;
                x += FIELD(int, style, 0x10) + width - 4;
                int rise = ((int *)raised.first)[i];
                if (rise == 1) {
                    int gap = (line_h - at->bottom) / 2;
                    at->top += gap + high;
                    at->bottom = line_h - gap + high;
                } else if (rise == (self[0x3b0] ? 2 : 0)) {
                    at->top += line_h - at->bottom + high;
                    at->bottom = line_h + high;
                } else if (rise == (self[0x3b0] ? 0 : 2)) {
                    at->top += high;
                    at->bottom += high;
                }
                at->right -= 4;
                if (bold.first[i]) at->right += 2;
            }
            start = SIGNS() ? SIGN_COUNT : 0;
            if (line_h) high += FIELD(int, style, 8) + line_h;
            else if (read != 2) high += FIELD(int, style, 0xc);
            int tabs = FIELD(int, self, 0x310);
            shift = line_h = line_w = 0;
            if (tabs) {
                FIELD(int, self, 0x310) = 0;
                indent = (FIELD(int, style, 0x10) + box.right - 4) * tabs;
            }
        }
        if (read == 1) continue;
        if (read) break;
        line_w += FIELD(int, style, 0x10) + box.right - 4;
        int tall = self[4] ? box.bottom + 2 : box.bottom;
        if (line_h < tall) line_h = tall;
        if (line_h < FIELD(int, style, 0xc)) line_h = FIELD(int, style, 0xc);
        at = (struct rect *)(uintptr_t)CALL(Mem_Alloc, 0x10);
        *at = box;
        CALL(Vector_PushOwned, self + 0xec, at != 0, at);
        CALL(Vector_InsertBytes, &bold, bold.last, 1, self + 4);
        CALL(Vector_InsertN32, &raised, raised.last, 1, style + 0x60);
    }
    code = read;
    if (read == 2) {
        code = 0;
        if ((uint8_t)sign) {
            if (high && widest) {
                int w = widest, h = high;
                if (self[0x3b0]) w = high, h = widest;
                CALL_THIS(VIRTUAL(self, 0xc), self, w, h);
                copy_style(self);
                uint8_t *kept = self + 0x1fc;
                uint32_t last = CALL(Vector_CopyDwords, FIELD(uint32_t, kept, 8), FIELD(uint32_t, kept, 8), FIELD(uint32_t, kept, 4));
                CALL_THIS(AT_Vector8_DestroyNothing, kept, last, FIELD(uint32_t, kept, 8));
                FIELD(uint32_t, kept, 8) = last;
                for (struct rect **place = FIELD(struct rect **, self, 0xf0) + 1;;) {
                    code = CALL(TextParser_NextToken, self, &sign);
                    if (code == 1) continue;
                    if (code) { if (code == 2) code = 0; break; }
                    at = *place;
                    if (self[0x3b0]) {
                        int left = at->left;
                        at->left = w - at->bottom;
                        at->bottom = at->right;
                        at->right = w - at->top;
                        at->top = left;
                    }
                    int own = -1 - sign;
                    if (own < 0) CALL_THIS(VIRTUAL(self, 8), self, style, sign, at);
                    else {
                        uint32_t pics = FIELD(uint32_t, self, 0x390);
                        if (FIELD(int, pics, 0x20) <= own) { code = 1; break; }
                        uint32_t pic = CALL(Array_GetElem, FIELD(uint32_t, pics, 8) + own * 20, 0);
                        at = *place;
                        CALL_THIS(VIRTUAL(self, 0x10), self, pic, at->left, at->top);
                    }
                    place += 2;
                }
            } else {
                uint8_t *signs = self + 0xec;
                uint32_t last = CALL(Vector8_MoveArrays, FIELD(uint32_t, signs, 8), FIELD(uint32_t, signs, 8), FIELD(uint32_t, signs, 4));
                CALL_THIS(AT_Vector_FreeOwnedRange, signs, last, FIELD(uint32_t, signs, 8));
                FIELD(uint32_t, signs, 8) = last;
                CALL_THIS(VIRTUAL(self, 0xc), self, 1, 1);
            }
        }
    }
    CALL(Mem_Free, raised.first);
    guest_shift(-4);
    CALL(Mem_Free, bold.first);
    guest_shift(4);
    return code;
}
