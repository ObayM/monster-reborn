#include "../decomp.h"

/* releases a refcounted string buffer: decrement refcount byte at [-1], free on 0/0xff */
static void release_497080(uint32_t s)
{
    if (s != 0) {
        uint8_t ref = *(uint8_t *)(s - 1);
        if (ref == 0 || ref == 0xff) {
            CALL(Mem_Free, s - 1);
        } else {
            *(uint8_t *)(s - 1) = (uint8_t)(ref - 1);
        }
    }
}

/* release the temporary interface pointer and destroy the stack helper object */
static void cleanup_497080(uint32_t *local, uint32_t esi)
{
    if (esi != 0) {
        CALL_THIS(((uint32_t *)*(uint32_t *)esi)[6], esi, 1);
    }
    CALL(GameFile_Destruct, (uint32_t)local);
}

/* cleanup, notify the guard object at the incoming arg slot, and yield the result */
static uint32_t abort_497080(uint32_t *local, uint32_t esi, uint32_t *slot1, uint32_t code)
{
    cleanup_497080(local, esi);
    CALL(String_Tidy, (uint32_t)slot1, 1);
    return code;
}

/* sets up a device/surface pair using a refcounted name string, returning 0..4 */
GAME_FN(0x497080, THISCALL, uint32_t, Canvas_LoadIntoDib, (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4))
{
    _Alignas(16) uint32_t local[12];
    uint32_t v10, v14;
    uint32_t obj, vt, esi, r, p, sz, buf;

    (void)arg3;
    (void)arg4;

    CALL(GameFile_Construct, (uint32_t)local);
    CALL(GameFile_LoadInSearchPaths, (uint32_t)local, (uint32_t)STACK_ARGS(uint32_t, 0));

    obj = Surface_DecoderFactory;
    vt = *(uint32_t *)obj;
    esi = CALL_THIS(*(uint32_t *)vt, obj);

    vt = *(uint32_t *)esi;
    r = CALL_THIS(((uint32_t *)vt)[0], esi, (uint32_t)local);
    if (r != 0)
        return abort_497080(local, esi, STACK_ARGS(uint32_t, 0), 1);

    vt = *(uint32_t *)esi;
    r = CALL_THIS(((uint32_t *)vt)[1], esi, (uint32_t)&v14, (uint32_t)&v10);
    if (r != 0)
        return abort_497080(local, esi, STACK_ARGS(uint32_t, 0), 2);

    r = CALL(Canvas_Create, self, v14, v10);
    if (r != 0)
        return abort_497080(local, esi, STACK_ARGS(uint32_t, 0), 3);

    vt = *(uint32_t *)esi;
    p = CALL(Canvas_GetBounds, self);
    sz = (*(uint32_t *)(p + 8)) << 2;
    buf = CALL(Canvas_GetPixels, self);
    r = CALL_THIS(((uint32_t *)vt)[3], esi, buf, sz);
    if (r == 0)
        return abort_497080(local, esi, STACK_ARGS(uint32_t, 0), 0);

    vt = *(uint32_t *)esi;
    r = CALL(Canvas_GetDC, self);
    p = CALL_THIS(((uint32_t *)vt)[2], esi, r);
    if (p != 0) {
        cleanup_497080(local, esi);
        release_497080(arg2);
        return 4;
    }

    CALL(Canvas_ClearAlpha, self);
    cleanup_497080(local, esi);
    release_497080(arg2);
    return 0;
}
