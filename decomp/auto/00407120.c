#include "../decomp.h"

GAME_FN(0x407120, CDECLCALL, uint32_t, Command_ShowCardInfo, (void)) {
    uint32_t id = CALL(Card_FromKind, (uint32_t)Event_Arg1);
    uint32_t obj = DuelField_Instance;
    uint32_t sub = obj + 0x3c;
    uint32_t vtbl = *(uint32_t *)(sub);
    uint32_t fn = *(uint32_t *)(vtbl + 0x24);
    CALL_THIS(fn, (void *)sub, id & 0xffffu);
    uint32_t v = Command_State & ~0x4000u;
    Command_State = v;
    return v;
}
