#include "../decomp.h"

/* allocates a 0x24-byte object, and on the first call also (re)creates a shared global helper object */
GAME_FN(0x48fb00, CDECLCALL, uint32_t, StreamBuffer_Create, (uint32_t param_1, uint32_t param_2)) {
    uint32_t *obj = (uint32_t *)CALL(Mem_Alloc, 0x24);
    if (obj == NULL) {
        return 0;
    }
    obj[1] = param_1;
    obj[2] = 0;
    obj[3] = param_2;
    obj[0] = ADDR(StreamBuffer_Vtable);

    uint32_t old = DirectSound_Users;
    DirectSound_Users = old + 1;
    if (old == 0) {
        uint8_t flag = DirectSound_Owned;
        DirectSound_Owned = 0;
        if (flag != 0) {
            uint32_t *prev = GAME_VAR(uint32_t *, ADDR(DirectSound_Object));
            GAME_VAR(uint32_t *, ADDR(DirectSound_Object)) = NULL;
            if (prev != NULL) {
                uint32_t *vt = (uint32_t *)*prev;
                CALL_THIS(vt[1], prev, 1);
            }
        } else {
            DirectSound_Object = 0;
        }
        uint32_t mem = CALL(Mem_Alloc, 0x18);
        uint32_t res;
        if (mem != 0) {
            res = CALL(DirectSound_Construct, mem);
        } else {
            res = 0;
        }
        DirectSound_Object = res;
        DirectSound_Owned = 1;
    }
    obj[4] = 0;
    obj[5] = 0;
    obj[6] = 0;
    obj[7] = 0;
    return (uint32_t)obj;
}
