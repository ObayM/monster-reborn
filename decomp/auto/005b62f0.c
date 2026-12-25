#include "../types/duel.h"

/* moves Cpu_SubStep on to the next step. The low byte is xored through a whole-word write, so a step of
 * 0xff wraps to 0x00 without touching the byte above it */
static void Cpu_NextSubStep(void) {
    uint32_t step = Cpu_SubStep;
    uint32_t flip = (uint8_t)(step ^ (uint8_t)(step + 1));
    GAME_VAR(uint16_t, ADDR(Cpu_SubStep)) = (uint16_t)(GAME_VAR(uint16_t, ADDR(Cpu_SubStep)) ^ flip);
}

/* what the computer plays before anything else in its main phase: a fixed list of cards to set up,
 * then Thunder Dragon out of its hand, then monsters that can special summon themselves */
GAME_FN(0x5b62f0, CDECLCALL, uint32_t, Cpu_StepPlayFirst, (void)) {
    uint32_t state = Cpu_SubStep;
    uint32_t player = Duel_Phase & 1u;

    if (state == 0) {
        /* the 8-byte entries of the list between Cpu_PlayFirst and Cpu_PlayMain */
        uint32_t entry = ADDR(Cpu_PlayFirst);
        do {
            if (CALL(Cpu_TryPlay, player, entry) != 0)
                return 0;
            entry += 8;
        } while ((int32_t)entry < ADDR(Cpu_PlayMain));
        Cpu_NextSubStep();
    } else if (state == 1) {
        goto thunder_dragon;
    } else if (state == 2) {
        goto special_summons;
    } else {
        return 1;
    }

thunder_dragon:
    {
        uint32_t id = CALL(Card_FromKind, KIND_THUNDER_DRAGON) & 0xffff;
        if (CALL(Player_CanPayChainEnergy, player, id) == 0)
            goto thunder_dragon_fail;
        if (CALL(Hand_CountKind, player, KIND_THUNDER_DRAGON) == 0)
            goto thunder_dragon_fail;
        if ((int32_t)CALL(Selection_Build, player, KIND_THUNDER_DRAGON, 0) <= 0)
            goto thunder_dragon_fail;
        {
            uint32_t index = CALL(Hand_FindKind, player, KIND_THUNDER_DRAGON);
            uint32_t card, serial, effect;
            Trigger_Count |= 0x80;      /* bit 7: nobody may answer this */
            CALL(Player_PayChainEnergy, player);
            CALL(Hand_Use, player, index);
            card = ((uint32_t *)ADDR(Player_Hand))[index + 0x351 * player];  /* 0x351 words: one player's block */
            serial = ((card >> 24) & 0x7f) * 2 + ((card >> 12) & 1);
            effect = (CALL(Card_FromKind, KIND_THUNDER_DRAGON) & 0xffff) | (player << 31) | 0x4e0000;
            CALL(Effect_QueueAlways, effect, serial);
            GAME_VAR(uint16_t, ADDR(Cpu_SubStep)) &= 0xff00;    /* this step never runs again */
            return 0;
        }
    }
thunder_dragon_fail:
    Cpu_NextSubStep();

special_summons:
    {
        uint32_t base = player * 0xd44;
        uint32_t count = *(uint8_t *)(ADDR(Player_HandCount) + base);
        for (uint32_t i = 0; i < count; i++) {
            uint32_t card_id = ((uint32_t *)(ADDR(Player_Hand) + base))[i] & 0xfff;
            uint32_t kind = CALL(Card_Kind, card_id) & 0xffff;
            int match = 0;
            if (kind <= KIND_THE_FIEND_MEGACYBER) {
                if (kind == KIND_THE_FIEND_MEGACYBER
                    || kind == KIND_LA_JINN_THE_MYSTICAL_GENIE_OF_THE_LAMP
                    || kind == KIND_VALKYRION_THE_MAGNA_WARRIOR)
                    match = 1;
            } else {
                if (kind >= KIND_DARK_NECROFEAR && kind <= KIND_TEMPEST_DRAGON_RULER_OF_STORMS)
                    match = 1;
                else if (kind == KIND_GILASAURUS && CALL(Grave_CountMonsters, 1 - player) == 0)
                    match = 1;
            }
            if (match) {
                uint32_t action = CALL(Summon_CheckSpecial, player, card_id);
                if (action != 0) {
                    uint32_t defense, card, serial, old_serial, old_index, old_place, old_state, picked;
                    /* bit 0x400 clear: defense position, bit 0x800 clear: attack position, both: ask */
                    if ((action & 0x400) == 0)
                        defense = 1;
                    else if ((action & 0x800) == 0)
                        defense = 0;
                    else
                        defense = CALL(Cpu_PickSummonPosition, player, card_id, 1, 0);
                    Menu_Cursor &= 0x00ff;      /* forget how far a previous action had got */
                    Menu_Card = (uint16_t)card_id;
                    card = ((uint32_t *)ADDR(Player_Hand))[i + 0x351 * player];
                    serial = ((card >> 24) & 0x7f) * 2 + ((card >> 12) & 1);
                    old_serial = GAME_VAR(uint8_t, ADDR(Menu_Serial));
                    Menu_Serial ^= (uint16_t)((serial ^ old_serial) & 0xff);
                    old_index = GAME_VAR(uint8_t, ADDR(Menu_Index));
                    Menu_Index ^= (uint16_t)((old_index ^ (i & 0xff)) & 0xff);
                    old_place = Menu_Place;
                    Menu_Place = (uint16_t)(((player | PLACE_HAND << 1) << 8) | (old_place & 0xff));
                    old_state = Menu_State;
                    picked = ((defense != 0) ? 1u : 0u) + 10u;  /* MENU_SUMMON_ITSELF_DEFENSE or MENU_SUMMON_ITSELF */
                    picked &= 0xf;
                    picked <<= 3;
                    picked |= (old_state & 0xff87);
                    picked |= 6;                /* picked, on the table */
                    Menu_State = (uint16_t)picked;
                    return 0;
                }
            }
        }
        Cpu_NextSubStep();
        return 1;
    }
}
