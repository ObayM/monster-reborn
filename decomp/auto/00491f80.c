#include "../decomp.h"

/* The whole length in bytes of the stream, rounded up to whole blocks. */
GAME_FN(0x491f80, THISCALL, uint32_t, DShowReader_GetSize, (uint8_t *self)) {
    uint32_t stream = *(uint32_t *)(self - 0x20); /* the multimedia stream, a trailing virtual base */
    if (stream == 0) {
        return 0;
    }

    uint8_t *slot = (uint8_t *)guest_frame() + 4; /* 8-byte buffer at [esp+8]..[esp+15] after sub esp,8; push ebx */
    uint32_t fn = *(uint32_t *)(*(uint32_t *)stream + 0x24);
    int32_t hr = (int32_t)CALL_STD(fn, stream, slot);
    if (hr < 0) {
        return 0;
    }

    uint32_t block_align = *(uint16_t *)(self - 0x2c);
    uint32_t bytes_per_second = (uint32_t)(*(int32_t *)(self - 0x34)) * block_align;
    uint64_t duration = ((uint64_t)*(uint32_t *)(slot + 4) << 32) | (uint64_t)*(uint32_t *)slot;
    int64_t bytes = (int64_t)((uint64_t)bytes_per_second * duration);
    bytes = bytes / 1000;
    bytes = bytes / 1000;
    bytes = bytes / 10;

    uint32_t size = (uint32_t)bytes;
    if (block_align != 0) {
        size = (size + block_align - 1) & ~(block_align - 1);
    }
    return size;
}
