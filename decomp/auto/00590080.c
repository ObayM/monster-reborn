#include "../decomp.h"

/* dispatches a menu/input action based on a global mode byte; returns a status code (0 / 0x78 / 0x7e / 0x7f) */
typedef struct {
    uint16_t word0; /* 0x00 */
    uint16_t word2; /* 0x02 */
    uint8_t  byte4; /* 0x04 */
} MenuParam_590080;
_Static_assert(offsetof(MenuParam_590080, word2) == 2, "MenuParam_590080");
_Static_assert(offsetof(MenuParam_590080, byte4) == 4, "MenuParam_590080");

GAME_FN(0x590080, CDECLCALL, uint16_t, Run_MonsterReincarnation, (MenuParam_590080 *p)) {
    uint32_t mode;

    if ((GAME_VAR(uint8_t, Duel_Phase) & 0x0e) != 0x0a) {
        if (p->byte4 & 4)
            return 0;
        CALL(Player_AddMark, p->word2 & 1, (uint32_t)p->word0, 3);
        return 0;
    }

    mode = GAME_VAR(uint8_t, Ask_RunStep);
    if (mode == 0x7e) {
        uint32_t u = CALL(Table_GetEntry);
        CALL(Grave_ToHandBy, p, p->word2 & 1, u);
        return 0x78;
    }
    if (mode == 0x7f) {
        uint32_t card = CALL(Card_Kind, (uint32_t)p->word0) & 0xffff;
        CALL(Selection_Open, p->word2 & 1, 6, card, 0);
        return 0x7e;
    }
    if (mode == 0x80) {
        uint32_t id = CALL(Card_Kind, (uint32_t)p->word0);
        uint32_t sel = CALL(Selection_Build, p->word2 & 1, id, 0);
        if (sel == 0)
            return 0;
        if (((((uint32_t)GAME_VAR(uint8_t, Duel_Seats)) >> 1) >> (p->word2 & 1)) & 1) {
            CALL(Cpu_PickCard, p->word2 & 1, (uint32_t)p->word0, 0);
            return 0x7e;
        }
        CALL(Dialog_SetText, 0x4d);
        return 0x7f;
    }
    return 0;
}
