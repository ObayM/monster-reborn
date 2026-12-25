#include "../types/game_file.h"
#include "../types/net_peer.h"

/* Reads the whole file, unpacking LZSS and YPK1. */
GAME_FN(0x543290, THISCALL, uint32_t, GameFile_Load, (GameFile *self, uint32_t name)) {
    String mode;
    Packet packed;
    uint8_t lzss[0xd42c];

    CALL(String_Tidy, &mode, 0);
    const uint8_t *text = (const uint8_t *)STR(0x5ec944, "rb");
    uint32_t len = 0;
    while (text[len] != 0)
        len++;
    if ((uint8_t)CALL(String_Reserve, &mode, len, 1) != 0) {
        uint8_t *to = (uint8_t *)mode.text;
        for (uint32_t i = 0; i < len; i++)
            to[i] = text[i];
        mode.length = len;
        ((uint8_t *)mode.text)[len] = 0;
    }

    uint32_t result = CALL(GameFile_Open, self, name, &mode);
    CALL(String_Tidy, &mode, 1);
    if (result != 0)
        return result;

    if (self->in_memory == 0) {
        uint32_t memory = WIN32(GlobalAlloc, 0x10, self->size + 1);
        self->memory = (uint8_t *)memory;
        if (memory == 0) {
            VCALL(self, GAMEFILE_CLOSE);
            return 3;
        }
        ((uint8_t *)memory)[self->size] = 0;
        uint32_t unpacked = self->unpacked_size;
        if (self->size == unpacked) {
            VCALL(self, GAMEFILE_READ, self->memory, unpacked);
        } else {
            packed.vtbl = ADDR(Packet_Vtable);
            packed.owned = 0;
            packed.next = 0;
            packed.prev = 0;
            packed.data = 0;
            packed.size = 0;
            uint32_t data = CALL(Mem_Alloc, unpacked);
            packed.next = &packed;
            packed.prev = &packed;
            packed.data = (uint8_t *)data;
            packed.owned = 1;
            packed.size = unpacked;
            VCALL(self, GAMEFILE_READ, data, self->unpacked_size);
            CALL(Lzss_Decompress, lzss, packed.data, &self->memory, self->size, 0);

            Packet *next = packed.next;
            packed.vtbl = ADDR(Packet_Vtable);
            if (next != 0) {
                if (next == &packed) {
                    CALL(Mem_Free, packed.data);
                } else {
                    next->prev = packed.prev;
                    packed.prev->next = packed.next;
                }
                packed.prev = 0;
                packed.next = 0;
            }
            packed.data = 0;
            packed.size = 0;
            packed.vtbl = ADDR(PacketBase_Vtable);
        }
    }

    if (CALL(GameFile_CloseHandle, self) != 0) {
        VCALL(self, GAMEFILE_CLOSE);
        return 5;
    }

    uint8_t *start = self->memory;
    if (*(uint32_t *)start == 0x314b5059) {
        uint32_t i = 4;
        self->encoded = 1;
        if (self->size > i) {
            do {
                uint8_t *at = self->memory + i;
                uint8_t byte = *at;
                i++;
                *at = (uint8_t)((uint8_t)((byte & 0xf) << 4) + (uint8_t)(byte >> 4)) ^ 0xcc;
            } while (i < self->size);
        }
        start = self->memory + 4;
    } else {
        self->encoded = 0;
    }
    self->data = start;
    return 0;
}
