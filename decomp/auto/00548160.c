#include "../decomp.h"

/* one entry of Pad_Devices */
typedef struct PadListEntry {
    uint32_t guid[4];       /* 0x00  the device GUID */
    uint8_t ready;          /* 0x10 */
} PadListEntry;

/* DirectInput enumeration callback: keeps the device GUID. */
GAME_FN(0x548160, STDCALL, uint32_t, PadList_AddDevice, (void *src, uint32_t unused))
{
    uint32_t count = Pad_DeviceCount;

    if ((int32_t)count >= 0x10)
        return 0;

    uint32_t *guid = (uint32_t *)src + 1;
    PadListEntry *entry = (PadListEntry *)(Pad_Devices + count * 0x14u);

    entry->guid[0] = guid[0];
    entry->guid[1] = guid[1];
    entry->guid[2] = guid[2];
    entry->guid[3] = guid[3];

    count = Pad_DeviceCount;
    *(uint8_t *)(Pad_Devices + count * 0x14u + 0x10) = 1;

    count = Pad_DeviceCount;
    Pad_DeviceCount = count + 1u;

    (void)unused;
    return 1;
}
