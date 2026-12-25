#include "../decomp.h"

/* prepares a 16-byte temporary descriptor, hands it to a sub-object, and handles the oversized-buffer path */
typedef struct Obj44ab40 {
    uint8_t pad_00[0x1c];        /* 0x00 */
    uint32_t field_1c;           /* 0x1c */
    uint32_t field_20;           /* 0x20 */
    uint8_t pad_24[4];           /* 0x24 */
    uint8_t field_28;            /* 0x28 */
    uint8_t pad_29[3];           /* 0x29 */
    uint32_t field_2c;           /* 0x2c */
    uint8_t pad_30[0x58];        /* 0x30 */
    volatile uint32_t field_88;  /* 0x88 */
} Obj44ab40;
_Static_assert(offsetof(Obj44ab40, field_1c) == 0x1c &&
               offsetof(Obj44ab40, field_20) == 0x20 &&
               offsetof(Obj44ab40, field_28) == 0x28 &&
               offsetof(Obj44ab40, field_2c) == 0x2c &&
               offsetof(Obj44ab40, field_88) == 0x88, "Obj44ab40");

/* Takes the deck that sits behind the trunk in the trunk file. */
GAME_FN(0x44ab40, THISCALL, uint32_t, DeckStore_LoadTrunkDeck, (Obj44ab40 *self, uint32_t arg1)) {
    volatile uint32_t tmp[4];
    uint32_t orig0 = ORIG_STACK(uint32_t, 0x0);
    uint8_t ch = *(uint8_t *)arg1;
    tmp[0] = (orig0 & 0xffffff00u) | (uint32_t)ch;
    tmp[1] = 0;
    tmp[2] = 0;
    tmp[3] = 0;

    CALL(String_AssignSub, (uint32_t)tmp, arg1, 0, String_NoPosition);

    uint32_t edi = (uint32_t)((uint8_t *)self + 0x14);
    uint32_t r = CALL(ByteBuffer_LoadFile, edi, (uint32_t)tmp[0], (uint32_t)tmp[1],
                           (uint32_t)tmp[2], (uint32_t)tmp[3]);
    self->field_88 = r;

    if (r == 0) {
        uint32_t start = self->field_1c;
        int32_t len;
        if (start == 0) {
            len = 0;
        } else {
            len = (int32_t)(self->field_20 - start);
        }
        self->field_28 = 0;
        self->field_2c = 0;
        if (len > 0x13c6) {
            uint32_t cnt = 0x13c6;
            do {
                CALL(ByteBuffer_TransferByte, edi, (uint32_t)&arg1);
                cnt--;
            } while (cnt != 0);
            self->field_88 = CALL(DeckStore_ReadMyDeck, (uint32_t)self, 1);
            CALL(ByteBuffer_BeginWrite, edi);
            return self->field_88;
        } else {
            Deck_MainCount = 0;
            Deck_FusionCount = 0;
            Deck_SideCount = 0;
        }
    }

    CALL(ByteBuffer_BeginWrite, edi);
    return self->field_88;
}
