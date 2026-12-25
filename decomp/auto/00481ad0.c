#include "../types/image_list.h"
#include "../types/surface.h"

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
