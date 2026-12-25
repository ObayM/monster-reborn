#include "../types/cursor.h"

/* DeFusion: the fusion monster returns to the deck, then its material monsters can be special summoned one by one */
GAME_FN(0x5914a0, CDECLCALL, uint16_t, Run_DeFusion, (Effect *effect)) {
    uint32_t target = CALL(Effect_GetTarget, effect, 0);

    if (effect->negated)
        return 0;
    switch (Ask_RunStep) {
    case 0x7c:
        CALL(Trigger_Release);
        return 0;
    case 0x7d: {
        /* ask for the next material; the byte above Ask_RunStep counts the ones summoned so far */
        int32_t materials = (int32_t)CALL(Fusion_CountMaterials, effect->targets[1]);
        uint32_t player = effect->player;
        uint32_t summoned = GAME_VAR(uint16_t, ADDR(Ask_RunStep)) >> 8;
        CALL(Summon_SpecialAsk, player, &SELECTION.cards[summoned], 1, 0x20, 0xe, player);
        uint32_t word = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
        word = ((word & 0xff00) + 0x100) ^ Ask_RunStep;
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = (uint16_t)word;
        return (int32_t)((word & 0xffff) >> 8) < materials ? 0x7d : 0x7c;
    }
    case 0x7e:
        if (Dialog_Answer == 0)
            return 0;
        GAME_VAR(uint16_t, ADDR(Ask_RunStep)) &= 0xff;   /* forget the materials summoned */
        CALL(Trigger_Hold);
        return 0x7d;
    case 0x7f: {
        /* can the materials come back at all? */
        int32_t materials = (int32_t)CALL(Fusion_CountMaterials, effect->targets[1]);
        if (CALL(Player_CanSpecialSummon, effect->player) == 0)
            return 0;
        if ((int32_t)CALL(Field_CountFreeZones, effect->player) < materials)
            return 0;
        if ((int32_t)CALL(Selection_Build, effect->player, KIND_DE_FUSION, effect->targets[1]) != materials)
            return 0;
        if (IS_COMPUTER(effect->player)) {
            Dialog_Answer = 1;
            return 0x7e;
        }
        CALL(Dialog_SetText, STR(0x59,
            "Do you wish to @3Special Summon@0 a @2Fusion material monster@0 to the @2Field@0"));
        CALL(Dialog_SetKind, DIALOG_YES_NO, 0);
        return 0x7e;
    }
    case 0x80: {
        uint32_t player = target & 0xff;
        uint32_t place = (target >> 8) & 0xff;
        if (CALL(Effect_TargetIsThere, effect, 0, 0) == 0)
            return 0;
        if (CALL(Target_DeFusion, effect, target) == 0)
            return 0;
        Card *card = &PLACE_OF(player, place)->card;
        effect->targets[1] = card->id;
        CALL(Place_ReturnToDeckBy, effect, player, place);
        if (effect->player != card->owner)
            return 0;
        return CALL(Card_CanBeRevived, card) ? 0x7f : 0;
    }
    default:
        return 0;
    }
}
