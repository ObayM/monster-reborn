/* Registry keys */
#include "../types/registry.h"

/* returns the game global stored at Registry_Instance */
GAME_FN(0x470e30, CDECLCALL, uint32_t, Registry_Get, (void)) {
    return (uint32_t)Registry_Instance;
}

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

/* creates an HKLM registry key from string-derived subkey components, releasing refcounted temp buffers */
static void Release(uint32_t text) {
    uint8_t *users = (uint8_t *)text - 1;
    uint8_t count = *users;
    if (count == 0 || count == 0xff) CALL(Mem_Free, (uint32_t)users);
    else *users = (uint8_t)(count - 1);
}

static void CopyBytes(uint8_t *dst, const uint8_t *src, uint32_t n) {
    while (n != 0) {
        *dst++ = *src++;
        n--;
    }
}

/* appends a separator and the suffix to the path, creates that key under HKLM and writes its handle out */
GAME_FN(0x481ff0, THISCALL, int32_t, Registry_CreateKey,
        (String *path, uint32_t a, uint32_t suffix, uint32_t suffix_len, uint32_t b, uint32_t out_key)) {
    uint8_t *fr = (uint8_t *)guest_frame();
    String *subkey = (String *)(fr + 0x1c);
    uint8_t alloc = path->alloc;
    uint32_t status;

    /* SECURITY_ATTRIBUTES: length, descriptor, inherit */
    *(uint32_t *)(fr + 0x10) = 0xc;
    *(uint32_t *)(fr + 0x14) = 0;
    *(uint32_t *)(fr + 0x18) = 1;
    subkey->alloc = alloc;

    CALL(String_Tidy, subkey, 0);
    CALL(String_AssignSub, subkey, path, 0, String_NoPosition);

    if (*(suffix != 0 ? (const uint8_t *)suffix : (const uint8_t *)ADDR(String_Empty)) != 0) {
        const uint8_t *lit = (const uint8_t *)ADDR(Path_Backslash);
        uint32_t len = 0;
        while (lit[len] != 0) len++;

        {
            uint32_t cap = String_NoPosition;
            uint32_t cur = subkey->length;
            if ((uint32_t)(cap - cur) <= len) {
                CALL(String_ThrowLengthError);
            }
        }
        if (len != 0) {
            uint32_t cur = subkey->length;
            uint32_t newlen = cur + len;
            if ((CALL(String_Reserve, subkey, newlen, 0) & 0xff) != 0) {
                uint32_t cur2 = subkey->length;
                uint8_t *data = (uint8_t *)subkey->text;
                CopyBytes(data + cur2, lit, len);
                data = (uint8_t *)subkey->text;
                subkey->length = newlen;
                data[newlen] = 0;
            }
        }

        {
            uint32_t dat = String_NoPosition;
            uint32_t cnt = dat;
            if (suffix_len < dat) cnt = suffix_len;
            {
                uint32_t cur = subkey->length;
                if ((uint32_t)(dat - cur) <= cnt) {
                    CALL(String_ThrowLengthError);
                }
            }
            if (cnt != 0) {
                uint32_t cur = subkey->length;
                uint32_t newlen = cur + cnt;
                if ((CALL(String_Reserve, subkey, newlen, 0) & 0xff) != 0) {
                    uint32_t cur2 = subkey->length;
                    uint8_t *data = (uint8_t *)subkey->text;
                    const uint8_t *src = (suffix != 0) ? (const uint8_t *)suffix : (const uint8_t *)ADDR(String_Empty);
                    CopyBytes(data + cur2, src, cnt);
                    CALL(String_SetLength, subkey, newlen);
                }
            }
        }
    }

    {
        uint32_t text = (uint32_t)subkey->text;
        uint32_t name = (text != 0) ? text : ADDR(String_Empty);
        status = WIN32(RegCreateKeyExA,
                          0x80000002u, name, 0, 0, 0, 0xf003f,
                          (uint32_t)(fr + 0x10), out_key, (uint32_t)(fr + 0x0c));
    }

    {
        uint32_t text = (uint32_t)subkey->text;
        if (text != 0) Release(text);
    }
    String_Reset(subkey);

    if (suffix != 0) Release(suffix);

    return (int32_t)status;
}

/* looks up an entry by length-prefixed string key in the registry's list, releasing the refcounted key string on exit */
GAME_FN(0x4821e0, THISCALL, uint32_t, Registry_FindKey,
        (Registry *self, uint32_t unused_a, uint8_t *key, uint32_t key_len, uint32_t unused_b)) {
    SharedRef *it = (SharedRef *)self->keys.first;
    SharedRef *end = (SharedRef *)self->keys.last;
    uint32_t result = 0;

    while (it != end) {
        RegKey *entry = (RegKey *)it->obj;
        const uint8_t *s = key ? key : (const uint8_t *)ADDR(String_Empty);
        uint32_t len = entry->name.length;
        const uint8_t *data = (const uint8_t *)entry->name.text;
        uint32_t n = key_len;
        int32_t cmp = 0;
        if (len < n) n = len;
        while (n != 0) {
            uint8_t a = *data, b = *s;
            if (a != b) {
                cmp = (a < b) ? -1 : 1;
                break;
            }
            data++; s++; n--;
        }
        if (cmp == 0 && len >= key_len && len == key_len) {
            result = entry->hkey;
            break;
        }
        it++;
    }

    Text_Release(key);
    return result;
}

/* makes a RegKey (its name assigned from the caller's stack arguments, its handle from the last
 * argument), wraps it in a temporary owning ref, pushes a copy of the ref onto registry->keys,
 * then releases the temporary and the name string's refcount */
GAME_FN(0x4822c0, THISCALL, void, Registry_AddKey,
    (uint32_t registry, uint32_t unused1, uint32_t str, uint32_t unused2, uint32_t unused3, uint32_t hkey)) {
    uint32_t ref[4];        /* a temporary SharedRef to the new key, as a circular list of one */
    uint32_t copy[4];       /* the copy of it that is handed to the vector */
    uint32_t key;
    uint32_t refAddr = (uint32_t)(uintptr_t)ref;
    uint32_t copyAddr;

    key = CALL(Mem_Alloc, sizeof(RegKey));
    if (key != 0) {
        FIELD(uint8_t, key, 4) = (uint8_t)hkey;
        CALL(String_Tidy, key + 4, 0);
    }

    ref[0] = ADDR(RegKeyRef_Vtable);
    ref[1] = key;
    ref[2] = refAddr;
    ref[3] = refAddr;

    CALL(String_AssignSub, key + 4, (uint32_t)(uintptr_t)STACK_ARGS(uint32_t, 0), 0, String_NoPosition);

    FIELD(uint32_t, ref[1], 0) = hkey;

    copy[0] = ADDR(RegKeyRef_Vtable);
    copyAddr = (uint32_t)(uintptr_t)copy;
    if (ref[2] != 0) {
        copy[2] = refAddr;
        copy[3] = ref[3];
        FIELD(uint32_t, ref[3], 8) = copyAddr;
        ref[3] = copyAddr;
    } else {
        copy[2] = 0;
        copy[3] = 0;
    }
    copy[1] = ref[1];
    CALL(Vector_PushKeyRef, registry + 0x10, copy[0], copy[1], copy[2], copy[3]);

    ref[0] = ADDR(RegKeyRef_Vtable);
    if (ref[2] != 0) {
        if (ref[2] == refAddr) {
            uint32_t dead = ref[1];
            if (dead != 0) {
                CALL(String_Tidy, dead + 4, 1);
                CALL(Mem_Free, dead);
            }
        } else {
            FIELD(uint32_t, ref[2], 0xc) = ref[3];
            FIELD(uint32_t, ref[3], 8) = ref[2];
        }
        ref[3] = 0;
        ref[2] = 0;
    }
    ref[1] = 0;
    ref[0] = ADDR(BaseRef_Vtable);

    if (str != 0) {
        uint8_t users = FIELD(uint8_t, str, -1);
        if (users != 0 && users != 0xff) {
            FIELD(uint8_t, str, -1) = (uint8_t)(users - 1);
            return;
        }
        CALL(Mem_Free, str - 1);
    }
}

typedef struct DStr {
    uint32_t alloc;
    uint32_t text;
    uint32_t length;
    uint32_t room;
} DStr;

static void DStr_Release(uint32_t text) {
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
}

/* finds a key by name and creates it when it is not there yet */
GAME_FN(0x482440, THISCALL, uint32_t, Registry_OpenKey, (uint32_t self, uint32_t key_alloc, uint32_t key_text, uint32_t key_length, uint32_t key_room, int32_t *out)) {
    DStr key_arg, name, copy, added;
    uint32_t hkey, created;

    key_arg.alloc = key_alloc;
    key_arg.text = key_text;
    key_arg.length = key_length;
    key_arg.room = key_room;

    name.alloc = key_alloc & 0xff;
    name.text = 0;
    name.length = 0;
    name.room = 0;
    CALL(String_AssignSub, &name, (uint32_t)&key_arg, 0, String_NoPosition);
    hkey = CALL(Registry_FindKey, self, name.alloc, name.text, name.length, name.room);
    *out = (int32_t)hkey;
    if (hkey == 0) {
        CALL(String_CopyConstruct, &copy, (uint32_t)&key_arg);
        created = CALL(Registry_CreateKey, self, copy.alloc, copy.text, copy.length, copy.room, (uint32_t)out);
        if (created != 0) {
            DStr_Release(key_arg.text);
            return created;
        }
        {
            uint32_t new_key = (uint32_t)*out;
            CALL(String_CopyConstruct, &added, (uint32_t)&key_arg);
            CALL(Registry_AddKey, self, added.alloc, added.text, added.length, added.room, new_key);
        }
    }
    DStr_Release(key_arg.text);
    return 0;
}

/* lets go of a string's text */
static void ReleaseStringRef(uint32_t text) {
    if (text != 0) {
        uint8_t users = *(uint8_t *)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(text - 1) = (uint8_t)(users - 1);
        }
    }
}

/* opens the key named by the first string, writes the third string into the value named by the second, then lets go of all three strings */
GAME_FN(0x482540, THISCALL, uint32_t, Registry_SetString, (
    Registry *self,
    uint32_t pathAlloc, uint32_t pathText, uint32_t pathLength, uint32_t pathRoom,
    uint32_t nameAlloc, uint32_t nameText, uint32_t nameLength, uint32_t nameRoom,
    uint32_t dataAlloc, uint32_t dataText, uint32_t dataLength, uint32_t dataRoom)) {

    String *path = STACK_ARGS(String, 0);
    uint32_t copy[4];
    uint32_t hkey = (uint32_t)(uintptr_t)copy;

    CALL(String_CopyConstruct, copy, path);
    CALL(Registry_OpenKey, self, copy[0], copy[1], copy[2], copy[3], &hkey);

    uint32_t name = nameText;
    uint32_t data = dataText;

    uint32_t status = WIN32(RegSetValueExA,
        hkey, name ? name : ADDR(String_Empty), 0, 1,
        data ? data : ADDR(String_Empty), dataLength);

    ReleaseStringRef(pathText);

    path->text = NULL;
    path->length = 0;
    path->room = 0;

    ReleaseStringRef(name);
    ReleaseStringRef(data);

    return status;
}

static void ReleaseText(uint32_t text)
{
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;

        if (count == 0 || count == 0xff) {
            (void)CALL(Mem_Free, text - 1);
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
}

/* writes a binary registry value under a key opened or created from a by-value key name string */
GAME_FN(0x482650, THISCALL, uint32_t, Registry_SetBinary,
        (uint32_t self, uint32_t key_alloc, uint32_t key_text, uint32_t key_length, uint32_t key_room,
         uint32_t name_alloc, uint32_t name_text, uint32_t name_length, uint32_t name_room,
         uint32_t data, uint32_t size))
{
    uint32_t *key = STACK_ARGS(uint32_t, 0);
    uint32_t key_copy[4];
    uint32_t hkey;
    uint32_t value_name;
    uint32_t status;

    hkey = (uint32_t)(uintptr_t)key_copy;
    (void)CALL(String_CopyConstruct, key_copy, key);
    (void)CALL(Registry_OpenKey, self, key_copy[0], key_copy[1], key_copy[2], key_copy[3], &hkey);

    uint32_t value_name_text = name_text;
    value_name = (value_name_text != 0) ? value_name_text : ADDR(String_Empty);

    status = WIN32(RegSetValueExA, hkey, value_name, 0, 3, data, size);

    ReleaseText(key_text);
    key[1] = key[2] = key[3] = 0;

    ReleaseText(value_name_text);

    return status;
}

/* lets go of one refcounted text handle: the last user frees the memory */
static void ReleaseTextHandle(uint32_t text)
{
    if (text != 0) {
        uint8_t *users = (uint8_t *)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, (uint32_t)(text - 1));
        } else {
            *users = (uint8_t)(count - 1);
        }
    }
}

/* opens or creates the registry key named by the string in the stack arguments and writes one DWORD value under it */
GAME_FN(0x482730, THISCALL, int32_t, Registry_SetDword,
        (Registry *self, uint32_t key_alloc, char *key_text, uint32_t key_length, uint32_t key_room,
         uint32_t name_alloc, char *name_text, uint32_t name_length, uint32_t name_room, void *data))
{
    uint32_t *key = STACK_ARGS(uint32_t, 0);
    uint32_t key_copy[4];
    uint32_t hkey = (uint32_t)(uintptr_t)key_copy;

    CALL(String_CopyConstruct, key_copy, key);
    CALL(Registry_OpenKey, self, key_copy[0], key_copy[1], key_copy[2], key_copy[3], &hkey);

    int32_t status = (int32_t)WIN32(RegSetValueExA, hkey,
                                    name_text ? name_text : (char *)ADDR(String_Empty), 0, 4, data, 4);

    ReleaseTextHandle((uint32_t)key_text);
    key[1] = key[2] = key[3] = 0;
    ReleaseTextHandle((uint32_t)name_text);

    return status;
}

/* reads a registry string value into a fresh buffer and copies it into a string object */
GAME_FN(0x482810, THISCALL, uint32_t, Registry_QueryString,
        (uint32_t self, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4,
         uint32_t arg5, const char *valueName, uint32_t arg7, uint32_t arg8,
         String *outStr, uint32_t cbData))
{
    uint32_t type = 3;
    uint32_t keyPath[4];
    uint32_t keyCopy[4];
    uint32_t result;

    keyPath[0] = arg1;
    keyPath[1] = arg2;
    keyPath[2] = arg3;
    keyPath[3] = arg4;

    uint8_t *data = (uint8_t *)CALL(Mem_Alloc, cbData);
    *data = 0;

    CALL(String_CopyConstruct, keyCopy, keyPath);
    uint32_t hkey;
    CALL(Registry_OpenKey, self, keyCopy[0], keyCopy[1], keyCopy[2], keyCopy[3], &hkey);

    const char *name = valueName ? valueName : (const char *)ADDR(String_Empty);
    result = WIN32(RegQueryValueExA, hkey, name, 0, &type, data, &cbData);

    if (result == 0) {
        uint32_t len = 0;
        while (data[len] != 0) len++;
        if ((uint8_t)CALL(String_Reserve, outStr, len, 1) != 0) {
            uint8_t *dst = (uint8_t *)outStr->text;
            for (uint32_t i = 0; i < len; i++) dst[i] = data[i];
            outStr->length = len;
            outStr->text[len] = 0;
        }
    }

    if (data != 0) CALL(Mem_Free, data);

    String_Free((String *)keyPath);
    Text_Release((void *)valueName);

    return result;
}

/* opens the key named by the first string, reads the value named by the second, and releases both strings */
GAME_FN(0x482980, THISCALL, uint32_t, Registry_QueryBinary,
        (Registry *self, uint32_t pathAlloc, uint32_t pathText, uint32_t pathLength, uint32_t pathRoom,
         uint32_t nameAlloc, uint32_t nameText, uint32_t nameLength, uint32_t nameRoom,
         uint32_t data, uint32_t size))
{
    uint32_t copy[4];
    uint32_t hkey;
    uint32_t type = 3; /* REG_BINARY */
    uint32_t name = nameText ? nameText : ADDR(String_Empty);

    CALL(String_CopyConstruct, copy, STACK_ARGS(String, 0));
    CALL(Registry_OpenKey, self, copy[0], copy[1], copy[2], copy[3], &hkey);
    uint32_t status = WIN32(RegQueryValueExA, hkey, name, 0, &type, data, &size);

    Text_Release((void *)(uintptr_t)pathText);
    Text_Release((void *)(uintptr_t)nameText);
    return status;
}

/* decrements the reference count stored just before a refcounted buffer, freeing it at zero */
static void Ref_DecRef(uint32_t text)
{
    volatile uint8_t *users;
    uint8_t count;

    if (text == 0) return;
    users = (volatile uint8_t *)(text - 1);
    count = *users;
    if (count == 0 || count == 0xff) {
        CALL(Mem_Free, (uint32_t)users);
    } else {
        *users = (uint8_t)(count - 1);
    }
}

/* reads a DWORD registry value, taking the key and value names as by-value strings */
GAME_FN(0x482a70, THISCALL, int32_t, Registry_QueryDword,
        (Registry *self, uint32_t key_alloc, uint32_t key_text, uint32_t key_length, uint32_t key_room,
         uint32_t value_alloc, uint32_t value_text, uint32_t value_length, uint32_t value_room,
         uint32_t out_value))
{
    uint32_t *key_name = STACK_ARGS(uint32_t, 0);
    uint32_t key_copy[4];
    uint32_t size = 4;
    uint32_t type = 4;
    uint32_t hkey = (uint32_t)(uintptr_t)key_copy;

    CALL(String_CopyConstruct, key_copy, key_name);

    CALL(Registry_OpenKey, self, key_copy[0], key_copy[1], key_copy[2], key_copy[3], &hkey);

    uint32_t name = value_text;

    int32_t status = (int32_t)WIN32(RegQueryValueExA,
                                    hkey, name ? name : ADDR(String_Empty), 0,
                                    &type, out_value, &size);

    Ref_DecRef(key_text);

    key_name[1] = key_name[2] = key_name[3] = 0;

    Ref_DecRef(name);

    return status;
}
