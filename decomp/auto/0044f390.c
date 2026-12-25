#include "../pictures.h"
#include "../types/screen_effect.h"

static int32_t Sar32(uint32_t value, int shift) {
    if (shift == 0) return (int32_t)value;
    uint32_t shifted = value >> shift;
    if (value & 0x80000000u) shifted |= ~0u << (32 - shift);
    return (int32_t)shifted;
}

/* Draws the card being set and the ring of eight marks closing around it. */
GAME_FN(0x44f390, THISCALL, void, SetEffect_Draw, (SetEffect *effect, uint8_t *arg)) {
    int32_t height = 0;
    int32_t width = 0;
    int32_t piece;
    uint32_t scale;
    uint32_t angle;

    int32_t time = effect->effect.time;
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
    uint32_t spot_word = effect->spot;
    uint32_t player_bit = (~spot_word) & 1u;
    uint32_t defense_bit = (spot_word >> 14) & 1u;
    uint32_t turn = (defense_bit + 2u * (seat_bit ^ player_bit)) * 0x5au;

    uint8_t *card_picture = (uint8_t *)CALL(CardArt_GetFieldPicture, &effect->art, turn);

    VCALL(card_picture, 0x38, &width, &height);

    uint32_t time_again = effect->effect.time;
    uint32_t shrink_index = (time_again - 0x80u) & 0x1ffu;
    uint32_t shrink_cos = FIELD(uint32_t, (void *)ADDR(Math_Cosines), shrink_index * 4u);
    int32_t shrink = Sar32(shrink_cos, 9);

    uint32_t draw_x = effect->x - (uint32_t)(width / 2);
    uint32_t draw_y = effect->y - (uint32_t)(height / 2);

    VCALL(arg, 0xac, card_picture, draw_x, draw_y, (uint32_t)shrink, 0u, 0u, 0u);

    /* picks a piece of the layout, marks it used and returns its picture */
    piece = (effect->is_monster == 0) ? 1 : 0;

    uint32_t glow = picture(&effect->pictures, &piece);
    CALL(Sprite_DrawBlendedRotated, arg, glow, effect->x, effect->y, angle, scale, scale, fade);

    piece = 2;

    uint8_t *mark_picture = (uint8_t *)picture(&effect->pictures, &piece);
    VCALL(mark_picture, 0x38, &width, &height);

    uint8_t *mark = (uint8_t *)effect->ring;
    for (scale = 0u; (int32_t)scale < 0x80; scale += 0x10u, mark += 8) {
        uint32_t mark_time = effect->effect.time;
        int32_t delay = (int32_t)(mark_time - scale);
        int32_t drop_rate = delay / 8;

        if (delay >= 0) {
            piece = ((uint32_t)drop_rate & 1u) + 2u * (effect->is_monster == 0 ? 1u : 0u) + 2u;

            uint32_t ring_picture = picture(&effect->pictures, &piece);

            uint32_t arg_vtbl = FIELD(uint32_t, arg, 0);

            uint32_t square = (uint32_t)drop_rate * (uint32_t)drop_rate;
            int32_t fall = (int32_t)square;
            uint32_t drop = (uint32_t)(fall / 16);

            uint32_t mark_y = FIELD(uint32_t, mark, 4)
                            - drop
                            - (uint32_t)(height / 2);
            uint32_t mark_x = FIELD(uint32_t, mark, 0)
                            - (uint32_t)(width / 2);

            uint32_t arg_draw_piece = FIELD(uint32_t, (void *)arg_vtbl, 0xb0);
            CALL_THIS(arg_draw_piece, arg, ring_picture, mark_x, mark_y,
                      (uint32_t)fade, 0u, 0u, 0u);
        }
    }
}
