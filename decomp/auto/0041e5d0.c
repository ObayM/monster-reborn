#include "../decomp.h"

/* Updates the four per-slot fields (and calls their vtable setter) for each of the 2 sides, from game state tables at Player_HandCount+ */
GAME_FN(0x41e5d0, THISCALL, void, CardViews_SyncPiles, (uint8_t *self)) {
    uint8_t *s = self + 0x184;
    uint32_t i;
    for (i = 0; i < 2; i++) {
        uint32_t side = i & 1;
        uint32_t off = side * 0xD44;
        uint32_t idx = side * 0x351;
        uint32_t v, a;
        uint32_t *obj;

        /* step 1 */
        a = FIELD(uint16_t, s, 0);
        v = (uint32_t)FIELD(uint16_t, 0, ADDR(Player_HandCount) + off) >> 8;
        FIELD(uint32_t, s, 0x94) = v;
        if ((a & 0x3e) != 0x1a) {
            FIELD(uint16_t, s, 0) = (uint16_t)((((v + 0x3ff) << 6 ^ a) & 0x3fc0) ^ a);
        }
        obj = (uint32_t *)(s - 0x24);
        CALL_THIS(((uint32_t *)*obj)[4], obj, FIELD(uint32_t, 0, ADDR(Player_Deck) + off) & 0xfff);

        /* step 2 */
        a = FIELD(uint16_t, s, 0xc0);
        v = (uint32_t)FIELD(uint16_t, 0, ADDR(Player_GraveCount) + off) >> 8;
        FIELD(uint32_t, s, 0x154) = v;
        if ((a & 0x3e) != 0x1a) {
            FIELD(uint16_t, s, 0xc0) = (uint16_t)((((v + 0x3ff) << 6 ^ a) & 0x3fc0) ^ a);
        }
        v = (uint32_t)FIELD(uint16_t, 0, ADDR(Player_GraveCount) + off) >> 8;
        obj = (uint32_t *)(s + 0x9c);
        CALL_THIS(((uint32_t *)*obj)[4], obj, FIELD(uint32_t, 0, 0xa566b0 + (v + idx) * 4) & 0xfff);

        /* step 3 */
        a = FIELD(uint16_t, s, 0x180);
        v = FIELD(uint8_t, 0, ADDR(Player_GraveCount) + off);
        FIELD(uint32_t, s, 0x214) = v;
        if ((a & 0x3e) != 0x1a) {
            FIELD(uint16_t, s, 0x180) = (uint16_t)((((v + 0x3ff) << 6 ^ a) & 0x3fc0) ^ a);
        }
        v = FIELD(uint8_t, 0, ADDR(Player_GraveCount) + off);
        obj = (uint32_t *)(s + 0x15c);
        CALL_THIS(((uint32_t *)*obj)[4], obj, FIELD(uint32_t, 0, 0xa566ec + (v + idx) * 4) & 0xfff);

        /* step 4 */
        a = FIELD(uint16_t, s, 0x240);
        v = FIELD(uint8_t, 0, ADDR(Player_BanishedCount) + off);
        FIELD(uint32_t, s, 0x2d4) = v;
        if ((a & 0x3e) != 0x1a) {
            FIELD(uint16_t, s, 0x240) = (uint16_t)((((v + 0x3ff) << 6 ^ a) & 0x3fc0) ^ a);
        }
        v = FIELD(uint8_t, 0, ADDR(Player_BanishedCount) + off);
        obj = (uint32_t *)(s + 0x21c);
        CALL_THIS(((uint32_t *)*obj)[4], obj, FIELD(uint32_t, 0, 0xa56868 + (v + idx) * 4) & 0xfff);

        s += 0x460;
    }
}
