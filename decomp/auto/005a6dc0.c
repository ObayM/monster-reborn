#include "../cards.h"

/* Blast Sphere's standby effect: it destroys the monster it is attached to along with itself,
 * and that monster's owner takes its attack as damage. */

/* moves the ending counter on to the next entry of the phase's list */
static void BlastSphere_NextEntry(void)
{
    uint32_t state = Duel_ListState;
    uint32_t next = state & 0xff00u;
    next += 0x100u;
    next ^= state;
    next &= 0x7f00u;
    uint16_t old = GAME_VAR(uint16_t, ADDR(Duel_ListState));
    GAME_VAR(uint16_t, ADDR(Duel_ListState)) = (uint16_t)(old ^ (uint16_t)next);
}

GAME_FN(0x5a6dc0, CDECLCALL, uint32_t, Standby_BlastSphere, (uint32_t player)) {
    if ((Duel_ListState & 0x7f00u) >= 0x500u)
        return 1;

    uint32_t side = 1 - player;
    uint32_t side_offset = SIDE * (side & 1);

    for (;;) {
        uint32_t state = Duel_ListState;
        uint32_t slot = ((state >> 8) & 0x7f) + PLACE_SPELL;
        uint32_t place_offset = side_offset + slot * sizeof(Place);
        uint32_t card = GAME_VAR(uint32_t, ADDR(Place_Card) + place_offset) & 0xfff;

        if (CALL(Place_HasActive, side, slot, KIND_BLAST_SPHERE)) {
            uint32_t attached = CALL(Place_AttachedTo, side, slot) & 0xffff;
            uint32_t target_player = attached & 0xff;
            uint32_t target_place = attached >> 8 & 0xff;

            if (attached != 0xffff && (GAME_VAR(uint8_t, ADDR(Place_Flags) + place_offset) & 0x3c) == 0) {
                uint32_t entry = CALL(Place_FindLink, target_player, target_place, side, slot);
                uint32_t link_offset = 2 * (entry + 0x48 * target_place + 0x6a2 * (target_player & 1));

                if ((GAME_VAR(uint8_t, ADDR(Place_LinkKind) + link_offset) & 0xf) == LINK_EQUIP) {
                    CALL(Event_ShowEffect, side, card, slot);

                    if (CALL(Monster_IgnoresSpells, target_player, target_place) == 0) {
                        uint32_t attack = CALL(Monster_Attack, target_player, target_place);
                        CALL(Place_Destroy, target_player, target_place, (uint32_t)(target_player != side), card);
                        CALL(Player_TakeDamage, 1 - side, attack);
                    } else {
                        CALL(Place_Destroy, side, slot, 0, card);
                    }

                    BlastSphere_NextEntry();
                    return 0;
                }
            }
        }

        BlastSphere_NextEntry();
        if ((Duel_ListState & 0x7f00u) >= 0x500u)
            return 1;
    }
}
