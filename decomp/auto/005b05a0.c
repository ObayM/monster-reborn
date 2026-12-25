#include "../types/duel.h"

/* whether the monster in my_place dares attack the one in opp_place (past 4: the player), some cards aside */
GAME_FN(0x5b05a0, CDECLCALL, uint32_t, Cpu_DaresAttack, (uint32_t me, int32_t my_place, int32_t opp_place, int32_t careful)) {
    uint32_t opp = 1 - me;
    uint32_t oside = (opp & 1) * sizeof(Player);      /* into the opponent's places */
    int no_target = opp_place > 4;
    int32_t v, r;
    uint32_t kind = (uint16_t)CALL(Card_Kind, PLACE_OF(me, my_place)->card.id);

    if (kind > KIND_INSECT_QUEEN) {
        if (kind != KIND_GOBLIN_ELITE_ATTACK_FORCE) goto check_target;
        if (no_target) goto direct;
        {
            uint16_t fl = FIELD(uint16_t, ADDR(Place_Flags) + oside + opp_place * 0x90, 0);
            if (!(fl & 2)) return 0;
            if (!(fl & 1)) {
                v = (int32_t)CALL(Monster_Attack, opp, opp_place);
                if (v < 1900) return 0;
            } else {
                v = (int32_t)CALL(Monster_Defense, opp, opp_place);
                if (v < 2000) return 0;
            }
        }
        goto magicians;
    }

    if (kind == KIND_INSECT_QUEEN || kind == KIND_PANTHER_WARRIOR) {
        goto needs_weaker;
    } else if (kind == KIND_JIRAI_GUMO) {
        int risky;
        if (CALL(Monster_CanHitPlayer, me, my_place) == 0) {
            risky = 1;
        } else {
            v = (int32_t)CALL(Monster_Attack, me, my_place);
            risky = v < (int32_t)PLAYER_OF(opp)->life;
        }
        if (risky && careful != 0 && PLAYER_OF(me)->life > 4000) return 0;
        goto check_target;
    } else {
        goto check_target;
    }

needs_weaker:
    /* only with a weaker monster of its own beside it */
    if (careful != 0) {
        int has_weaker = 0;
        v = (int32_t)CALL(Monster_Attack, me, my_place);
        for (int32_t i = 0; i < 5; i++) {
            if ((PLACE_OF(me, i)->card.id) != 0) {
                if ((int32_t)CALL(Monster_Attack, me, i) < v) has_weaker = 1;
            }
        }
        if (!has_weaker) return 0;
    }

check_target:
    if (no_target) goto direct;

magicians:
    {
        int16_t sid = (int16_t)CALL(Card_Kind, PLACE_OF(opp, opp_place)->card.id);
        if (sid == KIND_MAGICIANS_VALKYRIA && PLACE_OF(opp, opp_place)->face_up) {
            for (int32_t i = 0; i < 5; i++) {
                Place *spot = PLACE_OF(opp, i);
                if (spot->card.id != 0) {
                    if (!spot->face_up) return 0;
                    if ((int16_t)CALL(Card_Kind, spot->card.id) != KIND_MAGICIANS_VALKYRIA) return 0;
                }
            }
        }
    }
    if (CALL(Monster_CanChangePosition, me, my_place) == 0) return 1;
    v = (int32_t)CALL(Monster_Attack, me, my_place) + 1000;
    r = (int32_t)CALL(Cpu_GetBestAttack, opp, opp_place);
    return v > r ? 1 : 0;

direct:
    v = (int32_t)CALL(Monster_Attack, me, my_place);
    if (v >= (int32_t)PLAYER_OF(opp)->life) return 1;
    if (CALL(Monster_CanChangePosition, me, my_place) == 0) return 1;
    v = (int32_t)CALL(Monster_Attack, me, my_place);
    if (v < 300) return 0;
    v = (int32_t)CALL(Monster_Attack, me, my_place) + 1000;
    r = (int32_t)CALL(Cpu_GetBestAttack, opp, (uint32_t)-1);
    return v > r ? 1 : 0;
}
