#include "../decomp.h"

/* dispatches on the low 7 bits of the command state: step 0 queues a fade over the duel field,
 * step 1 queues one effect per letter of the Destiny Board lying set in the spell zone, and the
 * steps after that wait until one of the queued effects reports back through its virtual call */

typedef struct RefNode16 RefNode16;
struct RefNode16 {
    uint32_t vtbl; /* 0x00 */
    uint32_t obj;  /* 0x04 */
    uint32_t next; /* 0x08 */
    uint32_t prev; /* 0x0c */
};
_Static_assert(offsetof(RefNode16, vtbl) == 0 && offsetof(RefNode16, obj) == 4 &&
               offsetof(RefNode16, next) == 8 && offsetof(RefNode16, prev) == 0xc, "RefNode16");

GAME_FN(0x409ab0, CDECLCALL, uint32_t, Command_ShowDestinyBoard, (void)) {
    uint32_t player = (Event_Current & 0xffffu) >> 15;
    uint32_t state = Command_State;
    uint32_t step = state & 0x7fu;

    if (step == 0) {
        uint32_t memory = CALL(Mem_Alloc, 0x10);
        uint32_t fade;
        if (memory != 0) {
            fade = CALL(SceneFade_Construct, (void *)(uintptr_t)memory);
        } else {
            fade = 0;
        }
        uint32_t field = (uint32_t)DuelField_Instance;
        uint8_t *effects = (uint8_t *)(uintptr_t)(field + 0x1328);
        RefNode16 ref;
        CALL(SharedRef_InitEffect, &ref, 0, 0);
        uint32_t vtbl = ref.vtbl;
        uint32_t run = *(uint32_t *)(uintptr_t)(vtbl + 4);
        CALL_THIS(run, &ref);
        if (fade != 0) {
            ref.obj = fade;
            ref.prev = (uint32_t)(uintptr_t)&ref;
            ref.next = (uint32_t)(uintptr_t)&ref;
        }
        uint32_t last = *(uint32_t *)(effects + 8);
        CALL(Vector_InsertEffectRef, effects, last, (uint32_t)(uintptr_t)&ref);
        CALL(SharedRef_DestructEffect, &ref);
        uint32_t old_state = Command_State;
        uint32_t next = old_state ^ (((old_state + 1) ^ old_state) & 0x7fu);
        Command_State = next;
        return next;
    }

    if (step != 1) {
        /* wait for the queued effects; the low byte of the virtual call says one of them is done */
        uint32_t field = (uint32_t)DuelField_Instance;
        uint32_t *end = (uint32_t *)(uintptr_t)(field + 0x1330);
        uint32_t node = *(uint32_t *)(uintptr_t)(field + 0x132c);
        if (node != *end) {
            do {
                uint32_t obj = *(uint32_t *)(uintptr_t)(node + 4);
                uint32_t vtbl = *(uint32_t *)(uintptr_t)obj;
                uint32_t run = *(uint32_t *)(uintptr_t)(vtbl + 4);
                uint32_t done = CALL_THIS(run, (void *)(uintptr_t)obj);
                if ((done & 0xffu) != 0) {
                    return done;
                }
                node += 0x10;
            } while (node != *end);
        }
        uint32_t old_state = Command_State;
        uint32_t next = old_state & ~0x4000u;
        Command_State = next;
        return next;
    }

    {
        /* one letter effect per Destiny Board card found set among the spell cards */
        uint32_t args = ORIG_STACK(uint32_t, 0x8);
        uint16_t low = (uint16_t)(args & 0xffffu);
        uint16_t spot = (uint16_t)((low & 0xffcbu) | 0x000au);
        spot = (uint16_t)((spot & 0xfffeu) | (player & 1u));

        uint32_t spell_cards = ADDR(SpellPlace_Card) + 0xd44u * player;
        for (uint32_t letter = 0; letter < 5; letter++) {
            uint32_t entry = ADDR(DestinyBoard_Cards) + letter * 4u;
            uint32_t found = 0;
            uint32_t zone;
            for (zone = 0; zone < 5; zone++) {
                uint16_t kind = *(uint16_t *)(uintptr_t)entry;
                uint32_t id = CALL(Card_FromKind, kind);
                uint32_t card = *(uint32_t *)(uintptr_t)(spell_cards + zone * 0x90u);
                if ((uint16_t)id == (uint16_t)(card & 0xfffu)) {
                    found = 1;
                    break;
                }
            }
            if (found) {
                uint16_t letter_spot = (uint16_t)(((zone & 0xffu) << 6) | (spot & 0xc03fu));
                uint32_t arg = (args & 0xffff0000u) | (uint32_t)letter_spot;
                uint32_t memory = CALL(Mem_Alloc, 0x130);
                uint32_t effect;
                if (memory != 0) {
                    effect = CALL(BoardEffect_Construct, (void *)(uintptr_t)memory, letter,
                                    (uint32_t *)(uintptr_t)&arg, 1);
                } else {
                    effect = 0;
                }
                uint32_t field = (uint32_t)DuelField_Instance;
                uint8_t *effects = (uint8_t *)(uintptr_t)(field + 0x1328);
                RefNode16 ref;
                ref.vtbl = ADDR(EffectRef_Vtable);
                ref.obj = 0;
                ref.next = 0;
                ref.prev = 0;
                uint32_t run = GAME_VAR(uint32_t, ADDR(EffectRef_Vtable) + 0x4);
                CALL_THIS(run, &ref);
                if (effect != 0) {
                    ref.obj = effect;
                    ref.prev = (uint32_t)(uintptr_t)&ref;
                    ref.next = (uint32_t)(uintptr_t)&ref;
                }
                uint32_t last = *(uint32_t *)(effects + 8);
                CALL(Vector_InsertEffectRef, effects, last, (uint32_t)(uintptr_t)&ref);
                CALL(SharedRef_DestructEffect, &ref);
            }
        }
        uint32_t old_state = Command_State;
        uint32_t next = old_state ^ (((old_state + 1) ^ old_state) & 0x7fu);
        Command_State = next;
        return next;
    }
}
