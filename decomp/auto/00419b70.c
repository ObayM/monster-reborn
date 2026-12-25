#include "../types/card_view.h"
#include "../types/duel.h"
#include "../pictures.h"

#define RD(a,o)   (*(uint32_t *)((uintptr_t)(a) + (o)))

/* the picture whose index the slot holds, loaded and marked as just used */
static uint32_t PictureAt(uint32_t icons, uint32_t *slot)
{
    VCALL(RD(icons, 0x50), 0, slot);
    VCALL(icons, 8, *slot, 0xffffffff);
    RD(RD(icons, 0x28), *slot * 4) = 0;
    return RD(RD(icons, 0x60), 4 + *slot * 8);
}

/* draws the race and attribute icons beside a card when an effect forces other ones than the card's own */
GAME_FN(0x419b70, THISCALL, void, CardView_DrawBonusIcons, (CardView *self, Surface *target)) {
    uint32_t s[14] = {0};   /* s[i] is frame offset 0x10 + 4*i */
    uint32_t spot = self->spot.word;
    uint32_t icons, picture, frame_width;
    int32_t sign, half, icon_y, icon_x;

    if (((uint8_t)spot & 0x3e) < 10) {
        CALL(Monster_CalcStats, spot & 1, ((spot >> 6) & 0xff) + ((spot >> 1) & 0x1f), &s[7]);
        uint32_t forced = (uint16_t)(s[7] >> 16);
        s[2] = forced >> 8;
        s[1] = forced & 0xff;
    } else {
        uint32_t kind, player, slot, offset;
        s[1] = 0;
        s[2] = 0;
        kind = CALL(Card_Kind, self->card) & 0xffff;
        spot = self->spot.word;
        player = spot & 1;
        slot = ((spot >> 6) & 0xff) + ((spot >> 1) & 0x1f);
        offset = slot * 0x90 + player * 0xd44;
        Place *place = (Place *)(ADDR(Place_Card) + offset);
        if ((int32_t)kind > KIND_PROHIBITION) {
            if (kind == KIND_SCROLL_OF_BEWITCHMENT) {
                s[2] = place->value;
            }
        } else if (kind == KIND_PROHIBITION) {
            /* the picture of the card named for Prohibition */
            uint32_t count = place->link_count;
            if ((int32_t)count > 0) {
                uint32_t i = 0;
                do {
                    if ((place->links[i].kind & 0xf) == LINK_PROHIBITED) {
                        int32_t mini_width = CardArt_MiniWidth;
                        int32_t mini_height = CardArt_MiniHeight;
                        s[5] = (uint32_t)(mini_width / 2);
                        s[6] = (uint32_t)(mini_height / 2);
                        icons = (uint32_t)CardArt_MiniList;
                        s[0] = place->link_from[i];
                        uint32_t art = PictureAt(icons, &s[0]);
                        VCALL(target, SURFACE_DRAW, art, self->x, self->y, 0, &s[5], 0);
                        return;
                    }
                    i++;
                } while ((int32_t)i < (int32_t)count);
            }
        } else if ((int32_t)kind >= KIND_DNA_SURGERY && (int32_t)kind <= KIND_THE_REGULATION_OF_TRIBE) {
            s[1] = place->value;
        }
    }

    s[7] = CardArt_MiniWidth;
    uint32_t seats = Duel_Seats;
    uint32_t shown_spot = self->spot.word;
    sign = 1 - 2 * (int32_t)((~seats & 1) ^ (~shown_spot & 1));
    half = (CardArt_MiniHeight * sign) / 2;
    icon_y = (int32_t)self->y - half;
    s[5] = (uint32_t)sign;

    if (s[1] != 0 && (int32_t)s[1] < TYPE_TRAP) {
        uint32_t forced_race = s[1];
        uint32_t card_race = CALL(Card_Type, self->card) & 0xffff;
        if (forced_race != card_race) {
            icons = (uint32_t)CardView_Icons;
            s[0] = 5;
            picture = PictureAt(icons, &s[0]);
            VCALL(picture, SURFACE_GET_SIZE, &s[3], &s[4]);
            icons = (uint32_t)CardView_Icons;
            frame_width = (uint32_t)((int32_t)s[3] / (int32_t)RD(RD(icons, 8), 0x2c));
            s[11] = 0;
            s[1] = 5;
            s[10] = (forced_race - 1) * frame_width;
            s[3] = frame_width;
            s[12] = forced_race * frame_width;
            s[13] = s[4];
            icon_x = (int32_t)self->x - (((int32_t)s[7] * sign) / 2);
            uint32_t shown = PictureAt(icons, &s[1]);
            VCALL(target, 0x4c,
                      shown,
                      (uint32_t)(icon_x - (int32_t)s[3] / 2),
                      (uint32_t)(icon_y - (int32_t)s[4] / 2),
                      &s[10], 0, 0);
        }
    }

    if (s[2] != 0 && (int32_t)s[2] < 7) {
        uint32_t forced_attribute = s[2];
        uint32_t card_attribute = CALL(Card_Attribute, self->card) & 0xffff;
        if (forced_attribute != card_attribute) {
            icons = (uint32_t)CardView_Icons;
            s[1] = 4;
            picture = PictureAt(icons, &s[1]);
            VCALL(picture, SURFACE_GET_SIZE, &s[3], &s[4]);
            icons = (uint32_t)CardView_Icons;
            frame_width = (uint32_t)((int32_t)s[3] / (int32_t)RD(RD(icons, 8), 0x24));
            s[11] = 0;
            s[2] = 4;
            s[10] = (forced_attribute - 1) * frame_width;
            s[3] = frame_width;
            s[12] = forced_attribute * frame_width;
            s[13] = s[4];
            icon_x = (((int32_t)s[7] * sign) / 2) + (int32_t)self->x;
            uint32_t shown = PictureAt(icons, &s[2]);
            icon_y = icon_y - (int32_t)s[4] / 2;
            icon_x = icon_x - (int32_t)s[3] / 2;
            VCALL(target, 0x4c,
                      shown,
                      (uint32_t)icon_x, (uint32_t)icon_y,
                      &s[10], 0, 0);
        }
    }
}
