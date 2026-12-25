#include "../decomp.h"

/* computes a score/weight for a card-command struct and passes it to Player_TakeDamage */
typedef struct CardCmd CardCmd;
struct CardCmd {
    uint16_t id;     /* 0x00 */
    uint16_t flags;  /* 0x02 */
    uint16_t flags2; /* 0x04 */
    uint16_t val;    /* 0x06 */
};
_Static_assert(offsetof(CardCmd, id) == 0 && offsetof(CardCmd, flags) == 2 &&
               offsetof(CardCmd, flags2) == 4 && offsetof(CardCmd, val) == 6, "CardCmd");

GAME_FN(0x584e60, CDECLCALL, uint16_t, Run_DealDamage, (CardCmd *cmd)) {
    const uint8_t *b = (const uint8_t *)cmd;
    uint32_t side = 1u - (uint32_t)(b[2] & 1u);
    uint32_t v;

    if (b[4] & 4) return 0;

    v = CALL(Card_Kind, (uint32_t)cmd->id) & 0xffffu;
    switch (v) {
    case 0x58:
        return CALL(Player_TakeDamage, side, (uint32_t)cmd->val) & 0xffff0000u;
    case 0x109:
        return CALL(Player_TakeDamage, side, CALL(Field_CountSpells, side, 0u, 0u, 1u) * 500u) & 0xffff0000u;
    case 0x156:
        return CALL(Player_TakeDamage, (uint32_t)(b[6] & 1u), 200u) & 0xffff0000u;
    case 0x157:
        return CALL(Player_TakeDamage, (uint32_t)(b[6] & 1u), 500u) & 0xffff0000u;
    case 0x158:
        return CALL(Player_TakeDamage, (uint32_t)(b[6] & 1u), 600u) & 0xffff0000u;
    case 0x159:
        return CALL(Player_TakeDamage, (uint32_t)(b[6] & 1u), 800u) & 0xffff0000u;
    case 0x1e9:
    case 0x215:
        return CALL(Player_TakeDamage, side, 1000u) & 0xffff0000u;
    case 0x1ff:
        return CALL(Player_TakeDamage, side, 500u) & 0xffff0000u;
    case 0x3ef:
        return CALL(Player_TakeDamage, (uint32_t)(b[6] & 1u), 300u) & 0xffff0000u;
    case 0x408:
        return CALL(Player_TakeDamage, side, CALL(Field_CountMonsters, side) * 500u) & 0xffff0000u;
    case 0x40f: {
        uint32_t a = (uint32_t)(b[6] & 1u);
        uint32_t c = ((const uint8_t *)0xa55d68)[a * 3396u];
        return CALL(Player_TakeDamage, a, c * 200u) & 0xffff0000u;
    }
    case 0x52c: {
        uint32_t fl = (uint32_t)cmd->flags;
        uint32_t a = fl & 1u;
        uint32_t b5 = (fl >> 1) & 0x1fu;
        uint32_t e = ((const uint32_t *)0xa55d74)[b5 * 36u + a * 849u];
        if ((uint16_t)(e & 0xfffu) == cmd->id && cmd->val != 0)
            return CALL(Player_TakeDamage, side, 500u) & 0xffff0000u;
        return CALL(Player_TakeDamage, side, 0u) & 0xffff0000u;
    }
    case 0x598:
        return CALL(Player_TakeDamage, side, 1200u) & 0xffff0000u;
    case 0x59b:
    case 0x59c:
        return CALL(Player_TakeDamage, side, 800u) & 0xffff0000u;
    default:
        return CALL(Player_TakeDamage, side, 0u) & 0xffff0000u;
    }
}
