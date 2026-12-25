#include "../types/sound.h"

/* destructor: unregisters from the sound set, drops the shared DirectSound object, the source
 * reference and the name */
GAME_FN(0x55e1e0, THISCALL, void, Sound_Destruct, (Sound *sound)) {
    uint32_t key;
    uint32_t count;
    uint32_t lower;
    uint32_t upper;
    uint32_t *upper_ptr;
    uint32_t *lower_ptr;
    uint32_t first;
    uint32_t last;
    SharedRef *source;
    uint32_t next;

    sound->vtbl = ADDR(Sound_Vtable);
    CALL(Sound_Unload, sound);
    key = (uint32_t)sound;
    upper_ptr = (uint32_t *)CALL(SoundSet_StoreUpperBound, ADDR(Sound_Set), (uint32_t)&upper, (uint32_t)&key);
    lower_ptr = (uint32_t *)CALL(SoundSet_StoreLowerBound, ADDR(Sound_Set), (uint32_t)&lower, (uint32_t)&key);
    last = *upper_ptr;
    first = *lower_ptr;
    count = 0;
    CALL(SoundSet_Distance, first, last, (uint32_t)&count, lower);
    {
        uint32_t erased;
        CALL(SoundSet_EraseRange, ADDR(Sound_Set), (uint32_t)&erased, first, last);
    }

    DirectSound_Users = DirectSound_Users - 1;
    if (DirectSound_Users == 0) {
        uint8_t owned = DirectSound_Owned;
        DirectSound_Owned = 0;
        if (owned == 0) {
            DirectSound_Object = 0;
        } else {
            uint32_t *object = (uint32_t *)DirectSound_Object;
            DirectSound_Object = 0;
            if (object != NULL) {
                CALL_THIS(((uint32_t *)*object)[1], object, 1);
            }
        }
    }

    source = &sound->source;
    source->vtbl = ADDR(AudioFactoryRef_Vtable);
    next = (uint32_t)source->next;
    if (next != 0) {
        if (next == (uint32_t)source) {
            uint32_t *object = (uint32_t *)source->obj;
            if (object != NULL) {
                CALL_THIS(((uint32_t *)*object)[0], object, 1);
            }
        } else {
            ((SharedRef *)next)->prev = source->prev;
            source->prev->next = source->next;
        }
        source->prev = 0;
        source->next = 0;
    }
    source->obj = 0;
    source->vtbl = ADDR(BaseRef_Vtable);

    next = FIELD(uint32_t, sound, 0xc);
    if (next != 0) {
        uint8_t users = FIELD(uint8_t, next - 1, 0);
        if (users == 0 || users == 0xff) {
            CALL(Mem_Free, next - 1);
        } else {
            FIELD(uint8_t, next - 1, 0) = (uint8_t)(users - 1);
        }
    }
    FIELD(uint32_t, sound, 0xc) = 0;
    FIELD(uint32_t, sound, 0x10) = 0;
    FIELD(uint32_t, sound, 0x14) = 0;

    sound->vtbl = ADDR(MovieBase_Vtable);
}
