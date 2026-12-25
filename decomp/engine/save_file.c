/* Loading and saving the save file */
#include "../types/deck_store.h"

GAME_EMPTY_INIT(0x483120, SaveFile_StaticInit)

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

/* Reads a save from a path into Save_Data, returns 0 on success. */
GAME_FN(0x4832c0, THISCALL, uint32_t, SaveFile_Read, (SaveFile *self, uint32_t path, uint32_t arg2)) {
    uint32_t result = VCALL(self, 0x1c, path);
    if (result != 0) {
        return result;
    }
    uint32_t size = 0x1190;
    uint32_t *buffer = (uint32_t *)CALL(Mem_Alloc, 0x1190);
    void *cipher = (void *)Cipher_Object;
    uint32_t *cipher_vtable = FIELD(uint32_t *, cipher, 0);
    uint32_t key = VCALL(self, 0x2c);
    if (CALL_THIS(cipher_vtable[1], cipher, key, size, buffer) == 0) {
        uint32_t *data = buffer;
        void *stamp = (void *)RunStamp_Instance;
        uint32_t stamp_result = VCALL(stamp, 0x4, &data, &size);
        if (stamp_result == 0 || (uint8_t)arg2 == 0) {
            uint32_t *src = data;
            uint32_t *dst = (uint32_t *)&Save_Data;
            for (int i = 0; i < 0x462; i++) {
                dst[i] = src[i];
            }
            CALL(Mem_Free, buffer);
            return result;
        }
    }
    CALL(Mem_Free, buffer);
    return 1;
}

/* Writes to its own path unless the current data came from another file. */
GAME_FN(0x483420, THISCALL, uint32_t, SaveFile_Save, (SaveFile *self)) {
    if (FIELD(uint8_t, self, 0x31) != 0) {
        return 1;
    }
    return CALL(SaveFile_Write, self, (uint32_t)&self->path);
}

/* Loads the save from the file's own path; on success saving there is allowed again. */
GAME_FN(0x483440, THISCALL, uint32_t, SaveFile_Load, (SaveFile *self)) {
    uint32_t result = CALL(SaveFile_Read, self, (uint32_t)&self->path, 1);
    if (result == 0) {
        FIELD(uint8_t, self, 0x31) = 0;
        return 0;
    }
    return 1;
}

/* Loads another file and blocks saving over the usual one. */
GAME_FN(0x483460, THISCALL, uint32_t, SaveFile_LoadFrom, (SaveFile *self, uint32_t path)) {
    uint32_t result = CALL(SaveFile_Read, self, path, 0);
    if (result == 0) {
        FIELD(uint8_t, self, 0x31) = 1;
        return 0;
    }
    return 1;
}

/* Updates the checksum, then saves. */
GAME_FN(0x483490, CDECLCALL, uint32_t, Save_Commit, (void)) {
    CALL(Save_UpdateChecksum);
    return CALL(SaveFile_Save, SaveFile_Instance);
}

/* Reads the save back in, then reinitializes the computer's level from it. */
GAME_FN(0x4834a0, CDECLCALL, uint32_t, Save_Reload, (void)) {
    uint32_t result = CALL(SaveFile_Load, SaveFile_Instance);
    CALL(Level_Init);
    return result;
}

/* True while the loaded data came from another file. */
GAME_FN(0x4834c0, CDECLCALL, uint32_t, Save_IsReadOnly, (void)) {
    return FIELD(uint8_t, SaveFile_Instance, 0x31);
}

GAME_EMPTY_INIT(0x4834d0, SaveFile_StaticInitExit)
