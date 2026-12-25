#include "../types/duel.h"

/* one entry of the fusion tables: the fusion monster and the cards it is made of */
typedef struct FusionPair {
    uint16_t monster;
    uint16_t material1;
    uint16_t material2;
} FusionPair;
_Static_assert(sizeof(FusionPair) == 6, "FusionPair");

typedef struct FusionTriple {
    uint16_t monster;
    uint16_t material1;
    uint16_t material2;
    uint16_t material3;
} FusionTriple;
_Static_assert(sizeof(FusionTriple) == 8, "FusionTriple");

#define IS_SUBSTITUTE(side, material) \
    (CALL(Card_IsFusionSubstitute, CALL(Fusion_MaterialId, side, material) & 0xffff) != 0)

/* is this material a monster on the table whose place can be used again? */
#define FREES_ZONE(side, material) \
    (((material) & 0x4000) != 0 && CALL(Zone_IsUsable, side, (material) & 0xfff) != 0)

/* can this fusion monster be made with what the player has? materials gets where each one lies */
GAME_FN(0x591d10, CDECLCALL, uint32_t, Fusion_CanMake, (uint32_t side, uint32_t card, uint16_t *materials))
{
    if ((uint16_t)CALL(Card_Type, card) >= TYPE_TRAP)
        return 0;
    if ((uint16_t)CALL(Card_Frame, card) != 2)
        return 0;

    uint32_t kind = CALL(Card_Kind, card);
    if ((uint16_t)kind >= KIND_BLUE_EYES_BABY_DRAGON)
        kind += 0xf830;     /* 0x7d0 less, in 16 bits */
    uint16_t monster = (uint16_t)kind;

    if (CALL(Card_IsProhibited, card & 0xffff, 0xffffffff) != 0)
        return 0;

    uint32_t i = 0;
    int found = 0;
    for (const uint16_t *entry = (const uint16_t *)&Fusion_Pairs;;) {
        if (*entry == monster) {
            found = 1;
            break;
        }
        entry += 3;
        i++;
        if ((int32_t)entry >= ADDR(Fusion_Triples))
            break;
    }

    if (found) {
        /* both are read before the first call */
        FusionPair pair = ((const FusionPair *)&Fusion_Pairs)[i];
        uint32_t first = CALL(Fusion_FindMaterial, side, pair.material1, 0xffffffff, 0xffffffff);
        materials[1] = (uint16_t)first;
        uint32_t second = CALL(Fusion_FindMaterial, side, pair.material2, first, 0xffffffff);
        materials[0] = (uint16_t)second;
        if ((uint16_t)second == 0xffff || materials[1] == 0xffff)
            return 0;

        if (IS_SUBSTITUTE(side, second) && IS_SUBSTITUTE(side, materials[1]))
            return 0;
        if ((int32_t)CALL(Field_FindFreeZone, side) >= 0)
            return 1;
        if (FREES_ZONE(side, materials[0]))
            return 1;
        return FREES_ZONE(side, materials[1]);
    } else {
        uint32_t j = 0;
        for (const uint16_t *entry = (const uint16_t *)&Fusion_Triples; *entry != monster;) {
            entry += 4;
            j++;
            if ((int32_t)entry >= ADDR(Ritual_List))
                return 0;
        }

        FusionTriple triple = ((const FusionTriple *)&Fusion_Triples)[j];
        uint32_t first = CALL(Fusion_FindMaterial, side, triple.material1, 0xffffffff, 0xffffffff);
        materials[2] = (uint16_t)first;
        uint32_t second = CALL(Fusion_FindMaterial, side, triple.material2, first, 0xffffffff);
        materials[1] = (uint16_t)second;
        uint32_t third = CALL(Fusion_FindMaterial, side, triple.material3, materials[2], second);
        materials[0] = (uint16_t)third;
        if (materials[0] == 0xffff || materials[1] == 0xffff || materials[2] == 0xffff)
            return 0;

        /* no two of them may both be substitutes */
        if (IS_SUBSTITUTE(side, third) && IS_SUBSTITUTE(side, materials[1]))
            return 0;
        if (IS_SUBSTITUTE(side, materials[0]) && IS_SUBSTITUTE(side, materials[2]))
            return 0;
        if (IS_SUBSTITUTE(side, materials[1]) && IS_SUBSTITUTE(side, materials[2]))
            return 0;
        if ((int32_t)CALL(Field_FindFreeZone, side) >= 0)
            return 1;
        return FREES_ZONE(side, materials[0]) || FREES_ZONE(side, materials[1]) || FREES_ZONE(side, materials[2]);
    }
}
