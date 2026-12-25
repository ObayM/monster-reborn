#include "../decomp.h"

/* Stops whatever is playing, stores the new path in the Music's string and hands it to the reader thread. */
GAME_FN(0x490a20, THISCALL, uint32_t, Music_OpenFile,
        (uint8_t *self, const char *str, uint32_t flag)) {
    /* the incoming this is the Music interface; the Music object itself begins 0x6c below it */
    uint32_t music = (uint32_t)self - *(uint32_t *)(self - 4);

    /* Music::Close through the interface's vbtable */
    uint32_t vbtable = *(uint32_t *)((uint8_t *)music - 0x5c);
    uint32_t iface_offset = *(uint32_t *)((uint8_t *)vbtable + 4);
    uint8_t *iface = (uint8_t *)(iface_offset + music - 0x5c);
    uint32_t vtable = *(uint32_t *)iface;
    uint32_t close_fn = *(uint32_t *)((uint8_t *)vtable + 0x30);
    CALL_THIS(close_fn, iface);

    *(uint8_t *)((uint8_t *)music - 0x57) = (uint8_t)flag;   /* Music.looping */

    uint32_t len = 0;
    volatile const uint8_t *scan = (volatile const uint8_t *)str;
    while (scan[len] != 0) {
        len++;
    }
    if (len > 0xfffffffdU) {
        CALL(String_ThrowLengthError);
    }

    uint8_t *path = (uint8_t *)(music - 0x38U);              /* Music.path, a std::string */
    uint32_t old_text = *(uint32_t *)((uint8_t *)music - 0x34U);
    if (old_text != 0) {
        uint8_t users = *(uint8_t *)(old_text - 1U);
        if (users != 0 && users != 0xff) {
            if (len == 0) {
                /* the old text is shared elsewhere: only this user lets go */
                *(uint8_t *)(old_text - 1U) = (uint8_t)(users - 1);
                *(uint32_t *)((uint8_t *)music - 0x34U) = 0;
                *(uint32_t *)((uint8_t *)music - 0x30U) = 0;
                *(uint32_t *)((uint8_t *)music - 0x2cU) = 0;
                goto done;
            }
            goto string_copy;
        }
    }

    if (len == 0) {
        CALL(String_Tidy, path, 1);
        goto done;
    }

    {
        uint32_t room = *(uint32_t *)((uint8_t *)music - 0x2cU);
        if (room > 0x1fU || room < len) {
            CALL(String_Tidy, path, 1);
            goto string_copy;
        }
        goto manual_copy;
    }

string_copy:
    CALL(String_Grow, path, len);

manual_copy:
    {
        /* read the buffer again, String_Grow may have moved it */
        uint32_t text = *(uint32_t *)((uint8_t *)music - 0x34U);
        const uint8_t *src = (const uint8_t *)str;
        uint32_t words = len >> 2;
        uint32_t rest = len & 3U;

        volatile uint32_t *out_words = (volatile uint32_t *)text;
        volatile const uint32_t *in_words = (volatile const uint32_t *)src;
        while (words != 0) {
            *out_words = *in_words;
            out_words++;
            in_words++;
            words--;
        }

        volatile uint8_t *out_bytes = (volatile uint8_t *)out_words;
        volatile const uint8_t *in_bytes = (volatile const uint8_t *)in_words;
        while (rest != 0) {
            *out_bytes = *in_bytes;
            out_bytes++;
            in_bytes++;
            rest--;
        }

        uint32_t text_after = *(uint32_t *)((uint8_t *)music - 0x34U);
        *(uint32_t *)((uint8_t *)music - 0x30U) = len;
        *(uint8_t *)(text_after + len) = 0;
    }

done:
    uint32_t result = CALL(Music_OpenReader, (uint8_t *)(music - 0x6cU));
    if (result != 0) {
        *(uint8_t *)((uint8_t *)music - 0x56U) = 0;          /* Music.opened */
        return result & 0xffffff00U;
    }
    return 1;
}
