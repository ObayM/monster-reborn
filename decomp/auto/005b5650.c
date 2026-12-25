#include "../types/duel.h"

/* one entry of the computer's list of cards it might steal with Graverobber */
typedef struct CpuMainEntry {
    uint16_t kind;                  /* the card */
    uint16_t unused;
    uint32_t check;                 /* called with the pick: can the card be used now */
} CpuMainEntry;

/* would the computer play Graverobber: is one of its listed spells lying in the other
 * player's graveyard, and could it be used right now */
GAME_FN(0x5b5650, CDECLCALL, uint32_t, Cpu_WantsGraverobber, (uint8_t *effect)) {
    uint32_t player = (uint32_t)(effect[2] & 1);

    /* the pick the checks run on: a copy of the effect, its card replaced below */
    uint8_t *pick = (uint8_t *)guest_frame() + 0xc;
    for (uint32_t i = 0; i < 20; i++)
        pick[i] = effect[i];

    if ((player ? Player1_LifePoints : Player_LifePoints) <= 2000u)
        return 0;
    if (Cpu_PlayMain == KIND_GRAVEROBBER)
        return 0;

    CpuMainEntry *entry = (CpuMainEntry *)&Cpu_PlayMain;
    for (;;) {
        uint16_t wanted = entry->kind;
        uint32_t id = CALL(Card_FromKind, (uint32_t)wanted);
        *(uint16_t *)pick = (uint16_t)id;
        uint32_t type = CALL(Card_Type, *(uint32_t *)pick);
        if ((uint16_t)type == TYPE_SPELL) {
            uint32_t kind = CALL(Card_Kind, *(uint32_t *)pick);
            uint32_t opponent = 1u - (uint32_t)(effect[2] & 1);
            int32_t count = (int32_t)CALL(Grave_CountKind, opponent, kind);
            if (count != 0) {
                uint32_t check = entry->check;
                uint32_t usable = CALL_CDECL(check, pick, 0u);
                if (usable != 0) {
                    Cpu_GraverobberPick = *(uint16_t *)pick;
                    return 1;
                }
            }
        }
        entry++;
        if (entry->kind == KIND_GRAVEROBBER)
            break;
    }
    return 0;
}
