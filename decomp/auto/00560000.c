#include "../types/sound.h"

/* Makes room for as many sounds as there are names. */
GAME_FN(0x560000, THISCALL, void, SoundList_Resize, (SoundList *self)) {
    uint8_t *tmp = (uint8_t *)guest_frame() + 0x08;
    tmp[0] = 0;
    FIELD(uint32_t, tmp, 4) = 0;
    SoundSlot *empty = (SoundSlot *)tmp;

    uint32_t count = self->list.count;
    SoundSlot *first = (SoundSlot *)self->sounds.first;
    uint32_t have = 0;
    if (first != NULL) have = (uint32_t)((SoundSlot *)self->sounds.last - first);

    if (have < count) {
        CALL(Vector_InsertOwnedPtr, &self->sounds, self->sounds.last, count - have, empty);
    } else if (first != NULL) {
        SoundSlot *last = (SoundSlot *)self->sounds.last;
        if (count < (uint32_t)(last - first)) {
            SoundSlot *new_last = first + count;
            for (SoundSlot *slot = new_last; slot != last; slot++) {
                if (slot->owns != 0 && slot->sound != NULL) VCALL(slot->sound, SOUND_DELETE, 1);
            }
            self->sounds.last = (uint8_t *)new_last;
        }
    }

    if (empty->owns != 0 && empty->sound != NULL) VCALL(empty->sound, SOUND_DELETE, 1);
}
