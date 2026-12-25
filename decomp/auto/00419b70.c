#include "../types/duel.h"
#include "../pictures.h"

#define RD(a,o)   (*(uint32_t *)((uintptr_t)(a) + (o)))
#define RD16(a,o) (*(uint16_t *)((uintptr_t)(a) + (o)))
#define RD8(a,o)  (*(uint8_t *)((uintptr_t)(a) + (o)))
#define VF(o,off) RD(RD((o),0),(off))

/* draws the race and attribute icons beside a card when an effect forces other ones than the card's own */
GAME_FN(0x419b70, THISCALL, void, CardView_DrawBonusIcons, (uint32_t self, uint32_t arg)) {
    uint32_t s[14] = {0};   /* s[i] is frame offset 0x10 + 4*i */
    uint32_t spot = RD16(self, 0x24);
    uint32_t icons, picture, frame_width;
    int32_t sign, half, icon_y, icon_x;

    if (((uint8_t)spot & 0x3e) < 10) {
        CALL(Monster_CalcStats, spot & 1, ((spot >> 6) & 0xff) + ((spot >> 1) & 0x1f), &s[7]);
        {
            uint32_t stats = (uint32_t)(uint16_t)(s[7] >> 16);
            s[2] = stats >> 8;
            s[1] = stats & 0xff;
        }
    } else {
        uint32_t kind, player, slot, offset;
        s[1] = 0;
        s[2] = 0;
        kind = CALL(Card_Kind, RD(self, 0x10)) & 0xffff;
        spot = RD16(self, 0x24);
        player = spot & 1;
        slot = ((spot >> 6) & 0xff) + ((spot >> 1) & 0x1f);
        offset = slot * 0x90 + player * 0xd44;
        if ((int32_t)kind > KIND_PROHIBITION) {
            if (kind == KIND_SCROLL_OF_BEWITCHMENT) {
                s[2] = RD16(ADDR(Place_Value), offset);
            }
        } else if (kind == KIND_PROHIBITION) {
            /* the card picture of the link target whose kind has the trap bit */
            uint32_t count = RD16(ADDR(Place_LinkCount), offset);
            if ((int32_t)count > 0) {
                uint32_t i = 0;
                uint32_t link = ADDR(Place_LinkKind) + offset;
                do {
                    if ((RD8(link, 0) & 0xf) == 9) {
                        int32_t mini_width = (int32_t)GAME_VAR(uint32_t, ADDR(CardArt_MiniWidth));
                        int32_t mini_height = (int32_t)GAME_VAR(uint32_t, ADDR(CardArt_MiniHeight));
                        s[5] = (uint32_t)(mini_width / 2);
                        s[6] = (uint32_t)(mini_height / 2);
                        icons = (uint32_t)CardArt_MiniList;
                        s[0] = RD16(ADDR(Place_LinkFrom), offset + 2 * i);
                        CALL_THIS(VF(RD(icons, 0x50), 0), RD(icons, 0x50), &s[0]);
                        CALL_THIS(VF(icons, 8), icons, s[0], 0xffffffff);
                        RD(RD(icons, 0x28), s[0] * 4) = 0;
                        CALL_THIS(VF(arg, 0xc), arg,
                                  RD(RD(icons, 0x60), 4 + s[0] * 8),
                                  RD(self, 0x30), RD(self, 0x34), 0, &s[5], 0);
                        return;
                    }
                    i++;
                    link += 2;
                } while ((int32_t)i < (int32_t)count);
            }
        } else if ((int32_t)kind >= KIND_DNA_SURGERY && (int32_t)kind <= KIND_THE_REGULATION_OF_TRIBE) {
            s[1] = RD16(ADDR(Place_Value), offset);
        }
    }

    s[7] = GAME_VAR(uint32_t, ADDR(CardArt_MiniWidth));
    {
        uint32_t seats = Duel_Seats;
        uint32_t shown_spot = RD16(self, 0x24);
        sign = 1 - 2 * (int32_t)(((~seats) & 1) ^ ((~shown_spot) & 1));
    }
    half = ((int32_t)GAME_VAR(uint32_t, ADDR(CardArt_MiniHeight)) * sign) / 2;
    icon_y = (int32_t)RD(self, 0x34) - half;
    s[5] = (uint32_t)sign;

    if (s[1] != 0 && (int32_t)s[1] < 0x15) {
        uint32_t forced_race = s[1];
        uint32_t card_race = CALL(Card_Type, RD(self, 0x10)) & 0xffff;
        if (forced_race != card_race) {
            icons = (uint32_t)CardView_Icons;
            s[0] = 5;
            CALL_THIS(VF(RD(icons, 0x50), 0), RD(icons, 0x50), &s[0]);
            CALL_THIS(VF(icons, 8), icons, s[0], 0xffffffff);
            RD(RD(icons, 0x28), s[0] * 4) = 0;
            picture = RD(RD(icons, 0x60), 4 + s[0] * 8);
            CALL_THIS(VF(picture, 0x38), picture, &s[3], &s[4]);
            icons = (uint32_t)CardView_Icons;
            frame_width = (uint32_t)((int32_t)s[3] / (int32_t)RD(RD(icons, 8), 0x2c));
            s[11] = 0;
            s[1] = 5;
            s[10] = (forced_race - 1) * frame_width;
            s[3] = frame_width;
            s[12] = forced_race * frame_width;
            s[13] = s[4];
            icon_x = (int32_t)RD(self, 0x30) - (((int32_t)s[7] * sign) / 2);
            CALL_THIS(VF(RD(icons, 0x50), 0), RD(icons, 0x50), &s[1]);
            CALL_THIS(VF(icons, 8), icons, s[1], 0xffffffff);
            RD(RD(icons, 0x28), s[1] * 4) = 0;
            CALL_THIS(VF(arg, 0x4c), arg,
                      RD(RD(icons, 0x60), 4 + s[1] * 8),
                      (uint32_t)(icon_x - (int32_t)s[3] / 2),
                      (uint32_t)(icon_y - (int32_t)s[4] / 2),
                      &s[10], 0, 0);
        }
    }

    if (s[2] != 0 && (int32_t)s[2] < 7) {
        uint32_t forced_attribute = s[2];
        uint32_t card_attribute = CALL(Card_Attribute, RD(self, 0x10)) & 0xffff;
        if (forced_attribute != card_attribute) {
            icons = (uint32_t)CardView_Icons;
            s[1] = 4;
            CALL_THIS(VF(RD(icons, 0x50), 0), RD(icons, 0x50), &s[1]);
            CALL_THIS(VF(icons, 8), icons, s[1], 0xffffffff);
            RD(RD(icons, 0x28), s[1] * 4) = 0;
            picture = RD(RD(icons, 0x60), 4 + s[1] * 8);
            CALL_THIS(VF(picture, 0x38), picture, &s[3], &s[4]);
            icons = (uint32_t)CardView_Icons;
            frame_width = (uint32_t)((int32_t)s[3] / (int32_t)RD(RD(icons, 8), 0x24));
            s[11] = 0;
            s[2] = 4;
            s[10] = (forced_attribute - 1) * frame_width;
            s[3] = frame_width;
            s[12] = forced_attribute * frame_width;
            s[13] = s[4];
            icon_x = (((int32_t)s[7] * sign) / 2) + (int32_t)RD(self, 0x30);
            CALL_THIS(VF(RD(icons, 0x50), 0), RD(icons, 0x50), &s[2]);
            CALL_THIS(VF(icons, 8), icons, s[2], 0xffffffff);
            RD(RD(icons, 0x28), s[2] * 4) = 0;
            icon_y = icon_y - (int32_t)s[4] / 2;
            icon_x = icon_x - (int32_t)s[3] / 2;
            CALL_THIS(VF(arg, 0x4c), arg,
                      RD(RD(icons, 0x60), 4 + s[2] * 8),
                      (uint32_t)icon_x, (uint32_t)icon_y,
                      &s[10], 0, 0);
        }
    }
}
