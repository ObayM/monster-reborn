#include "../decomp.h"

/* puts the command's card onto the table, shows it, and stamps it with the player's next copy number */
GAME_FN(0x40bbb0, CDECLCALL, uint32_t, Command_SetUpCard, (void)) {
    uint32_t event_word = Event_Current;    /* the player in bit 15, the place above it */
    uint32_t arg_word = Event_Arg2;         /* the card's kind below, how it goes down above */
    uint32_t player = (event_word & 0xffffu) >> 15;
    uint32_t place = (event_word >> 16) & 0xffffu;
    uint32_t kind = arg_word & 0xffffu;
    uint32_t how = (arg_word >> 16) & 0xffffu;

    uint32_t id = CALL(Card_FromKind, kind);
    uint32_t card_word = ((id & 0xfffu) | ((player & 1u) << 12)) | 0x4000u;     /* id, owner, was_summoned */

    uint32_t card_ptr = 0;
    int placed = 0;

    if ((int32_t)place < 5) {
        uint32_t defense = (uint32_t)((int32_t)how % 10);
        int32_t tens = (int32_t)how / 10;
        uint32_t face_up = (tens == 0) ? 1u : 0u;
        uint32_t zone, row;
        if ((int32_t)place < 10) {
            zone = (uint32_t)((int32_t)place % 5);
            row = (uint32_t)(((int32_t)place / 5) * 5);
        } else {
            zone = 0;
            row = place;
        }
        /* where the picture goes: player, row, zone and how the card lies */
        uint32_t flags = ((defense & 0xffu) & 1u) | ((face_up & 1u) << 1);
        uint32_t views = Duel_CardViews;
        uint32_t packed = (flags << 8) | (zone & 0xffu);
        packed = (packed << 5) | (row & 0x1fu);
        packed = (packed << 1) | (player & 1u);
        row = (row & 0xffff0000u) | (packed & 0xffffu);

        uint32_t view_id = CALL(Card_FromKind, kind) & 0xffffu;
        CALL(CardViews_Create, views, view_id, (uint32_t)&row);
        CALL(Place_PutMonster, player, (uint32_t)((int32_t)place % 5), (uint32_t)&card_word, defense, face_up);
        card_ptr = CALL(Card_At, player, place, 0);
        placed = 1;
    } else if (!((int32_t)place > 10)) {
        uint32_t face_up = (how == 0) ? 1u : 0u;
        uint32_t zone, row;
        if ((int32_t)place < 10) {
            zone = (uint32_t)((int32_t)place % 5);
            row = (uint32_t)(((int32_t)place / 5) * 5);
        } else {
            zone = 0;
            row = place;
        }
        zone &= 0xffu;
        row &= 0x1fu;
        uint32_t views = Duel_CardViews;
        uint32_t packed = zone | (face_up << 9);
        packed = (packed << 5) | row;
        packed = (packed << 1) | (player & 1u);
        uint16_t view = (uint16_t)(packed & 0xffffu);

        uint32_t view_id = CALL(Card_FromKind, kind) & 0xffffu;
        CALL(CardViews_Create, views, view_id, (uint32_t)&view);
        CALL(Place_PutSpell, player, place, (uint32_t)&card_word, face_up);
        card_ptr = CALL(Card_At, player, place, 0);
        placed = 1;
    }

    if (placed) {
        uint8_t *stamp_ptr = (uint8_t *)(ADDR(Player_SummonCount) + player * 0xd44u);   /* the player's copy counter */
        uint32_t stamp = *stamp_ptr;
        uint32_t on_table = *(uint32_t *)card_ptr;
        *(uint32_t *)card_ptr = (on_table & 0x80ffffffu) | ((stamp & 0x7fu) << 24);
        *(uint16_t *)stamp_ptr = (uint16_t)(*(uint16_t *)stamp_ptr + 1u);
    }

    uint32_t state = Command_State & ~0x4000u;
    Command_State = state;
    return state;
}
