#include "../pictures.h"

static int32_t Sar32(uint32_t v, int n) {
    if (n == 0) return (int32_t)v;
    uint32_t r = v >> n;
    if (v & 0x80000000u) r |= ~0u << (32 - n);
    return (int32_t)r;
}

/* Draws the card being set and the ring of eight marks closing around it. */
GAME_FN(0x44f390, THISCALL, void, SetEffect_Draw, (uint8_t *self, uint8_t *arg)) {
    int32_t height = 0;
    int32_t width = 0;
    uint32_t piece;
    uint32_t scale;
    uint32_t angle;

    int32_t time = (int32_t)FIELD(uint32_t, self, 0x10);
    uint32_t spin_index = ((uint32_t)(time / 2)) & 0x1ffu;
    uint32_t spin_cos = FIELD(uint32_t, (void *)ADDR(Math_Cosines), spin_index * 4u);
    angle = (uint32_t)Sar32(0u - spin_cos, 8);

    if (time < 0x80) {
        scale = 0x10000u;
    } else {
        scale = (uint32_t)time << 9;
    }

    uint32_t fade_index = ((uint32_t)time - 0x80u) & 0x1ffu;
    uint32_t fade_cos = FIELD(uint32_t, (void *)ADDR(Math_Cosines), fade_index * 4u);
    int32_t fade = Sar32(fade_cos * 0xb0u, 16);

    uint32_t seat_bit = (~(uint32_t)Duel_Seats) & 1u;
    uint32_t spot_word = FIELD(uint16_t, self, 0x1c);
    uint32_t player_bit = (~spot_word) & 1u;
    uint32_t defense_bit = (spot_word >> 14) & 1u;
    uint32_t turn = (defense_bit + 2u * (seat_bit ^ player_bit)) * 0x5au;

    uint32_t card_picture = CALL(CardArt_GetFieldPicture, self + 0xac, turn);

    uint32_t card_vtbl = FIELD(uint32_t, (void *)(uint32_t)card_picture, 0);
    uint32_t card_get_size = FIELD(uint32_t, (void *)(uint32_t)card_vtbl, 0x38);
    CALL_THIS(card_get_size, (void *)(uint32_t)card_picture, &width, &height);

    uint32_t time_again = FIELD(uint32_t, self, 0x10);
    uint32_t shrink_index = (time_again - 0x80u) & 0x1ffu;
    uint32_t shrink_cos = FIELD(uint32_t, (void *)ADDR(Math_Cosines), shrink_index * 4u);
    int32_t shrink = Sar32(shrink_cos, 9);

    uint32_t draw_x = FIELD(uint32_t, self, 0x14) - (uint32_t)(width / 2);
    uint32_t draw_y = FIELD(uint32_t, self, 0x18) - (uint32_t)(height / 2);

    uint32_t arg_vtbl = FIELD(uint32_t, arg, 0);
    uint32_t arg_draw_card = FIELD(uint32_t, (void *)(uint32_t)arg_vtbl, 0xac);
    CALL_THIS(arg_draw_card, arg, (void *)(uint32_t)card_picture, draw_x, draw_y,
              (uint32_t)shrink, 0u, 0u, 0u);

    /* picks a piece of the layout, marks it used and returns its picture */
    piece = (FIELD(uint8_t, self, 0x1e) == 0) ? 1u : 0u;

    uint32_t chooser = FIELD(uint32_t, self, 0x70);
    uint32_t chooser_vtbl = FIELD(uint32_t, (void *)(uint32_t)chooser, 0);
    uint32_t chooser_pick = FIELD(uint32_t, (void *)(uint32_t)chooser_vtbl, 0);
    CALL_THIS(chooser_pick, (void *)(uint32_t)chooser, &piece);

    uint32_t layout_vtbl = FIELD(uint32_t, self, 0x20);
    uint32_t layout_show = FIELD(uint32_t, (void *)(uint32_t)layout_vtbl, 8);
    CALL_THIS(layout_show, self + 0x20, piece, 0xffffffffu);

    uint32_t shown = FIELD(uint32_t, self, 0x48);
    FIELD(uint32_t, (void *)(uint32_t)shown, piece * 4u) = 0u;

    uint32_t images = FIELD(uint32_t, self, 0x80);
    uint32_t picture = FIELD(uint32_t, (void *)(uint32_t)images, piece * 8u + 4u);
    uint32_t center_x = FIELD(uint32_t, self, 0x14);
    uint32_t center_y = FIELD(uint32_t, self, 0x18);
    CALL(Sprite_DrawBlendedRotated, arg, (void *)(uint32_t)picture, center_x, center_y,
               angle, scale, scale, fade);

    piece = 2u;

    chooser = FIELD(uint32_t, self, 0x70);
    chooser_vtbl = FIELD(uint32_t, (void *)(uint32_t)chooser, 0);
    chooser_pick = FIELD(uint32_t, (void *)(uint32_t)chooser_vtbl, 0);
    CALL_THIS(chooser_pick, (void *)(uint32_t)chooser, &piece);

    layout_vtbl = FIELD(uint32_t, self, 0x20);
    layout_show = FIELD(uint32_t, (void *)(uint32_t)layout_vtbl, 8);
    CALL_THIS(layout_show, self + 0x20, piece, 0xffffffffu);

    shown = FIELD(uint32_t, self, 0x48);
    FIELD(uint32_t, (void *)(uint32_t)shown, piece * 4u) = 0u;

    images = FIELD(uint32_t, self, 0x80);
    picture = FIELD(uint32_t, (void *)(uint32_t)images, piece * 8u + 4u);
    uint32_t picture_vtbl = FIELD(uint32_t, (void *)(uint32_t)picture, 0);
    uint32_t picture_get_size = FIELD(uint32_t, (void *)(uint32_t)picture_vtbl, 0x38);
    CALL_THIS(picture_get_size, (void *)(uint32_t)picture, &width, &height);

    uint8_t *mark = self + 0x104;
    for (scale = 0u; (int32_t)scale < 0x80; scale += 0x10u, mark += 8) {
        uint32_t mark_time = FIELD(uint32_t, self, 0x10);
        int32_t delay = (int32_t)(mark_time - scale);
        int32_t drop_rate = delay / 8;

        if (delay >= 0) {
            uint8_t is_monster = FIELD(uint8_t, self, 0x1e);
            piece = ((uint32_t)drop_rate & 1u) + 2u * (is_monster == 0 ? 1u : 0u) + 2u;

            chooser = FIELD(uint32_t, self, 0x70);
            chooser_vtbl = FIELD(uint32_t, (void *)(uint32_t)chooser, 0);
            chooser_pick = FIELD(uint32_t, (void *)(uint32_t)chooser_vtbl, 0);
            CALL_THIS(chooser_pick, (void *)(uint32_t)chooser, &piece);

            layout_vtbl = FIELD(uint32_t, self, 0x20);
            layout_show = FIELD(uint32_t, (void *)(uint32_t)layout_vtbl, 8);
            CALL_THIS(layout_show, self + 0x20, piece, 0xffffffffu);

            shown = FIELD(uint32_t, self, 0x48);
            FIELD(uint32_t, (void *)(uint32_t)shown, piece * 4u) = 0u;

            images = FIELD(uint32_t, self, 0x80);
            picture = FIELD(uint32_t, (void *)(uint32_t)images, piece * 8u + 4u);

            arg_vtbl = FIELD(uint32_t, arg, 0);
            angle = arg_vtbl;

            uint32_t square = (uint32_t)drop_rate * (uint32_t)drop_rate;
            int32_t fall = (int32_t)square;
            uint32_t drop = (uint32_t)(fall / 16);

            uint32_t mark_y = FIELD(uint32_t, mark, 4)
                            - drop
                            - (uint32_t)(height / 2);
            uint32_t mark_x = FIELD(uint32_t, mark, 0)
                            - (uint32_t)(width / 2);

            uint32_t arg_draw_piece = FIELD(uint32_t, (void *)(uint32_t)angle, 0xb0);
            CALL_THIS(arg_draw_piece, arg, (void *)(uint32_t)picture, mark_x, mark_y,
                      (uint32_t)fade, 0u, 0u, 0u);
        }
    }
}
