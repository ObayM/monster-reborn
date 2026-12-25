#include "../decomp.h"

typedef struct ParseCtx ParseCtx;
struct ParseCtx {
    uint8_t  unk00[0x1c];   /* 0x00 */
    uint32_t str_begin;     /* 0x1c */
    uint32_t str_end;       /* 0x20 */
    uint32_t unk24;         /* 0x24 */
    uint8_t  flag;          /* 0x28 */
    uint8_t  pad29[3];      /* 0x29 */
    uint32_t count;         /* 0x2c */
};
_Static_assert(offsetof(ParseCtx, str_begin) == 0x1c && offsetof(ParseCtx, str_end) == 0x20 &&
               offsetof(ParseCtx, flag) == 0x28 && offsetof(ParseCtx, count) == 0x2c, "ParseCtx");

/* resets the context's buffer, runs the mode-specific step, then feeds a small string descriptor to the buffer */
GAME_FN(0x44a830, THISCALL, uint32_t, DeckStore_SaveDeck,
        (ParseCtx *self, uint32_t mode, uint32_t arg2, uint32_t ref, uint32_t a4, uint32_t a5)) {
    uint8_t *esi = (uint8_t *)self + 0x14;
    uint32_t tmp[4];
    uint32_t ret;

    CALL(ByteBuffer_BeginWrite, esi);
    self->flag = 1;
    self->count = 0;
    self->str_end = self->str_begin;

    if (mode == 0) {
        CALL(DeckStore_ReadMyDeck, self, 0);
    } else if (mode == 1) {
        CALL(DeckStore_ReadOpponentDeck, self);
    }

    tmp[0] = (uint32_t)(uint8_t)arg2;
    tmp[1] = 0;
    tmp[2] = 0;
    tmp[3] = 0;
    CALL(String_AssignSub, tmp, STACK_ARGS(uint32_t, 1), 0, String_NoPosition);

    ret = CALL(ByteBuffer_SaveFile, esi, tmp[0], tmp[1], tmp[2], tmp[3]);
    CALL(ByteBuffer_BeginWrite, esi);

    if (ref != 0) {
        uint8_t *p = (uint8_t *)ref;
        uint8_t v = p[-1];
        if (v == 0 || v == 0xff) {
            CALL(Mem_Free, p - 1);
        } else {
            p[-1] = (uint8_t)(v - 1);
        }
    }
    return ret;
}
