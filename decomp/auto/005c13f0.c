#include "../decomp.h"

/* Scales the new audible volume by the track's table entry and Music_Volume, then sets it on the stream */
GAME_FN(0x5c13f0, CDECLCALL, uint32_t, Music_SetAudibleVolume, (uint32_t *volume_ptr)) {
    uint32_t stream = Music_Stream;
    uint32_t audible = *volume_ptr;
    Music_AudibleVolume = audible;

    if (stream != 0) {
        uint32_t offset = ((uint32_t)Music_Current & 0x0fffffff) << 4;
        uint32_t table_volume = *(const uint32_t *)((const uint8_t *)&Music_TableVolumes + offset);
        uint32_t product1 = table_volume * Music_Volume;
        int32_t scaled = (int32_t)product1 / 127;
        uint32_t product2 = (uint32_t)scaled * audible;
        int32_t level = (int32_t)product2 / 127;

        int32_t value = level;
        uint32_t vtable = *(volatile uint32_t *)stream;
        uint32_t decibels = CALL(Audio_VolumeToDecibels, &value);
        uint32_t this_addr = Music_Stream;
        uint32_t callback = *(volatile uint32_t *)(vtable + 0x34);
        uint32_t result = CALL_THIS(callback, (void *)this_addr, decibels);

        if (result != 0) {
            return 0;
        }
    }
    return 1;
}
