#include "../decomp.h"

/* periodic update of a player/zone card record and its encoded state */
GAME_FN(0x409700, CDECLCALL, void, TickCardState_409700, (void)) {
    uint32_t w2 = (uint32_t)GAME_VAR(uint16_t, 0xa550a2);
    uint32_t A = (w2 >> 1) & 0x7f;
    uint32_t key = w2 >> 8;
    uint32_t b0 = w2 & 1;

    uint32_t findret = CALL(Card_FindLocation, key);
    uint16_t B = (uint16_t)(findret >> 16);

    uint32_t w4 = GAME_VAR(uint32_t, 0xa550a4) & 0xffff;
    uint32_t C = w4 & 1;
    uint32_t edi = w4 >> 8;
    uint32_t esi = (w4 >> 1) & 0x7f;

    uint16_t w6 = (uint16_t)GAME_VAR(uint16_t, 0xa550a6);
    uint32_t E = w6 & 0xff;
    uint32_t F = (w6 >> 8) & 0xff;

    uint32_t state = GAME_VAR(uint32_t, Command_State) & 0x7f;

    if (state == 0) {
        uint32_t gate = CALL(sub_41d050, GAME_VAR(uint32_t, 0x5f300c));
        if ((gate & 0xff) == 0) {
            uint32_t ptr = CALL(Card_At, b0, A, (uint32_t)B);
            uint32_t field = *(uint32_t *)ptr;
            field &= 0xff1fffff;
            *(uint32_t *)ptr = field;
            CALL(CopyWord_5675c0, 0xa558b0, ptr);

            uint32_t temp = ((((B & 0xff) << 5) | (A & 0x1f)) << 1);
            uint32_t t = b0;
            t ^= (A & 0xff);
            t &= 1;
            t ^= A;
            t &= 0xc001;
            uint16_t H = (uint16_t)(temp | t);

            uint32_t r3 = CALL(sub_5703a0,
                                     (uint32_t)(H & 1),
                                     (uint32_t)((H >> 1) & 0x1f),
                                     (uint32_t)((H >> 6) & 0xff));
            H = (uint16_t)((H & 0xbfff) | ((r3 & 1) << 14));

            uint32_t r4 = CALL(Card_IsFaceUp,
                                     (uint32_t)(H & 1),
                                     (uint32_t)((H >> 1) & 0x1f),
                                     (uint32_t)((H >> 6) & 0xff));
            H = (uint16_t)((H & 0x7fff) | ((r4 & 1) << 15));

            uint32_t ax = ((C ^ (B & 0xff)) & 1);
            B = (uint16_t)(B ^ ax);

            uint32_t edx_val = (((edi + esi) << 1) & 0x3e) ^ (B & 1);
            uint32_t ecx_val = ((E << 1) | (F & 1)) << 14;
            B = (uint16_t)((edx_val | ecx_val) & 0xffff);

            CALL(Card_TakeAway,
                       (uint32_t)(H & 1),
                       (uint32_t)((H >> 1) & 0x1f),
                       (uint32_t)((H >> 6) & 0xff));

            uint32_t b32 = (uint32_t)B;
            CALL(Card_PutAt,
                       b32 & 1,
                       (b32 >> 1) & 0x1f,
                       (F << 8) | E,
                       0xa558b0);

            uint32_t rec = GAME_VAR(uint32_t, 0xa558b0) & 0xfff;
            CALL(Command_ShowCardMove, rec, (uint32_t)&H, (uint32_t)&B);

            uint32_t old = GAME_VAR(uint32_t, Command_State);
            uint32_t flip = ((old + 1) ^ old) & 0x7f;
            GAME_VAR(uint32_t, Command_State) = old ^ flip;
        }
    } else if (state == 1) {
        uint32_t old = GAME_VAR(uint32_t, Command_State);
        GAME_VAR(uint32_t, Command_State) = old & 0xffffbfff;
    }
}
