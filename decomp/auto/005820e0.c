#include "../decomp.h"

typedef struct SelectArg SelectArg;
struct SelectArg {
    uint16_t id;     /* 0x00 */
    uint8_t flags;   /* 0x02 */
};
_Static_assert(offsetof(SelectArg, id) == 0 && offsetof(SelectArg, flags) == 2, "SelectArg");

/* checks slot availability, then whether selecting the given card builds more than zero entries */
GAME_FN(0x5820e0, CDECLCALL, uint32_t, CheckSelection_5820e0, (SelectArg *arg)) {
    uint32_t flag = arg->flags & 1;
    if (CALL(Field_CountFreeZones, flag) == 0) return 0;
    flag = arg->flags & 1;
    if (CALL(Player_CanSpecialSummon, flag) == 0) return 0;
    uint32_t id = CALL(Card_Kind, (uint32_t)arg->id);
    flag = arg->flags & 1;
    uint32_t n = CALL(Selection_Build, flag, id, 0);
    return ((int32_t)n > 0) ? 1 : 0;
}
