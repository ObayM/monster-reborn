/* Audio reader factory and plugin DLLs */
#include "../types/audio_reader.h"

static void Release(uint32_t text) {
    if (text != 0) {
        uint8_t *users = (uint8_t *)(uintptr_t)(text - 1);
        uint8_t count = *users;
        if (count == 0 || count == 0xff) CALL(Mem_Free, (uint32_t)(uintptr_t)users);
        else *users = (uint8_t)(count - 1);
    }
}

/* whether a's path sorts before b's */
GAME_FN(0x48e4c0, CDECLCALL, uint8_t, Module_IsPathBefore, (void *a, void *b)) {
    uint8_t *frame = (uint8_t *)guest_frame();

    String *b_path = (String *)CALL(Module_GetPath, FIELD(uint32_t, b, 4), frame + 0x1c);
    String *a_path = (String *)CALL(Module_GetPath, FIELD(uint32_t, a, 4), frame + 0x0c);

    uint32_t b_length = b_path->length;
    const uint8_t *b_text = (const uint8_t *)b_path->text;
    if (b_text == 0) b_text = (const uint8_t *)ADDR(String_Empty);
    uint32_t a_length = a_path->length;
    const uint8_t *a_text = (const uint8_t *)a_path->text;

    uint32_t common = (a_length < b_length) ? a_length : b_length;
    int32_t order;
    uint32_t i = 0;
    uint8_t equal = 1;
    for (; i < common; i++) {
        uint8_t ca = a_text[i];
        uint8_t cb = b_text[i];
        if (ca != cb) {
            order = (ca < cb) ? -1 : 1;
            equal = 0;
            break;
        }
    }
    if (equal) {
        if (a_length < b_length) order = -1;
        else order = (a_length != b_length) ? 1 : 0;
    }
    uint8_t before = (order < 0) ? 1 : 0;

    /* both strings are on our stack, a's goes first */
    String *a_out = (String *)(frame + 0x0c);
    String *b_out = (String *)(frame + 0x1c);
    Release((uint32_t)a_out->text);
    uint32_t text = (uint32_t)b_out->text;
    String_Reset(a_out);
    Release(text);

    return before;
}

/* copies the wrapper's refcounted string into out, truncating to a global length limit and sharing the buffer when untruncated */
typedef struct GameStr GameStr;

struct GameStr {
    uint8_t flag;      /* 0x00 */
    uint8_t pad[3];    /* 0x01 */
    uint8_t *buf;      /* 0x04  NUL-terminated; buf[-1] is refcount, NULL means static empty String_Empty */
    uint32_t len;      /* 0x08 */
    uint32_t cap;      /* 0x0c */
};
_Static_assert(offsetof(GameStr, flag) == 0 && offsetof(GameStr, buf) == 4 &&
               offsetof(GameStr, len) == 8 && offsetof(GameStr, cap) == 0xc, "GameStr");

GAME_FN(0x48e5d0, THISCALL, GameStr *, Module_GetPath, (uint8_t *self, GameStr *out)) {
    GameStr *src = (GameStr *)(self + 8);
    uint32_t limit = String_NoPosition;

    out->flag = src->flag;
    String_Reset((String *)out);

    uint32_t src_len = src->len;
    uint32_t count = src_len;
    if (limit < count) {
        count = limit;
    }

    /* erasing from the string itself */
    if (out == src) {
        if (count != 0) {
            CALL(String_ThrowOutOfRange);
        }
        CALL(Str_Unshare, out);
        uint32_t tail = out->len - count;
        uint32_t kept = limit;
        if (tail < kept) {
            kept = tail;
        }
        if (kept != 0) {
            uint8_t *buf = out->buf;
            uint32_t new_len;
            CALL(Mem_MoveBytes, buf + count, buf + count + kept, tail - kept);
            new_len = out->len - kept;
            if ((CALL(String_Reserve, out, new_len, 0) & 0xff) != 0) {
                CALL(String_SetLength, out, new_len);
            }
        }
        CALL(Str_Unshare, out);
        return out;
    }

    /* the whole untruncated text: just share its buffer while the refcount allows it */
    if (count != 0 && count == src_len) {
        uint8_t *text = (uint8_t *)String_Text((String *)src);
        if (text[-1] < 0xfe) {
            uint8_t *shared;
            CALL(String_Tidy, out, 1);
            shared = (uint8_t *)String_Text((String *)src);
            out->buf = shared;
            out->len = src->len;
            out->cap = src->cap;
            shared[-1] = shared[-1] + 1;
            return out;
        }
    }

    if ((CALL(String_Reserve, out, count, 1) & 0xff) != 0) {
        uint8_t *text = (uint8_t *)String_Text((String *)src);
        uint8_t *buf = out->buf;
        for (uint32_t i = 0; i < count; i++) {
            buf[i] = text[i];
        }
        buf = out->buf;
        out->len = count;
        buf[count] = 0;
    }
    return out;
}

/* constructor: an empty path string, Module_Load fills it in */
GAME_FN(0x48e700, THISCALL, uint8_t *, Module_Construct, (Module *self, uint32_t path))
{
    self->path.alloc = path;
    String_Reset(&self->path);
    self->vtbl = ADDR(Module_Vtable);
    CALL(Module_Load, self, path);
    return (uint8_t *)self;
}

/* cleanup wrapper: forward (ecx, edx) to Module_Destruct, then delete if the flag bit is set */
GAME_FN(0x48e760, FASTCALL, uint32_t, Module_Delete, (uint32_t self, uint32_t edx_in, uint32_t flags)) {
    CALL_FAST(AT_Module_Destruct, self, edx_in);
    if (flags & 1) {
        CALL(Mem_Free, self);
    }
    return self;
}

/* destructor: restore the vtable, unload the DLL and let go of the path string */
GAME_FN(0x48e780, THISCALL, void, Module_Destruct, (Module *self)) {
    self->vtbl = ADDR(Module_Vtable);
    CALL(Module_Unload, self);
    if (self->path.text != NULL) {
        uint8_t *users = (uint8_t *)self->path.text - 1;
        uint8_t users_count = *users;
        /* count 0 or 0xff (frozen): nobody else holds the text, free it */
        if ((uint8_t)(users_count + 1) <= 1) {
            CALL(Mem_Free, users);
        } else {
            *users = users_count - 1;
        }
    }
    String_Reset(&self->path);
}

/* normalizes the given path into a local string, copies it into the object's path
   field and loads the DLL it names */
GAME_FN(0x48e7f0, THISCALL, uint32_t, Module_Load, (uint32_t self, uint32_t path)) {
    uint32_t normalized_str[4] = {0};
    uint32_t normalized;
    uint32_t text;
    uint8_t *ref;
    uint8_t count;
    uint32_t dll_text;
    uint32_t handle;

    CALL(Module_Unload, self);
    normalized = CALL(Path_Normalize, (uint32_t)normalized_str, path);
    CALL(String_AssignSub, (uint32_t)(self + 8), normalized, 0, String_NoPosition);

    text = FIELD(uint32_t, normalized_str, 4);
    if (text != 0) {
        ref = (uint8_t *)(text - 1);
        count = *ref;
        if (count == 0 || count == 0xff) {
            CALL(Mem_Free, (uint32_t)ref);
        } else {
            *ref = (uint8_t)(count - 1);
        }
    }

    dll_text = FIELD(uint32_t, self, 0xc);
    if (dll_text == 0) {
        dll_text = ADDR(String_Empty);
    }
    handle = WIN32(LoadLibraryA, dll_text);
    FIELD(uint32_t, self, 4) = handle;
    return handle;
}

/* releases the loaded module handle held by this object, if any */
GAME_FN(0x48e890, THISCALL, void, Module_Unload, (Module *self)) {
    if (self->handle != 0) {
        WIN32(FreeLibrary, self->handle);
        self->handle = 0;
    }
}

/* loads "CreateInstance" from the module and calls it with "AudioReaderPlugin" to create the plugin object */
GAME_FN(0x48e8b0, THISCALL, uint32_t, Module_CreateAudioReader, (Module *self)) {
    uint32_t *slot = (uint32_t *)guest_frame();
    *slot = (uint32_t)self;
    if (self->handle == 0) {
        return 0;
    }
    uint32_t create_instance = WIN32(GetProcAddress, self->handle, STR(0x5ec8c8, "CreateInstance"));
    if (create_instance == 0) {
        return 0;
    }
    *slot = 0;
    CALL_STD(create_instance, slot, STR(0x5ec8b4, "AudioReaderPlugin"));
    return *slot;
}

GAME_EMPTY_INIT(0x48e8f0, Module_StaticInit)

/* constructs the global plugin set and registers its cleanup */
GAME_FN(0x48e920, CDECLCALL, uint32_t, PluginSet_StaticInit, (void)) {
    CALL(PluginSet_ConstructGlobal);
    return CALL(PluginSet_RegisterExit);
}

/* constructs the global plugin set; the two byte arguments are dummies the stack happens to hold */
GAME_FN(0x48e930, CDECLCALL, uint32_t, PluginSet_ConstructGlobal, (void)) {
    return CALL(PluginSet_Construct, &PluginSet_Global, &ORIG_STACK(uint8_t, 3), &ORIG_STACK(uint8_t, 2));
}

/* registers the destructor of the global plugin set with the C library's atexit */
GAME_FN(0x48e950, CDECLCALL, uint32_t, PluginSet_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_PluginSet_Destruct);
}

/* one-shot cleanup of a global tree and the reference-counted object that owns it */
GAME_FN(0x48e960, THISCALL, void, PluginSet_Destruct, (uint32_t self)) {
    uint8_t flags = PluginSet_Destroyed;
    if ((flags & 1) != 0)
        return;
    PluginSet_Destroyed = (uint8_t)(flags | 1);

    uint32_t slot = ADDR(PluginSet_Global);
    uint32_t *head = (uint32_t *)PluginSet_Head;
    uint32_t first = *head;

    CALL(PluginSet_EraseRange, (void *)ADDR(PluginSet_Global), &slot, (void *)first, head);

    head = (uint32_t *)PluginSet_Head;
    CALL(Mem_Free, head);

    PluginSet_Head = 0;
    PluginSet_Count = 0;
    CALL(CritSec_Enter, &slot);

    uint32_t count = PluginSet_NilUsers - 1;
    PluginSet_NilUsers = count;
    if (count == 0) {
        uint32_t *nil = (uint32_t *)PluginSet_Nil;
        CALL(Mem_Free, nil);
        PluginSet_Nil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, &slot);
}

/* calls a setup routine then tail-calls the next one */
GAME_FN(0x48e9f0, CDECLCALL, uint32_t, PluginLock_StaticInit, (void)) {
    CALL(PluginLock_Construct);
    return CALL(PluginLock_RegisterExit);
}

/* thunk: tail-calls the thiscall method Lockable_Construct with the global PluginLock object as `this` */
GAME_FN(0x48ea00, CDECLCALL, uint32_t, PluginLock_Construct, (void)) {
    return CALL(Lockable_Construct, (void *)ADDR(PluginLock));
}

/* registers a termination callback (atexit-style) */
GAME_FN(0x48ea10, CDECLCALL, uint32_t, PluginLock_RegisterExit, (void)) {
    return CALL(Exit_Register, AT_PluginLock_Destruct);
}

/* runs a one-time shutdown guarded by a flag byte */
GAME_FN(0x48ea20, CDECLCALL, void, PluginLock_Destruct, (void)) {
    if (PluginLock_Destroyed & 1)
        return;
    PluginLock_Destroyed |= 1;
    CALL(Lockable_Destruct, (void *)ADDR(PluginLock));
}

/* opens a reader by name, keeping it if that works, otherwise releasing it again */
static uint32_t Probe(uint32_t reader, uint32_t name) {
    if (reader == 0)
        return 0;
    if ((uint8_t)VCALL((void *)reader, READER_OPEN, name) != 0)
        return reader;
    VCALL((void *)reader, READER_RELEASE);
    return 0;
}

/* Tries each plugin, then PCM, ACM and DirectShow. */
GAME_FN(0x48ea40, STDCALL, uint32_t, AudioReaderFactory_Open, (uint32_t param)) {
    uint32_t name = FIELD(uint32_t, (void *)param, 4);
    if (name == 0)
        name = ADDR(String_Empty);

    uint32_t sentinel = PluginSet_Head;
    uint32_t cur = FIELD(uint32_t, (void *)sentinel, 0);

    /* the original reuses its argument slot to hold the list iterator pointer */
    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() + 0x10);
    *slot = cur;

    while (cur != sentinel) {
        uint32_t obj = CALL(Module_CreateAudioReader, FIELD(uint32_t, (void *)cur, 0x10));
        if (obj != 0 && Probe(obj, name) != 0)
            return obj;
        CALL(Next_0x48f070, (uint32_t)slot);
        cur = *slot;
    }

    uint32_t obj = CALL(PcmReader_Create);
    if (obj != 0 && Probe(obj, name) != 0)
        return obj;

    obj = CALL(DShowReader_Create, 0);
    if (obj != 0 && Probe(obj, name) != 0)
        return obj;

    obj = CALL(AcmReader_Create);
    if (obj != 0 && Probe(obj, name) != 0)
        return obj;
    return 0;
}

/* Builds a temporary shared reference around a newly created Module, passes it to the factory's
 * ADD_PLUGIN slot, then releases the reference again. */
GAME_FN(0x48eb20, THISCALL, uint32_t, AudioReaderFactory_LoadPlugin, (void *self, uint32_t path)) {
    uint8_t *frame = (uint8_t *)guest_frame();
    SharedRef *ref = (SharedRef *)(frame + 0xc);

    CALL(Lockable_Enter, &PluginLock);

    Module *module = (Module *)CALL(Mem_Alloc, sizeof(Module));
    *(Module **)(frame + 0x8) = module;
    if (module) module = (Module *)CALL(Module_Construct, module, path);

    ref->obj = module;
    ref->vtbl = ADDR(ModuleRef_Vtable);
    ref->next = ref->prev = ref;

    VCALL(self, READERFACTORY_ADD_PLUGIN, ref);

    ref->vtbl = ADDR(ModuleRef_Vtable);

    SHARED_REF_LEAVE(ref, {
        void *object = ref->obj;
        if (object) {
            uint32_t object_vtable = *(uint32_t *)object;
            CALL_THIS(*(uint32_t *)object_vtable, object, 1u);
        }
    })
    ref->vtbl = ADDR(BaseRef_Vtable);

    return CALL(Lockable_Leave, &PluginLock);
}

/* Inserts a plugin into the shared plugin set while holding the game's critical section. */
GAME_FN(0x48ec20, STDCALL, uint32_t, AudioReaderFactory_AddPlugin, (uint32_t plugin)) {
    CALL(Lockable_Enter, ADDR(PluginLock));
    CALL(PluginSet_Insert, ADDR(PluginSet_Global), (uint32_t *)guest_frame(), plugin);
    return CALL(Lockable_Leave, ADDR(PluginLock));
}
