#include "../types/card_view.h"
#include "../types/number_font.h"

/* asks the icon list's texture manager for a slot and clears its entry there */
static uint32_t Icon_Slot_Acquire(Layout *list, uint32_t want) {
    volatile uint32_t slot = want;
    void *manager = list->list.ref.obj;
    VCALL(manager, 0, &slot);
    VCALL(list, 0x08, slot, 0xffffffffu);
    FIELD(uint32_t *, list, 0x28)[slot] = 0;
    return slot;
}

/* the picture one slot of the icon list holds */
static Surface *Icon_Texture(Layout *list, uint32_t slot) {
    return ((OwnedPtr *)list->list.images.first)[slot].ptr;
}

/* one of the number strip's per digit sizes from the layout file */
static uint32_t Font_Config(uint32_t entry) {
    uint8_t *entries = (uint8_t *)(uintptr_t)NumberFont_Pictures->list.names;
    return FIELD(uint32_t, entries, entry);
}

/* draws one icon picture aligned onto the target */
static void Draw_Icon(Surface *target, Surface *texture, uint32_t x, uint32_t y) {
    VCALL(target, SURFACE_DRAW_ALIGNED, texture, x, y, 0, 0x100);
}

/* draws the sliding gauge/arrows for a unit and updates its smoothed positions */
GAME_FN(0x4194d0, THISCALL, void, CardView_DrawStats, (CardView *self, Surface *target)) {
    NumberFont *font = (NumberFont *)&self->number_vtbl;
    uint32_t flags = self->spot.word;
    int32_t count = (int32_t)(((flags >> 1) & 0x1f) + ((flags >> 6) & 0xff));
    uint32_t out[3];

    if (count > 10) {
        self->attack = CALL(Card_Attack, self->card) & 0xffff;
        self->defense = CALL(Card_Defense, self->card) & 0xffff;
        return;
    }
    if ((flags & 0x3e) || ((((Duel_Seats ^ flags) & 1) != 0) && !(flags & 0x8000))) {
        self->attack = CALL(Card_Attack, self->card) & 0xffff;
        self->defense = CALL(Card_Defense, self->card) & 0xffff;
        goto done;
    }
    CALL(Monster_CalcStats, flags & 1, (uint32_t)count, (uint32_t)(uintptr_t)out);
    if (self->card != (out[0] & 0xffff)) goto done;

    {
        int32_t stats_attack = (int32_t)out[1];
        int32_t stats_defense = (int32_t)out[2];
        int32_t old_attack = self->attack;
        int32_t dx = stats_attack - old_attack;
        int32_t old_defense = self->defense;
        int32_t dy = stats_defense - old_defense;
        int32_t step = (int32_t)((uint32_t)(old_attack - stats_attack) * 7u);
        int32_t new_attack = stats_attack + ((step + ((step >> 31) & 7)) >> 3);
        step = (int32_t)((uint32_t)(old_defense - stats_defense) * 7u);
        int32_t new_defense = stats_defense + ((step + ((step >> 31) & 7)) >> 3);
        uint32_t width;
        self->attack = new_attack;
        self->defense = new_defense;

        font->glyphs = (Surface *)CALL(ImageList_Get, NumberFont_Pictures, 1);
        width = Font_Config(0xc);
        font->columns = width;
        if (width == 0) width = 10;
        font->columns = width;

        int32_t digit_width = (int32_t)CALL(NumberFont_GetDigitWidth, font);
        int32_t height = (int32_t)CALL(NumberFont_GetHeight, font);
        uint32_t own_side = (uint32_t)((((uint8_t)~Duel_Seats) ^ FIELD(uint8_t, self, 0x24)) & 1);
        int32_t stats_y = (int32_t)(((own_side ? 0x5cu : 0u) - 0x2eu) + FIELD(uint32_t, self, 0x34)) - height / 2;

        width = CALL(Card_Defense, (uint16_t)self->card) & 0xffff;
        if (new_defense > (int32_t)width) {
            font->glyphs = (Surface *)CALL(ImageList_Get, NumberFont_Pictures, 2);
            width = Font_Config(0x14);
        } else {
            uint32_t defense_now = CALL(Card_Defense, (uint16_t)self->card) & 0xffff;
            if (new_defense < (int32_t)defense_now) {
                font->glyphs = (Surface *)CALL(ImageList_Get, NumberFont_Pictures, 3);
                width = Font_Config(0x1c);
            } else {
                font->glyphs = (Surface *)CALL(ImageList_Get, NumberFont_Pictures, 1);
                width = Font_Config(0xc);
            }
        }
        font->columns = width;
        if (width == 0) width = 10;
        font->columns = width;

        int32_t half = digit_width / 2;
        int32_t wide = (digit_width * 5) / 2;
        int32_t defense_x = self->x + half + wide;
        uint32_t defense_fade = ((self->spot.word & 0x4000) ? 0x60u : 0u) + 0xa0u;
        int32_t text_width = (int32_t)CALL(NumberFont_MeasureWidth, font, new_defense, 0, 0);
        CALL(NumberFont_DrawFaded, font, target, (uint32_t)(text_width / 2 + defense_x), (uint32_t)stats_y,
             new_defense, defense_fade, 0, 0);

        if (dy > 0) {
            Layout *icons = CardView_Icons;
            uint32_t slot = Icon_Slot_Acquire(icons, ((Game_FrameCount >> 2) & 1) + 10);
            uint32_t arrow_y = (uint32_t)stats_y - ((Game_FrameCount >> 1) & 3) - 7;
            Draw_Icon(target, Icon_Texture(icons, slot), defense_x, arrow_y);
        } else if (dy < 0) {
            Layout *icons = CardView_Icons;
            uint32_t slot = Icon_Slot_Acquire(icons, ((Game_FrameCount >> 2) & 1) + 12);
            uint32_t arrow_y = ((Game_FrameCount >> 1) & 3) + (uint32_t)stats_y - 9;
            Draw_Icon(target, Icon_Texture(icons, slot), defense_x, arrow_y);
        }

        font->glyphs = (Surface *)CALL(ImageList_Get, NumberFont_Pictures, 1);
        width = Font_Config(0xc);
        font->columns = width;
        if (width == 0) width = 10;
        font->columns = width;
        CALL(NumberFont_DrawDigitFaded, font, target, (uint32_t)(self->x + half), (uint32_t)stats_y, 10, 0xa0, 0);

        width = CALL(Card_Attack, (uint16_t)self->card) & 0xffff;
        if (new_attack > (int32_t)width) {
            font->glyphs = Icon_Texture(NumberFont_Pictures, Icon_Slot_Acquire(NumberFont_Pictures, 2));
            width = Font_Config(0x14);
        } else {
            uint32_t attack_now = CALL(Card_Attack, (uint16_t)self->card) & 0xffff;
            if (new_attack < (int32_t)attack_now) {
                font->glyphs = Icon_Texture(NumberFont_Pictures, Icon_Slot_Acquire(NumberFont_Pictures, 3));
                width = Font_Config(0x1c);
            } else {
                font->glyphs = Icon_Texture(NumberFont_Pictures, Icon_Slot_Acquire(NumberFont_Pictures, 1));
                width = Font_Config(0xc);
            }
        }
        font->columns = width;
        if (width == 0) width = 10;
        font->columns = width;

        int32_t attack_x = self->x - half - wide;
        uint32_t attack_fade = ((self->spot.word & 0x4000) ? 0xffffffa0u : 0u) + 0x100u;
        text_width = (int32_t)CALL(NumberFont_MeasureWidth, font, new_attack, 0, 0);
        CALL(NumberFont_DrawFaded, font, target, (uint32_t)(text_width / 2 + attack_x), (uint32_t)stats_y,
             new_attack, attack_fade, 0, 0);

        if (dx > 0) {
            Layout *icons = CardView_Icons;
            uint32_t slot = Icon_Slot_Acquire(icons, ((Game_FrameCount >> 2) & 1) + 10);
            uint32_t arrow_y = (uint32_t)stats_y - ((Game_FrameCount >> 1) & 3) - 7;
            Draw_Icon(target, Icon_Texture(icons, slot), attack_x, arrow_y);
        } else if (dx < 0) {
            Layout *icons = CardView_Icons;
            uint32_t slot = Icon_Slot_Acquire(icons, ((Game_FrameCount >> 2) & 1) + 12);
            uint32_t arrow_y = ((Game_FrameCount >> 1) & 3) + (uint32_t)stats_y - 9;
            Draw_Icon(target, Icon_Texture(icons, slot), attack_x, arrow_y);
        }
    }

done:
    {
        uint32_t spot_word = self->spot.word;
        if ((spot_word & 0x8000) && ((spot_word & 0x3e) <= 0x14)) {
            CALL(CardView_DrawBonusIcons, self, target);
            CALL(CardView_DrawCounterBadge, self, target);
            CALL(CardView_DrawTurnCounter, self, target);
        }
    }
}
