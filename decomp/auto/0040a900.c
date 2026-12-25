#include "../types/anim.h"
#include "../cards.h"
#include "../types/duel_field.h"

typedef struct {
    uint8_t unknown_00[0x08];
    uint16_t coin_place;        /* 0x08 */
    SharedRef ref;              /* 0x0c */
} CoinFrame;

/* tosses three coins for the event being carried out, then polls the coin effects until all have landed */
GAME_FN(0x40a900, CDECLCALL, void, Command_TossThreeCoins, (void)) {
    /* the coin's place and the reference go on the original's stack frame: the effect and the
     * field's vector keep their addresses after this command returns */
    CoinFrame *frame = (CoinFrame *)guest_frame();
    uint32_t guess_zero = (ARG(1) == 0);
    uint32_t heads = ~(Event_Arg2 & 0xffff);

    if (STEP == 0) {
        NEXT_STEP();

        frame->coin_place = (uint16_t)(((ARG(3) & 0x1f) | 0xc000) << 1 | PLAYER);

        uint32_t effect = CALL(Mem_Alloc, 0x134);
        if (effect != 0)
            effect = CALL(CoinEffect_Construct, effect, &frame->coin_place, heads, guess_zero, 3);

        DuelField *screen = DuelField_Instance;
        volatile SharedRef *ref = &frame->ref;
        ref->obj = NULL;
        ref->vtbl = ADDR(EffectRef_Vtable);
        ref->prev = NULL;
        ref->next = NULL;
        CALL_THIS(EffectRef_Vtable[1], ref);
        if (effect != 0) {
            ref->obj = (void *)effect;
            ref->next = (SharedRef *)ref;
            ref->prev = (SharedRef *)ref;
        }
        uint8_t *last = screen->overlays.last;
        CALL(Vector_InsertEffectRef, &screen->overlays, last, ref);
        ref->vtbl = ADDR(EffectRef_Vtable);
        CALL(SharedRef_Release, ref);
    }

    DuelField *screen = DuelField_Instance;
    uint32_t entry = FIELD(uint32_t, screen, 0x132c);    /* overlays.first */
    uint32_t end = FIELD(uint32_t, screen, 0x1330);      /* overlays.last */
    if (entry != end) {
        for (;;) {
            uint32_t effect = GAME_VAR(uint32_t, entry + 4);
            uint32_t busy = VCALL(effect, EFFECT_IS_BUSY);
            if (busy & 0xff)
                return;
            entry += sizeof(SharedRef);
            end = FIELD(uint32_t, screen, 0x1330);
            if (entry == end)
                break;
        }
    }
    END_COMMAND();
}
