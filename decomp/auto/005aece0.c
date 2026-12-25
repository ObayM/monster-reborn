#include "../decomp.h"

/* only one weaker than the card it's for */
GAME_FN(0x5aece0, CDECLCALL, uint32_t, Cpu_PickTributeFor, (uint32_t param1, uint32_t param2, uint32_t param3, int32_t param4)) {
    uint32_t flag = (param4 == 0) ? 1u : 0u;
    uint32_t uVar1 = CALL(Cpu_PickCheapTribute, param1, param2, flag);
    if (uVar1 != 0xffffffff) {
        return uVar1;
    }

    uint32_t uVar2 = CALL(Cpu_PickTribute, param1, param2, flag);
    if (uVar2 != 0xffffffff) {
        uint32_t lo = uVar2 & 0xff;
        uint32_t hi = (uVar2 >> 8) & 0xff;
        uint32_t iVar2 = CALL(Monster_Attack, lo, hi);
        uint32_t uVar3 = CALL(Card_Attack, param3) & 0xffff;
        if ((int32_t)uVar3 > (int32_t)iVar2) {
            return uVar2;
        }
    }
    return 0xffffffff;
}
