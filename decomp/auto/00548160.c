#include "../decomp.h"

/* DirectInput enumeration callback, keeps the device GUID. */
GAME_FN(0x548160, STDCALL, uint32_t, PadList_AddDevice, (void *src, uint32_t unused))
{
    uint32_t count = Pad_DeviceCount;

    if ((int32_t)count >= 0x10)
        return 0;

    uint8_t *srcb = (uint8_t *)src + 4;
    uint8_t *dst = (uint8_t *)(Pad_Devices + count * 0x14u);

    *(uint32_t *)(dst + 0x0) = *(uint32_t *)(srcb + 0x0);
    *(uint32_t *)(dst + 0x4) = *(uint32_t *)(srcb + 0x4);
    *(uint32_t *)(dst + 0x8) = *(uint32_t *)(srcb + 0x8);
    *(uint32_t *)(dst + 0xc) = *(uint32_t *)(srcb + 0xc);

    count = Pad_DeviceCount;
    *(uint8_t *)(Pad_Devices + count * 0x14u + 0x10) = 1;

    count = Pad_DeviceCount;
    Pad_DeviceCount = count + 1u;

    (void)unused;
    return 1;
}
