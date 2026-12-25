/* Which keys and buttons belong to an action */
#include "../types/keys.h"

/* constructor: sets up an array of 0x10 elements of size 0x58, installs vtable, runs two init helpers */
GAME_FN(0x566270, THISCALL, uint32_t, KeyBindings_Construct, (uint32_t self)) {
    CALL(Array_ConstructEach, self + 0x48, 0x10, 0x58, AT_Vector_Construct, AT_Vector_FreeEntries);
    FIELD(uint32_t, self, 0) = (ADDR(Timer_Vtable) + 0x4);
    CALL(KeyBindings_ClearDevices, self);
    CALL(KeyBindings_Clear, self);
    FIELD(uint8_t, self, 0x5c8) = 0;
    return self;
}

GAME_DELETE(0x5662e0, KeyBindings_Delete, KeyBindings_Destruct)

GAME_FN(0x566300, THISCALL, uint32_t, KeyBindings_Destruct, (void *self)) {
    FIELD(uint32_t, self, 0) = (ADDR(Timer_Vtable) + 0x4);
    return CALL(Array_DestructEach, (char *)self + 0x48, 0x10, 0x58, AT_Vector_FreeEntries);
}

/* the list of input devices at the front of a KeyBindings object: count at 0x4, entries from 0x8 */
typedef struct PtrArray PtrArray;

struct PtrArray {
    uint32_t unk0;      /* 0x00 */
    int32_t count;      /* 0x04 */
    uint32_t items[];   /* 0x08 */
};
_Static_assert(offsetof(PtrArray, count) == 4 && offsetof(PtrArray, items) == 8, "PtrArray");

/* forgets which devices are registered */
GAME_FN(0x566320, THISCALL, void, KeyBindings_ClearDevices, (PtrArray *self)) {
    self->count = 0;
}

/* The keyboard or a game pad. */
GAME_FN(0x566330, THISCALL, void, KeyBindings_AddDevice, (PtrArray *self, uint32_t device)) {
    /* the store may land on count itself, which is then read again */
    self->items[self->count] = device;
    self->count = self->count + 1;
}

/* returns the device registered at index */
GAME_FN(0x566350, THISCALL, uint32_t, KeyBindings_GetDevice, (PtrArray *self, int32_t index)) {
    return self->items[index];
}

/* Reads all devices and listens to them again. */
GAME_FN(0x566360, THISCALL, void, KeyBindings_Update, (GameKeys *self)) {
    self->disabled = 0;
    PtrArray *devices = (PtrArray *)self;
    for (int32_t i = 0; i < devices->count; i++) {
        void *device = (void *)devices->items[i];
        VCALL(device, 0x04);
    }
}

/* clears 0x58 vectors of 8-byte entries (byte flag, pointer): releases each flagged entry, then resets end = begin */
GAME_FN(0x566390, THISCALL, void, KeyBindings_Clear, (uint32_t self)) {
    typedef struct KeyBinding { uint8_t used; uint8_t unknown_01[3]; uint32_t handler; } KeyBinding;
    uint8_t *base = (uint8_t *)(uintptr_t)self;

    for (int32_t i = 0; i < 0x58; i++) {
        KeyBinding *begin = FIELD(KeyBinding *, base, 0x4c + i * 0x10);
        KeyBinding *end = FIELD(KeyBinding *, base, 0x50 + i * 0x10);
        for (KeyBinding *entry = begin; entry != end; entry++) {
            if (entry->used != 0)
                CALL(Mem_Free, entry->handler);
        }
        FIELD(uint32_t, base, 0x50 + i * 0x10) = (uint32_t)(uintptr_t)begin;
    }
}

/* one stored binding: a flag byte, then a pointer to the (device, key) pair */
typedef struct KeyEntry KeyEntry;

struct KeyEntry {
    uint8_t flag;   /* 0x00 */
    uint8_t pad[3]; /* 0x01 */
    void *value;    /* 0x04 */
};

/* a (device, key) pair on the heap */
typedef struct KeyPair KeyPair;

struct KeyPair {
    void *device;   /* 0x00 */
    uint32_t key;   /* 0x04 */
};

/* One more key of a device for this action. */
GAME_FN(0x566420, THISCALL, uint32_t, KeyBindings_Add, (GameKeys *self, uint32_t index, uint32_t device, uint32_t key)) {
    KeyPair *pair = (KeyPair *)CALL(Mem_Alloc, sizeof(KeyPair));
    pair->device = (void *)device;
    pair->key = key;
    return CALL_FAST(AT_KeyBindings_Append, &self->unknown_04[0x44 + index * 0x10], key, pair);
}

/* one of the keys set for this action is down */
GAME_FN(0x566450, THISCALL, uint8_t, Keys_IsHeld, (GameKeys *keys, int32_t idx)) {
    if (keys->disabled == 0) {
        uint32_t entry = FIELD(uint32_t, keys, idx * 0x10 + 0x4c);
        uint8_t *list_end = (uint8_t *)keys + (idx + 5) * 0x10;
        if (entry != FIELD(uint32_t, list_end, 0)) {
            do {
                uint32_t handler = FIELD(uint32_t, entry, 4);
                uint32_t obj = FIELD(uint32_t, handler, 0);
                uint32_t arg = FIELD(uint32_t, handler, 4);
                uint32_t vtable = FIELD(uint32_t, obj, 0);
                uint32_t held = CALL_THIS(FIELD(uint32_t, vtable, 8), obj, arg);
                if ((held & 0xff) != 0)
                    return 1;
                entry += 8;
            } while (entry != FIELD(uint32_t, list_end, 0));
        }
    }
    return 0;
}

/* one of the keys set for this action went down */
GAME_FN(0x5664a0, THISCALL, uint8_t, Keys_IsPressed, (GameKeys *self, int32_t idx)) {
    if (self->disabled != 0)
        return 0;
    uint32_t *entry = (uint32_t *)FIELD(uint32_t, self, idx * 0x10 + 0x4c);
    while (entry != (uint32_t *)FIELD(uint32_t, self, idx * 0x10 + 0x50)) {
        uint32_t *pair = (uint32_t *)entry[1];
        uint32_t device = pair[0];
        uint32_t key = pair[1];
        if ((VCALL(device, 0xc, key) & 0xff) != 0)
            return 1;
        entry += 2;
    }
    return 0;
}

/* stops reacting to keys until the next update */
GAME_FN(0x5664f0, THISCALL, void, KeyBindings_IgnoreUntilUpdate, (GameKeys *self)) {
    self->disabled = 1;
}

/* hands a pair to one action's list; frees it again if the insert did not take ownership */
GAME_FN(0x566500, THISCALL, void, KeyBindings_Append, (void *self, int pair)) {
    Vector *list = (Vector *)self;
    KeyEntry entry;
    entry.flag = (pair != 0);
    entry.value = (void *)pair;
    CALL(Vector_InsertOwned, list, list->last, 1, &entry);
    if (entry.flag != 0) {
        CALL(Mem_Free, entry.value);
    }
}

GAME_EMPTY_INIT(0x566570, KeyBindings_StaticInit)
GAME_EMPTY_INIT(0x5665a0, KeyBindings_StaticInit2)
