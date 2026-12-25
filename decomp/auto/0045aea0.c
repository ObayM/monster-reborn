#include "../decomp.h"

/* calls a virtual method (slot 0) on the object returned by SharedRef_GetObject(this+4), passing a copy of a 16-byte refcounted by-value argument plus one more arg; then releases the original argument's refcount */
GAME_FN(0x45aea0, THISCALL, uint32_t, ImageLoader_Load, (uint32_t self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5)) {
    uint32_t src[4];
    uint32_t temp[4];
    uint32_t *obj;
    uint32_t fn;
    uint32_t ret;
    uint8_t *rc;

    src[0] = a1; src[1] = a2; src[2] = a3; src[3] = a4;
    CALL(String_CopyConstruct, (uint32_t)temp, (uint32_t)src);
    obj = (uint32_t *)CALL(SharedRef_GetObject, self + 4);
    fn = *(uint32_t *)obj[0];
    ret = CALL_THIS(fn, (uint32_t)obj, temp[0], temp[1], temp[2], temp[3], a5);
    if (src[1] != 0) {
        rc = (uint8_t *)(src[1] - 1);
        if (*rc != 0 && *rc != 0xff) {
            *rc = (uint8_t)(*rc - 1);
            return ret;
        }
        CALL(Mem_Free, (uint32_t)rc);
    }
    return ret;
}
