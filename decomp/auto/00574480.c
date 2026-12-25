#include "../decomp.h"

/* checks each entry in a monster slot's list and calls the handler (Place_Destroy) for those that qualify */
static int Match_574480(uint32_t id) {
    switch (id) {
    case 0x29b: case 0x13e:
    case 0x12c: case 0x12d: case 0x12e: case 0x130: case 0x131: case 0x132:
    case 0x133: case 0x134: case 0x135: case 0x137: case 0x13a: case 0x13b: case 0x13c:
    case 0x28b: case 0x28d:
    case 0x141: case 0x142: case 0x143: case 0x144: case 0x145: case 0x146: case 0x147:
    case 0x49e:
    case 0x3c2: case 0x3f4: case 0x3f5: case 0x416: case 0x417: case 0x422:
    case 0x58e: case 0x604: case 0x60e:
        return 1;
    }
    return 0;
}

/* destroys the equips that don't fit any more */
GAME_FN(0x574480, CDECLCALL, uint32_t, Monster_SettleEquips, (uint32_t p1, uint32_t p2)) {
    uint32_t s = p1 & 1;
    uint32_t off = p2 * 0x90 + s * 0xd44;
    int32_t i;
    if ((GAME_VAR(uint8_t, ADDR(Place_Flags) + off) & 2) == 0) {
        return CALL(Monster_DestroyAttached, p1, p2, 0);
    }
    for (i = 0; GAME_VAR(uint16_t, ADDR(Place_LinkCount) + off) != 0; ) {
        uint16_t w = GAME_VAR(uint16_t, ADDR(Place_LinkFrom) + off + i * 2);
        uint32_t bl = w & 0xff;
        uint32_t bh = (w >> 8) & 0xff;
        uint8_t fl = GAME_VAR(uint8_t, ADDR(Place_LinkKind) + off + i * 2);
        uint32_t id = CALL(Card_Kind, GAME_VAR(uint16_t, ADDR(Place_Card) + off) & 0xfff) & 0xffff;
        int goto_58c = 1;
        if (id == 0x547) {
            uint32_t d = GAME_VAR(uint32_t, ADDR(Place_Card) + off);
            uint32_t r = CALL(Card_IsProhibited, d & 0xfff, ((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2);
            if (r == 0) {
                uint8_t a = fl & 0xf;
                goto_58c = 0;
                if (a == 1 || (a > 3 && a <= 5)) {
                    uint32_t d2 = GAME_VAR(uint32_t, ADDR(Place_Card) + off);
                    CALL(Place_Destroy, bl, bh, (uint32_t)(bl != p1), d2 & 0xfff);
                }
            }
        }
        if (goto_58c) {
            if ((fl & 0xf) == 1) {
                uint32_t coff = bh * 0x90 + (bl & 1) * 0xd44;
                uint32_t d = GAME_VAR(uint32_t, ADDR(Place_Card) + coff);
                uint16_t cid = (uint16_t)(d & 0xfff);
                uint32_t id2 = CALL(Card_Kind, (uint32_t)cid) & 0xffff;
                if (Match_574480(id2)) {
                    uint16_t loc[10];
                    uint32_t r;
                    loc[0] = cid;
                    loc[1] = (uint16_t)(((bh & 0x1f) << 1) | (bl & 1));
                    loc[2] = (uint16_t)((((((d >> 12) & 1) + ((d >> 24) & 0x7f) * 2)) << 5) & 0x1fe0);
                    loc[3] = 0;
                    loc[4] = 0; loc[5] = 0; loc[6] = 0; loc[7] = 0; loc[8] = 0; loc[9] = 0;
                    r = CALL(Equip_FitsMonster, (uint32_t)loc, ((p2 & 0xff) << 8) | (p1 & 0xff));
                    if (r == 0) {
                        CALL(Place_Destroy, bl, bh, 0, (uint32_t)cid);
                    }
                }
            }
        }
        i++;
        if (!(i < (int32_t)GAME_VAR(uint16_t, ADDR(Place_LinkCount) + off))) break;
    }
    return 0;
}
