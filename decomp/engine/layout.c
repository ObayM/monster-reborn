/* Image list with a layout file's name */
#include "../types/image_list.h"
#include "../types/surface.h"

GAME_DELETE(0x40dd90, Layout_Delete, Layout_Destruct)

/* releases the layout's name, empties its picture vector, then runs the base cleanup */
GAME_FN(0x40ddb0, THISCALL, uint32_t, Layout_Destruct, (Layout *self)) {
    char *text = self->name.text;
    if (text != 0) {
        uint8_t *users = (uint8_t *)text - 1;
        uint8_t user_count = *users;
        if (user_count == 0 || user_count == 0xff) {
            CALL(Mem_Free, (uint32_t)users);
        } else {
            *users = (uint8_t)(user_count - 1);
        }
    }
    self->name.text = NULL;
    self->name.length = 0;
    self->name.room = 0;
    self->list.vtbl = ADDR(ImageList_Vtable);
    CALL_THIS(GAME_VAR(uint32_t, ADDR(ImageList_Vtable) + 0x14), self, 0x7fffffff);

    Vector *images = &self->list.images;
    OwnedPtr *first = (OwnedPtr *)images->first;
    OwnedPtr *last = (OwnedPtr *)images->last;
    OwnedPtr *it = first;
    if (it != last) {
        do {
            CALL(OwnedPtr_Delete, it, 0);
            it += 1;
        } while (it != last);
    }
    images->last = (uint8_t *)first;
    OwnedPtr *cur = (OwnedPtr *)images->first;
    while (cur != first) {
        CALL(OwnedPtr_Destruct, cur);
        cur += 1;
    }
    CALL(Mem_Free, images->first);
    images->first = NULL;
    images->last = NULL;
    images->end = NULL;
    return CALL(AssetList_Destruct, self);
}

/* loads picture idx of the set, trying the language letter, the fallback letter and the plain file name */
GAME_FN(0x481ad0, THISCALL, uint32_t, Layout_LoadPicture, (Layout *self, int32_t idx)) {
    OwnedPtr *entry = (OwnedPtr *)self->list.images.first + idx;
    String *name = (String *)(uintptr_t)&ORIG_STACK(uint32_t, 0x14);
    uint32_t words[4];
    uint32_t surface;
    uint32_t pos;
    uint32_t failed;
    uint32_t slot, target;
    char *letter;
    char *question = (char *)(uintptr_t)&ORIG_STACK(uint8_t, 0x34);

    CALL(AutoPtr_Reset, entry);
    surface = CALL(Mem_Alloc, 0x80);
    ORIG_STACK(uint32_t, 0x34) = surface;
    if (surface != 0) {
        surface = CALL(Surface_Construct, surface);
    }
    entry->ptr = (void *)surface;
    entry->owns = 1;

    uint32_t file_name = *(uint32_t *)(self->list.names + idx * 8);
    CALL(String_ConcatCStr, name, &self->name, file_name);

    ORIG_STACK(uint8_t, 0x34) = '?';
    pos = CALL(String_Find, name, question, 0, 1);
    if (pos != String_NoPosition) {
        if (name->length < pos || name->text == NULL) {
            letter = (char *)&String_Empty;
        } else {
            CALL(String_Freeze, name);
            letter = name->text + pos;
        }
        *letter = Language_Letter;
    }

    ORIG_STACK(uint32_t, 0x34) = guest_frame() - 0x14;
    CALL(String_CopyConstruct, words, name);
    slot = CALL(ImageList_GetSlot, &self->list.images, idx);
    target = CALL(SharedRef_GetObject, slot);
    failed = VCALL(target, SURFACE_LOAD_AND_REMEMBER, words[0], words[1], words[2], words[3], 1);

    if (pos != String_NoPosition) {
        if (failed == 0) goto done;
        if (name->length < pos || name->text == NULL) {
            letter = (char *)&String_Empty;
        } else {
            CALL(String_Freeze, name);
            letter = name->text + pos;
        }
        *letter = Language_FallbackLetter;
        CALL(String_CopyConstruct, words, name);
        slot = CALL(ImageList_GetSlot, &self->list.images, idx);
        target = CALL(SharedRef_GetObject, slot);
        failed = VCALL(target, SURFACE_LOAD_AND_REMEMBER, words[0], words[1], words[2], words[3], 1);
    }
    if (failed != 0) {
        uint32_t plain = *(uint32_t *)(self->list.names + idx * 8);
        CALL(String_Construct, words, plain, question);
        slot = CALL(ImageList_GetSlot, &self->list.images, idx);
        target = CALL(SharedRef_GetObject, slot);
        failed = VCALL(target, SURFACE_LOAD_AND_REMEMBER, words[0], words[1], words[2], words[3], 1);
    }

done:
    if (self->list.has_load_options != 0) {
        void *image = ((OwnedPtr *)self->list.images.first)[idx].ptr;
        VCALL(image, SURFACE_SET_KEY_BYTES, self->list.load_option_a, self->list.load_option_b,
              self->list.load_option_c);
    }

    if (name->text != NULL) {
        uint8_t *text = (uint8_t *)name->text;
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            text[-1] = users - 1;
        }
    }
    return failed;
}

/* makes the byte at pos writable: a shared text is copied first and the copy marked unshareable.
 * Returns the shared empty text when pos is out of range */
static uint8_t *Str_WritableSlot(uint8_t *s, uint32_t pos) {
    uint32_t len = FIELD(uint32_t, s, 8);
    uint8_t *p = FIELD(uint8_t *, s, 4);
    if (len < pos || p == NULL) {
        return (uint8_t *)ADDR(String_Empty);
    }
    uint8_t c = p[-1];
    if (c != 0 && c != 0xff) {
        CALL(String_Reserve, s, len, 0);
    }
    p = FIELD(uint8_t *, s, 4);
    if (p != NULL) {
        p[-1] = 0xff;
    }
    return FIELD(uint8_t *, s, 4) + pos;
}

/* loads the layout's pictures: the file name is tried with '?' replaced by the language letter,
 * then by the fallback letter, and the name is cut to its directory afterwards */
GAME_FN(0x481d00, THISCALL, uint32_t, Layout_Load, (uint8_t *self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4)) {
    uint8_t *s = self + 0x7c;
    uint32_t *str = STACK_ARGS(uint32_t, 0);   /* the file name, passed by value */
    uint32_t tmp[4];
    uint8_t ch;
    uint32_t pos, ret;
    uint8_t *p;

    CALL(String_AssignSub, s, str, 0, String_NoPosition);

    ch = 0x3f;
    pos = CALL(String_Find, s, &ch, 0, 1);
    ret = (uint32_t)(uintptr_t)self;

    if (pos != String_NoPosition) {
        p = Str_WritableSlot(s, pos);
        *p = Language_Letter;
    }

    *(uint8_t *)tmp = *s;
    tmp[1] = 0;
    tmp[2] = 0;
    tmp[3] = 0;
    CALL(String_AssignSub, tmp, s, 0, String_NoPosition);
    ret = CALL(AssetList_LoadFromFile, self, tmp[0], tmp[1], tmp[2], tmp[3]);

    if (pos != String_NoPosition && ret != 0) {
        uint8_t v;
        p = Str_WritableSlot(s, pos);
        v = Language_FallbackLetter;
        *p = v;
        *(uint8_t *)tmp = *s;
        tmp[1] = 0;
        tmp[2] = 0;
        tmp[3] = 0;
        CALL(String_AssignSub, tmp, s, 0, String_NoPosition);
        ret = CALL(AssetList_LoadFromFile, self, tmp[0], tmp[1], tmp[2], tmp[3]);
    }

    CALL(Path_StripFileName, s);

    uint32_t buf = str[1];
    if (buf != 0) {
        uint8_t c = *(uint8_t *)(buf - 1);
        if (c == 0 || c == 0xff) {
            CALL(Mem_Free, buf - 1);
        } else {
            *(uint8_t *)(buf - 1) = (uint8_t)(c - 1);
        }
    }
    return ret;
}

/* drops the object of an auto_ptr: clears the owner flag and the pointer, deleting the object through vtable entry 0 if it was owned */
GAME_FN(0x481e90, THISCALL, void, AutoPtr_Reset, (OwnedPtr *self)) {
    uint8_t owns = self->owns;
    self->owns = 0;
    if (owns == 0) {
        self->ptr = NULL;
    } else {
        void *obj = self->ptr;
        self->ptr = NULL;
        if (obj != NULL) {
            CALL_THIS(*(uint32_t *)*(uint32_t *)obj, obj, 1);
        }
    }
}

/* the layout class's one-time init: sets the guard and registers a do-nothing exit handler */
GAME_FN(0x481EC0, THISCALL, uint32_t, Layout_StaticInit, (void *self)) {
    uint8_t guard = StaticInit_Guard;
    if ((guard & 1) == 0) {
        StaticInit_Guard = guard | 1;
    }
    return CALL(Exit_Register, AT_Static_DoNothing);
}
