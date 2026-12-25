#include "../decomp.h"

/* encrypts the save data into a fresh buffer and hands it to this->vtbl[1](store, data, size) */
GAME_FN(0x483150, THISCALL, uint32_t, SaveFile_Write, (uint32_t *self, uint32_t store)) {
    int32_t length = 0x1188;
    volatile uint32_t save_ref[4];   /* a SharedRef to the save data; the serializer may link it into its ring */
    volatile uint32_t packet[6];     /* a Packet; read again after each call, the callees may change it */
    uint32_t size, data, result, object;

    save_ref[1] = ADDR(Save_Data);
    save_ref[0] = ADDR(SharedBytes_Vtable);
    save_ref[3] = 0;
    save_ref[2] = 0;
    object = RunStamp_Instance;
    CALL_THIS(((uint32_t *)*(uint32_t *)object)[0], object, (uint32_t)save_ref, (uint32_t)&length);

    /* round the length up to whole blocks of 8 bytes: 9 bytes per block plus 4 */
    uint32_t rounded = length + 7;
    rounded = rounded + (((int32_t)rounded >> 31) & 7);
    size = (uint32_t)(((int32_t)rounded >> 3) * 9 + 4);

    packet[0] = ADDR(Packet_Vtable);
    packet[5] = (uint32_t)packet;
    packet[4] = (uint32_t)packet;
    data = CALL(Mem_Alloc, size);
    packet[1] = data;
    packet[2] = 1;
    packet[3] = size;

    object = Cipher_Object;
    CALL_THIS(((uint32_t *)*(uint32_t *)object)[0], object, save_ref[1], (uint32_t)length, packet[1]);

    result = CALL_THIS(((uint32_t *)*self)[1], self, store, packet[1], size);

    packet[0] = ADDR(Packet_Vtable);
    if (packet[4] != 0) {
        if (packet[4] == (uint32_t)packet) {
            CALL(Mem_Free, packet[1]);
        } else {
            FIELD(uint32_t, packet[4], 0x14) = packet[5];
            FIELD(uint32_t, packet[5], 0x10) = packet[4];
        }
        packet[5] = 0;
        packet[4] = 0;
    }

    packet[1] = 0;
    packet[3] = 0;
    packet[0] = ADDR(PacketBase_Vtable);
    save_ref[0] = ADDR(SharedBytes_Vtable);
    if (save_ref[2] != 0) {
        if (save_ref[2] == (uint32_t)save_ref) {
            CALL(Mem_Free, save_ref[1]);
        } else {
            FIELD(uint32_t, save_ref[2], 0xc) = save_ref[3];
            FIELD(uint32_t, save_ref[3], 0x8) = save_ref[2];
        }
    }
    return result;
}
