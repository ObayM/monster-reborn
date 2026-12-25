#include "../types/registry.h"

/* closes the registry keys, destroys the list of them and releases the string at the start of the object */
GAME_FN(0x481ef0, THISCALL, void, Registry_Close, (Registry *self)) {
    for (uint8_t *at = self->keys.first; at != self->keys.last; at += sizeof(SharedRef)) {
        RegKey *key = (RegKey *)((SharedRef *)at)->obj;
        WIN32(RegCloseKey, key->hkey);
    }

    uint8_t *last = self->keys.last;
    uint8_t *first = self->keys.first;
    for (uint8_t *at = first; at != last; at += sizeof(SharedRef)) VCALL(at, 0, 0);
    self->keys.last = first;
    for (uint8_t *at = self->keys.first; at != first; at += sizeof(SharedRef)) VCALL(at, 0, 0);
    CALL(Mem_Free, *(uint32_t *)&self->keys.first);
    self->keys.first = 0;
    self->keys.last = 0;
    self->keys.end = 0;

    String *name = (String *)self;
    uint8_t *text = (uint8_t *)name->text;
    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) CALL(Mem_Free, text - 1);
        else text[-1] = (uint8_t)(users - 1);
    }
    String_Reset(name);
}
