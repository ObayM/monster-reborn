#include "../types/duel.h"

/* Ask_RunStep and Ask_RunCount as one word, here the count is how many of the three are done */
typedef struct RunState {
    uint16_t step : 8;
    uint16_t count : 8;
} RunState;
#define RUN (*(RunState *)ADDR(Ask_RunStep))

/* brings out Alpha, Beta and Gamma from the graveyard, one after the other */
GAME_FN(0x5877e0, CDECLCALL, uint16_t, Run_Valkyrion, (uint32_t p)) {
    Effect *effect = (Effect *)p;
    uint32_t user = effect->by_other ^ effect->player;

    if (effect->negated)
        return 0;

    uint8_t step = Ask_RunStep;
    if (step == 0x7e) {
        uint32_t released = CALL(Trigger_Release);
        return released & 0xffff0000u;
    }

    if (step != 0x7f) {
        if (step != 0x80)
            return 0;

        uint32_t found = CALL(Field_CountFreeZones, user);
        if ((int32_t)found < 3)
            return found & 0xffff0000u;
        found = CALL(Player_CanSpecialSummon, user);
        if (found == 0)
            return 0;
        found = CALL(Grave_CountKind, user, KIND_ALPHA_THE_MAGNET_WARRIOR);
        if (found == 0)
            return 0;
        found = CALL(Grave_CountKind, user, KIND_BETA_THE_MAGNET_WARRIOR);
        if (found == 0)
            return 0;
        found = CALL(Grave_CountKind, user, KIND_GAMMA_THE_MAGNET_WARRIOR);
        if (found == 0)
            return 0;
        RUN.count = 0;
        RUN.step--;
        CALL(Trigger_Hold);
    }

    uint32_t kind;
    switch (RUN.count) {
    case 0:
        kind = KIND_ALPHA_THE_MAGNET_WARRIOR;
        break;
    case 1:
        kind = KIND_BETA_THE_MAGNET_WARRIOR;
        break;
    case 2:
        kind = KIND_GAMMA_THE_MAGNET_WARRIOR;
        break;
    default:
        kind = p;
    }

    uint32_t card = CALL(Card_FromKind, kind);
    uint32_t found = CALL(Grave_GetCard, user, card, &p);     /* the argument's slot gets the card */
    if (found != 0)
        CALL(Summon_SpecialAsk, user, &p, 1, 0x20, 0xe, user);

    /* count one up, as a write of the whole word */
    uint16_t word = GAME_VAR(uint16_t, ADDR(Ask_RunStep));
    uint32_t next = ((word & 0xff00u) + 0x100u) ^ (word & 0xffu);
    GAME_VAR(uint16_t, ADDR(Ask_RunStep)) = next;
    return (next & 0xff00u) < 0x300u ? 0x7f : 0x7e;
}
