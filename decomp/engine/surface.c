/* Surface registry, construct, release, restore, load by name */
#include "../pictures.h"
#include "../pixels.h"
#include "../types/surface.h"

GAME_EMPTY_INIT(0x4a9bc0, Surface_StaticInit)

GAME_FN(0x4a9bf0, THISCALL, uint32_t, Surface_StaticInitRegistry, (uint32_t self)) {
    CALL(Surface_ConstructRegistry, self);
    return CALL_THIS(AT_Surface_RegisterRegistryExit, self);
}

/* builds the singleton Surface_Registry in place; the two byte pointers land inside this, so the pushed
 * ECX (the incoming this) doubles as the scratch slot they point at */
GAME_FN(0x4a9c00, THISCALL, uint32_t, Surface_ConstructRegistry, (uint32_t self)) {
    uint32_t scratch = self;
    return CALL(SurfaceSet_Construct, &Surface_Registry, (uint8_t *)&scratch + 3, (uint8_t *)&scratch + 2);
}

/* registers the registry teardown as an atexit-style callback */
GAME_FN(0x4a9c20, CDECLCALL, uint32_t, Surface_RegisterRegistryExit, (void)) {
    return CALL(Exit_Register, AT_Surface_DestructRegistry);
}

/* one-shot cleanup of a global container and reference-counted allocation */
GAME_FN(0x4a9c30, THISCALL, void, Surface_DestructRegistry, (uint32_t self)) {
    if (Surface_RegistryFreed & 1) return;
    Surface_RegistryFreed |= 1;

    uint32_t *slot = (uint32_t *)((uint8_t *)guest_frame() - 4);
    *slot = ADDR(Surface_Registry);

    uint32_t head = Surface_RegistryHead;
    CALL(SurfaceSet_EraseRange, ADDR(Surface_Registry), slot, *(uint32_t *)head, head);

    CALL(Mem_Free, Surface_RegistryHead);
    Surface_RegistryHead = 0;
    Surface_RegistryCount = 0;

    CALL(CritSec_Enter, slot);

    if (--Surface_RegistryNilUsers == 0) {
        CALL(Mem_Free, Surface_RegistryNil);
        Surface_RegistryNil = 0;
    }

    CALL_THIS(AT_CritSec_Leave, slot);
}

/* Every surface adds itself to the registry, so it can be restored after a mode change. */
GAME_FN(0x4a9cc0, THISCALL, uint32_t *, Surface_Construct, (Surface *self)) {
    uint32_t entry[4];              /* the registry maps the surface pointer to itself */
    uint8_t empty_alloc;

    entry[1] = (uint32_t)self;
    empty_alloc = ORIG_STACK(uint8_t, 0x0b);
    entry[2] = ORIG_STACK(uint32_t, 0x14);
    entry[3] = ORIG_STACK(uint32_t, 0x18);

    self->ready = 0;
    self->locked = 0;
    self->pixels = NULL;
    self->unknown_2c = 0;
    self->file_name.alloc = empty_alloc;
    self->file_name.text = NULL;
    self->file_name.length = 0;
    self->file_name.room = 0;
    self->vtbl = ADDR(Surface_Vtable);
    self->width = 0;
    self->height = 0;
    self->ddraw = 0;
    self->unknown_08 = 0;

    CALL(Surface_ResetKeyColor, self);

    self->system_memory = 1;
    self->fill_rgb = 0;
    self->fill_pixel = 0;
    self->format = PIXELS_NONE;
    self->has_alpha = 0;
    self->wants_alpha = 0;
    self->owns_pixels = 0;
    self->direct_to_screen = 0;
    self->palette_picture = 0;
    self->use_dib = 0;
    self->dib = 0;
    self->dc = 0;

    entry[0] = (uint32_t)self;
    CALL(SurfaceSet_Insert, &Surface_Registry, &entry[2], &entry[0]);

    self->keep_pixels = 0;
    return (uint32_t *)self;
}

/* returns zero */
GAME_FN(0x4a9d80, CDECLCALL, uint32_t, Surface_OnRestore, (void)) {
    return 0;
}

GAME_DELETE(0x4a9d90, Surface_Delete, Surface_Destruct)

/* destructor: clears this surface's entries in Surface_Registry, releases it, frees the file name and swaps in the Drawable vtable */
GAME_FN(0x4a9db0, THISCALL, void, Surface_Destruct, (Surface *self)) {
    self->vtbl = ADDR(Surface_Vtable);

    uint32_t iter[3];
    uint32_t lower;
    uint32_t erased;
    uint32_t end;
    uint32_t first;

    iter[0] = (uint32_t)(uintptr_t)self;
    iter[2] = (uint32_t)(uintptr_t)self;
    end = CALL(SurfaceSet_UpperBound, &Surface_Registry, &iter[0]);
    first = *(uint32_t *)(uintptr_t)CALL(SurfaceSet_StoreLowerBound, &Surface_Registry, &lower, &iter[0]);
    iter[1] = first;
    while (iter[1] != end) {
        CALL(SurfaceSet_IterNext, &iter[1]);
    }
    CALL(SurfaceSet_EraseRange, &Surface_Registry, &erased, first, end);

    CALL(Surface_Release, self);
    char *text = self->file_name.text;
    if (text != 0) {
        uint8_t users = *(uint8_t *)(uintptr_t)(text - 1);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, text - 1);
        } else {
            *(uint8_t *)(uintptr_t)(text - 1) = (uint8_t)(users - 1);
        }
    }
    self->file_name.text = 0;
    self->file_name.length = 0;
    self->file_name.room = 0;
    self->vtbl = ADDR(Drawable_Vtable);
}

/* resets a GDI-backed surface: frees DC and bitmap, releases child objects, trims the file name buffer, clears state */
GAME_FN(0x4a9e80, THISCALL, uint32_t, Surface_Release, (uint8_t *self)) {
    Surface *surface = (Surface *)self;

    if (surface->dib != 0) {
        surface->owns_pixels = 0;
        if (surface->dc != 0) {
            WIN32(DeleteDC, surface->dc);
            surface->dc = 0;
        }
        if (surface->dib != 0) {
            WIN32(DeleteObject, surface->dib);
            surface->dib = 0;
        }
    }
    if (surface->owns_pixels != 0) {
        uint32_t format = surface->format;
        if (format == PIXELS_555 || format == PIXELS_ALPHA565 || format == PIXELS_ALPHA555
                || format == PIXELS_RGBA32 || format == PIXELS_BGRA32) {
            CALL(Mem_Free, surface->pixels);
        }
        surface->owns_pixels = 0;
    }

    uint32_t ddraw = surface->ddraw;
    if (ddraw != 0) {
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, ddraw, 0), 8), ddraw);
        surface->ddraw = 0;
    }
    uint32_t other = surface->unknown_08;
    if (other != 0) {
        CALL_STD(FIELD(uint32_t, FIELD(uint32_t, other, 0), 8), other);
        surface->unknown_08 = 0;
    }

    uint8_t *text = (uint8_t *)FIELD(uint32_t, self, 0x48);
    uint32_t limit = String_NoPosition;
    if (text != 0 && text[-1] != 0 && text[-1] != 0xff) {
        const uint8_t *p = text;
        CALL(String_Tidy, self + 0x44, 1);
        while (*p) p++;
        CALL(String_AssignN, self + 0x44, text, (uint32_t)(p - text));
    }

    uint32_t length = FIELD(uint32_t, self, 0x4c);
    uint32_t cut = length < limit ? length : limit;
    if (cut != 0) {
        uint8_t *base = (uint8_t *)FIELD(uint32_t, self, 0x48);
        CALL(Mem_MoveBytes, base, base + cut, length - cut);
        uint32_t newlen = FIELD(uint32_t, self, 0x4c) - cut;
        if ((CALL(String_Reserve, self + 0x44, newlen, 0) & 0xff) != 0) {
            uint32_t buffer = FIELD(uint32_t, self, 0x48);
            FIELD(uint32_t, self, 0x4c) = newlen;
            FIELD(uint8_t, (uint8_t *)buffer, newlen) = 0;
        }
    }

    surface->width = 0;
    surface->height = 0;
    surface->format = 0;
    surface->palette_picture = 0;
    surface->ready = 0;
    return 0;
}

GAME_FN(0x4a9fb0, THISCALL, void, Surface_GetSize, (Surface *self, uint32_t *out_width, uint32_t *out_height)) {
    *out_width = self->width;
    *out_height = self->height;
}

/* std::string's assignment: shares the other one's text when it can, else copies it */
static void string_assign(String *to, String *from)
{
    uint32_t count = from->length, npos = String_NoPosition;
    if (npos < count) count = npos;
    if (to == from) {
        CALL(String_Erase, to, count, npos);
        CALL(String_Erase, to, 0, 0);
        return;
    }
    if (count && count == from->length) {
        char *text = from->text ? from->text : (char *)ADDR(String_Empty);
        if ((uint8_t)text[-1] < 0xfe) {
            CALL(String_Tidy, to, 1);
            text = from->text ? from->text : (char *)ADDR(String_Empty);
            to->text = text;
            to->length = from->length;
            to->room = from->room;
            text[-1]++;
            return;
        }
    }
    if ((uint8_t)CALL(String_Reserve, to, count, 1)) {
        const char *text = from->text ? from->text : (char *)ADDR(String_Empty);
        char *room = to->text;
        for (uint32_t i = 0; i < count; i++) room[i] = text[i];
        CALL(String_SetLength, to, count);
    }
}

/* Gets a surface's memory and picture back after a mode change or loss. */
GAME_FN(0x4a9fd0, THISCALL, uint32_t, Surface_Restore, (Surface *self))
{
    uint32_t format = self->format;
    uint32_t result = 0;
    if (format == PIXELS_NONE) return 0;
    uint32_t ddraw = self->ddraw;
    if (!ddraw || !CALL_STD(VIRTUAL(ddraw, 0x60), ddraw)) {
        uint32_t screen = FIELD(uint32_t, CALL(ThreadTable_GetDisplay), 0x94);
        switch (screen) {
        case PIXELS_PALETTE:
            if (format == PIXELS_PALETTE) {
                if (self->direct_to_screen) return 0;
            } else if (format == PIXELS_555 || format == PIXELS_ALPHA555) {
                return 0;
            }
            break;
        case PIXELS_565:
            if (format == PIXELS_565 || format == PIXELS_ALPHA565) return 0;
            break;
        case PIXELS_555:
            if (self->palette_picture && (uint8_t)VCALL(self, SURFACE_HAS_FILE)) break;
            if (format == PIXELS_555 || format == PIXELS_ALPHA555) return 0;
            break;
        case PIXELS_RGB24:
        case PIXELS_BGR24:
        case PIXELS_RGB32:
        case PIXELS_BGR32:
            if (format == screen || format == PIXELS_RGBA32) return 0;
            break;
        default:
            return 0;
        }
    }
    if (self->keep_pixels) {
        uint32_t made = 0;
        if (self->width && self->height) {
            uint8_t *box = (uint8_t *)guest_frame() + 0x2c;   /* gets into a list ordered by address */
            CALL(Surface_Construct, box);
            uint32_t keyed = VCALL(self, SURFACE_HAS_ALPHA);
            CALL(Surface_CreateCleared, box, self->width, self->height, keyed);
            made = CALL(Surface_BlitConvert, box, self, 0, 0, 0, 0, 0);
            if (!made) {
                VCALL(self, SURFACE_CREATE, self->width, self->height, self->has_alpha, self->direct_to_screen);
                made = CALL(Surface_BlitConvert, self, box, 0, 0, 0, 0, 0);
            }
            CALL(Surface_Destruct, box);
        }
        if (!made) {
            CALL(Surface_SetFillColor, self, self->fill_rgb);
            CALL(Surface_ApplyKeyColor, self);
            return 0;
        }
    }
    if ((uint8_t)VCALL(self, SURFACE_HAS_FILE)) {
        String *name = &self->file_name;
        String text;
        text.alloc = ORIG_STACK(uint8_t, 0x27);
        String_Reset(&text);
        string_assign(&text, name);
        uint32_t load_option = self->load_option;
        uint32_t copy[4];
        CALL(String_CopyConstruct, copy, &text);
        result = VCALL(self, SURFACE_LOAD, copy[0], copy[1], copy[2], copy[3], load_option);
        string_assign(name, &text);
        Text_Release(text.text);
    } else if (self->width && self->height) {
        VCALL(self, SURFACE_CREATE, self->width, self->height, self->has_alpha, self->direct_to_screen);
    }
    CALL(Surface_SetFillColor, self, self->fill_rgb);
    CALL(Surface_ApplyKeyColor, self);
    return result | VCALL(self, SURFACE_ON_RESTORE);
}

/* after a display change, restore every registered surface: the ones with a load option first, then all */
GAME_FN(0x4aa430, CDECLCALL, uint32_t, Surface_RestoreAll, (void)) {
    uint32_t node;
    uint32_t head;

    head = Surface_RegistryHead;
    node = FIELD(uint32_t, (void *)head, 0);
    while (node != Surface_RegistryHead) {
        Surface *surface = (Surface *)FIELD(uint32_t, (void *)node, 0xc);
        if (surface->load_option != 0)
            VCALL(surface, SURFACE_RESTORE);
        CALL(SurfaceSet_IterNext, &node);
    }

    head = Surface_RegistryHead;
    node = FIELD(uint32_t, (void *)head, 0);
    while (node != Surface_RegistryHead) {
        Surface *surface = (Surface *)FIELD(uint32_t, (void *)node, 0xc);
        VCALL(surface, SURFACE_RESTORE);
        CALL(SurfaceSet_IterNext, &node);
    }
    return 0;
}

/* The transparent color goes back to being the top left pixel. */
GAME_FN(0x4aa4a0, THISCALL, void, Surface_ResetKeyColor, (Surface *self)) {
    self->key_from_pixel = 1;
    self->key_y = 0;
    self->key_x = 0;
    self->key_pixel = 0;
}

/* Loads a picture and keeps its file name for restoring. */
GAME_FN(0x4aa4b0, THISCALL, uint32_t, Surface_LoadAndRemember,
        (Surface *self, uint32_t name_alloc, uint32_t name_text, uint32_t name_length, uint32_t name_room,
         uint32_t load_option)) {
    String copy;
    String *kept = &self->file_name;

    VCALL(self, SURFACE_RESET_KEY_COLOR);
    CALL(String_CopyConstruct, &copy, STACK_ARGS(uint32_t, 0));
    uint32_t *words = (uint32_t *)&copy;
    uint32_t result = VCALL(self, SURFACE_LOAD, words[0], words[1], words[2], words[3], load_option);

    if (result == 0) {
        uint32_t npos = String_NoPosition;
        uint32_t count = name_length;
        if (npos < count)
            count = npos;

        if ((uint32_t)kept == (uint32_t)STACK_ARGS(uint32_t, 0)) {
            /* the caller passed our own file name: remove its first count bytes in place */
            if (kept->length < count)
                CALL(String_ThrowOutOfRange);
            CALL(Str_Unshare, kept);
            uint32_t rest = kept->length - count;
            if (rest < npos)
                npos = rest;
            if (npos != 0) {
                uint32_t base = count + (uint32_t)kept->text;
                CALL(Mem_MoveBytes, base, base + npos, rest - npos);
                uint32_t new_length = kept->length - npos;
                if ((uint8_t)CALL(String_Reserve, kept, new_length, 0))
                    CALL(String_SetLength, kept, new_length);
            }
            CALL(String_Erase, kept, 0, 0);
        } else {
            if (count != 0 && count == name_length) {
                uint8_t *text = (uint8_t *)name_text;
                if (text == 0)
                    text = (uint8_t *)ADDR(String_Empty);
                if (text[-1] < 0xfe) {
                    /* the text can be shared, so just point the file name at it */
                    CALL(String_Tidy, kept, 1);
                    text = (uint8_t *)name_text;
                    if (text == 0)
                        text = (uint8_t *)ADDR(String_Empty);
                    kept->text = (char *)text;
                    kept->length = name_length;
                    kept->room = name_room;
                    text[-1]++;
                    goto done;
                }
            }
            if ((uint8_t)CALL(String_Reserve, kept, count, 1)) {
                uint8_t *from = (uint8_t *)name_text;
                if (from == 0)
                    from = (uint8_t *)ADDR(String_Empty);
                uint8_t *to = (uint8_t *)kept->text;
                for (uint32_t i = 0; i < count; i++)
                    to[i] = from[i];
                CALL(String_SetLength, kept, count);
            }
        }
done:
        self->load_option = (uint8_t)load_option;
    }

    uint8_t *text = (uint8_t *)name_text;
    if (text != 0) {
        uint8_t users = text[-1];
        if (users == 0 || users == 0xff)
            CALL(Mem_Free, text - 1);
        else
            text[-1] = users - 1;
    }
    return result;
}
