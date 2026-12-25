#include "../decomp.h"

/* advances a small state machine (states 0x7a..0x80) and returns the next state code */
typedef struct Obj58c080 Obj58c080;
struct Obj58c080 {
    uint16_t id;         /* 0x00 */
    uint16_t flags;      /* 0x02 */
    uint8_t mode;        /* 0x04 */
    uint8_t reserved[3]; /* 0x05 */
    uint16_t value;      /* 0x08 */
};
_Static_assert(offsetof(Obj58c080, id) == 0x00 && offsetof(Obj58c080, flags) == 0x02 &&
               offsetof(Obj58c080, mode) == 0x04 && offsetof(Obj58c080, value) == 0x08, "Obj58c080");

GAME_FN(0x58c080, CDECLCALL, uint16_t, Run_Nobleman, (Obj58c080 *obj)) {
    if ((obj->mode & 4) != 0) return 0;
    switch (GAME_VAR(uint8_t, Ask_RunStep)) {
    case 0x7a:
        CALL(Event_Post, 0x60 | (((obj->flags & 1) == 0) ? 0x8000 : 0), 1, 0, 0);
        return 1;
    case 0x7b:
        CALL(Event_Post, 0x60 | ((uint32_t)(obj->flags & 1) << 15), 1, 0, 0);
        return 0x7a;
    case 0x7c:
        CALL(Question_ViewOpponentsDeck, 1 - (uint32_t)(obj->flags & 1));
        return 0x7b;
    case 0x7d:
        CALL(Question_ViewOpponentsDeck, (uint32_t)(obj->flags & 1));
        return 0x7c;
    case 0x7e: {
        uint32_t r = CALL(Card_Kind, (uint32_t)obj->value);
        CALL(Deck_BanishKind, 1 - (uint32_t)(obj->flags & 1), r, 1, 1);
        return 0x7d;
    }
    case 0x7f: {
        uint32_t r = CALL(Card_Kind, (uint32_t)obj->value);
        CALL(Deck_BanishKind, (uint32_t)(obj->flags & 1), r, 1, 0);
        return 0x7e;
    }
    case 0x80: {
        uint32_t val, id, b, off, esi, ebx, out;
        Obj58c080 *card = obj;
        if (CALL(Effect_TargetIsThere, card, 0, &obj) == 0) return 0;   /* the argument's slot gets the result */
        out = (uint32_t)obj;
        esi = out & 0xff;
        ebx = (out >> 8) & 0xff;
        off = 0xd44u * (esi & 1) + 0x90u * ebx;
        if ((*(uint32_t *)(Place_Card + off) & 0xfff) == 0) return 0;
        if ((*(uint8_t *)(Place_Flags + off) & 2) != 0) return 0;
        if (CALL(Effect_GetsPastBigShieldGardna, card, esi, ebx) == 0) return 0;
        val = *(uint16_t *)(Place_Card + off) & 0xfff;
        card->value = (uint16_t)val;
        CALL(Place_TurnOverBy, card, esi, ebx, 0);
        CALL(Event_ShowFlip, esi, val);
        CALL(Place_BanishBy, card, esi, ebx, 0);
        id = CALL(Card_Kind, (uint32_t)card->id) & 0xffff;
        if (id == 0x485) {
            b = CALL(Card_Type, val);
            if ((uint16_t)b < 0x15 && CALL(Card_HasFlipEffect, val, 0xffffffffu) != 0)
                return 0x7f;
            return 0;
        }
        if (id == 0x486) {
            b = CALL(Card_Type, val);
            return ((uint16_t)(b - 0x15) == 0) ? 0x7f : 0;
        }
        return 0;
    }
    default:
        return 0;
    }
}
