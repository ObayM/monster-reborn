#include "../decomp.h"

/* constructs two sub-objects, installs vtables and initialises both elements' fields */
GAME_FN(0x4404e0, THISCALL, uint8_t *, PositionDialog_Construct, (uint8_t *self, uint32_t param_2, uint32_t param_3, uint32_t param_4)) {
    uint32_t i;
    int32_t n;
    uint32_t a2;

    CALL(Popup_Construct, self);
    CALL(Vector_ConstructWithAlloc, self + 0x34, (uint8_t *)guest_frame() + 0x13);
    CALL(TextStyle_ConstructHolder, self + 0x48);
    CALL(Layout_Construct, self + 0x5c);

    *(uint32_t *)self = ADDR(Dialog_Vtable);
    CALL(Dialog_LoadText, self, param_2, 0);

    CALL(Array_ConstructEach, (uint32_t)(self + 0xe8), 0xb8, 2, AT_PositionDialog_ConstructCard, AT_CardView_Destruct);

    n = *(int32_t *)(self + 0x2c);
    *(uint32_t *)self = ADDR(PositionDialog_Vtable);
    if (n <= 200) n = 200;
    a2 = *(uint32_t *)(self + 0x30) + 100;
    CALL(Dialog_FitSize, self, (uint32_t)n, a2);

    for (i = 0; i < 2; i++) {
        uint8_t *esi = self + 0xe8 + 0xb8 * i;
        uint32_t vtbl = *(uint32_t *)esi;
        uint32_t b;
        uint16_t w;
        uint16_t *wslot;
        uint32_t c;
        uint32_t v;

        CALL_THIS(*(uint32_t *)(vtbl + 0x10), esi, param_3);

        b = (i == 0) ? 1u : (param_4 & 1u);
        w = (uint16_t)(((((b & 1u) << 1) | (i & 1u)) << 14) |
                       (Duel_Seats & 1u) | 0x3eu);

        wslot = (uint16_t *)((uint8_t *)guest_frame() + 0x28);
        *wslot = w;
        CALL(CardView_MoveTo, esi, wslot);
        CALL(CardView_SnapToSpot, esi);

        c = (uint32_t)(*(int32_t *)(self + 0x30) / 2) +
            *(uint32_t *)(self + 0x20) - 50u;
        *(uint32_t *)(esi + 0x3c) = c;
        *(uint8_t *)(esi + 0x22) = 1;
        v = *(uint32_t *)(self + 0x1c) + i * 100u - 50u;
        *(uint32_t *)(esi + 0x38) = v;
        *(uint32_t *)(esi + 0x30) = v;
        *(uint32_t *)(esi + 0x28) = v;
        *(uint32_t *)(esi + 0x2c) = c;
        *(uint32_t *)(esi + 0x34) = c;
        *(uint32_t *)(esi + 0x0c) = 0x701;
        *(uint8_t *)(esi + 0x04) = 0;
    }

    return self;
}
