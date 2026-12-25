#include "../types/duel.h"

/* moves the battle substep, the low byte of Duel_PhaseStep, one forward */
static uint32_t NextBattleSubstep(void) {
    uint32_t step = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));
    uint8_t low = (uint8_t)step;
    uint32_t next = ((step + 1) ^ low) & 0xff;
    uint16_t word = Duel_PhaseStep;
    Duel_PhaseStep = (uint16_t)(word ^ (uint16_t)next);
    return 0;
}

/* the attack is declared, one state at a time: the targets are remembered, cards that answer to a
 * declaration get their say, and the declare trigger is posted */
GAME_FN(0x5a1f30, CDECLCALL, uint32_t, BattleStep_Declare, (uint32_t attacker)) {
    uint32_t step = GAME_VAR(uint32_t, ADDR(Duel_PhaseStep));
    uint32_t defender = (Battle_State >> 1) & 1;
    uint32_t substep = step & 0xff;

    switch (substep) {
    case 0:
        CALL(Battle_RememberTargets);
        return NextBattleSubstep();

    case 1:
        /* The Dark Door marks the attacking monster */
        if (CALL(Field_CountActiveBoth, KIND_THE_DARK_DOOR) != 0) {
            uint32_t battle = Battle_State;
            uint32_t place = (battle >> 8) & 7;
            uint32_t side = attacker & 1;
            uint32_t card = *(const volatile uint32_t *)(uintptr_t)(ADDR(Place_Card) + 0x90 * place + 0xd44 * side);
            uint32_t serial = ((((card >> 24) & 0x7f) << 1) + ((card >> 12) & 1)) & 0xff;
            uint32_t mark = (serial << 8) | LINK_MARK;
            uint32_t id = CALL(Card_FromKind, KIND_THE_DARK_DOOR, mark);
            CALL(Player_AddMark, attacker, id, mark);
        }
        return NextBattleSubstep();

    case 2: {
        /* Mirror Wall on the defender's side ties itself to the attacking monster while it works */
        uint32_t other = 1 - attacker;
        uint32_t base = (other & 1) * 0xd44;
        uint32_t place = 5;
        uint32_t offset = 0x2d0;
        do {
            uint32_t id = (uint32_t)*(const volatile uint16_t *)(uintptr_t)(ADDR(Place_Card) + base + offset) & 0xfff;
            uint32_t kind = CALL(Card_Kind, id);
            if ((uint16_t)kind == KIND_MIRROR_WALL) {
                uint32_t state = *(const volatile uint32_t *)(uintptr_t)(ADDR(Place_State) + base + offset);
                uint8_t flags = *(const volatile uint8_t *)(uintptr_t)(ADDR(Place_Flags) + base + offset);
                if ((((uint32_t)(flags >> 1) & ~(state >> 5) & ~(state >> 1)) & 1) != 0) {
                    uint32_t battle = Battle_State;
                    int32_t found = (int32_t)CALL(Place_FindLink, attacker, (battle >> 8) & 7, other, place);
                    if (found < 0) {
                        uint32_t shown = (uint32_t)*(const volatile uint16_t *)(uintptr_t)(ADDR(Place_Card) + base + offset) & 0xfff;
                        CALL(Event_ShowEffect, other, shown, place);
                        uint32_t places = Battle_Places;
                        uint32_t from = (place << 8) | (other & 0xff);
                        uint32_t target = ((places & 7) << 8) | (attacker & 0xff);
                        CALL(Event_AddLink, other, from, target, LINK_WHILE_OUT);
                    }
                }
            }
            offset += 0x90;
            place++;
        } while (offset < 0x5a0);
        return NextBattleSubstep();
    }

    case 3: {
        if (CALL(Battle_CheckTargets, attacker) != 0)
            return 0;
        CALL(Duel_ChangeFlag, DUEL_FLAG_ATTACK_DECLARED, 1);
        /* Fairy Box on the defender's side queues its effect against this attack */
        {
            uint32_t count = CALL(Field_CountActive, defender, KIND_FAIRY_BOX);
            if (count != 0) {
                uint32_t spot = ADDR(SpellPlace_Card) + 0xd44 * (defender & 1);
                uint32_t place;
                for (place = 5; place < 10; place++) {
                    uint32_t id = (uint32_t)*(const volatile uint16_t *)(uintptr_t)spot & 0xfff;
                    uint32_t kind = CALL(Card_Kind, id);
                    if ((uint16_t)kind == KIND_FAIRY_BOX) {
                        uint32_t state = *(const volatile uint32_t *)(uintptr_t)(spot + 0x8c);
                        uint8_t flags = *(const volatile uint8_t *)(uintptr_t)(spot + 6);
                        if ((((uint32_t)(flags >> 1) & ~(state >> 5) & ~(state >> 1)) & 1) != 0) {
                            uint32_t battle = Battle_State;
                            uint32_t card = *(const volatile uint32_t *)(uintptr_t)spot;
                            uint32_t targets = (((battle >> 11) & 7) << 24) | ((defender & 1) << 16)
                                | (((battle >> 8) & 7) << 8) | (attacker & 0xff);
                            uint32_t serial = ((card >> 12) & 1) | (((card >> 24) & 0x7f) << 1);
                            uint32_t desc = (((place & 0x1f) | (defender << 15) | 0x2420) << 16) | (card & 0xfff);
                            CALL(Effect_Queue, desc, serial, targets);
                        }
                    }
                    spot += 0x90;
                }
            }
        }
        {
            uint32_t battle = Battle_State;
            uint32_t targets = (((battle >> 11) & 7) << 24) | ((defender & 1) << 16)
                | (((battle >> 8) & 7) << 8) | (attacker & 0xff);
            uint32_t player = (uint32_t)Duel_Phase & 1;
            CALL(Trigger_Post, player, 0x12, targets);
        }
        return NextBattleSubstep();
    }

    default: {
        uint32_t result = CALL(Battle_CheckTargets, attacker);
        return (result == 0) ? 1 : 0;
    }
    }
}
