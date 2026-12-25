#include "../decomp.h"

/* reads from the DirectShow streams and, at end of data, restarts from the beginning when looping */
GAME_FN(0x491d90, THISCALL, uint32_t, DShowReader_Read, (uint32_t self, uint32_t arg1, uint32_t arg2))
{
    uint32_t vtbl;
    uint32_t r;
    uint32_t audio_data;
    uint32_t com;
    uint32_t stream;

    self -= *(uint32_t *)(uintptr_t)(self - 4);

    audio_data = *(uint32_t *)(uintptr_t)(self - 0x10);
    vtbl = *(uint32_t *)(uintptr_t)audio_data;
    CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x0c), vtbl, audio_data, arg2, arg1, 0);

    com = *(uint32_t *)(uintptr_t)(self - 0x18);
    vtbl = *(uint32_t *)(uintptr_t)com;
    r = CALL_STD(*(uint32_t *)(uintptr_t)(vtbl + 0x18), com, 0, 0, 0, 0);

    if (r == 0x40003) {
        if (*(uint8_t *)(uintptr_t)(self - 0x8) != 0) {
            stream = *(uint32_t *)(uintptr_t)(self - 0x20);
            vtbl = *(uint32_t *)(uintptr_t)stream;
            CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x28), vtbl, stream, 0, 0);

            uint32_t vbtable = *(uint32_t *)(uintptr_t)(self - 0x3c);
            uint32_t base = *(uint32_t *)(uintptr_t)(vbtable + 4);
            uint32_t obj = base + self - 0x3c;
            vtbl = *(uint32_t *)(uintptr_t)obj;
            return CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x0c), obj, arg1, arg2);
        }
    } else if ((int32_t)r >= 0) {
        audio_data = *(uint32_t *)(uintptr_t)(self - 0x10);
        vtbl = *(uint32_t *)(uintptr_t)audio_data;
        CALL_THIS(*(uint32_t *)(uintptr_t)(vtbl + 0x10), vtbl, audio_data, 0, 0, &arg1);
        return arg1;
    } else {
        stream = *(uint32_t *)(uintptr_t)(self - 0x20);
        vtbl = *(uint32_t *)(uintptr_t)stream;
        CALL_STD(*(uint32_t *)(uintptr_t)(vtbl + 0x1c), stream, 0);
    }

    return 0;
}
