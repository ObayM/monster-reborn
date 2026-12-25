#include "../types/screen.h"

/* Sets up the volume slider's ranges from a source object's time values (ms split into sec/ms), then calls two virtual methods */
GAME_FN(0x48bc20, THISCALL, uint32_t, VolumeSlider_Init, (VolumeSlider *self, uint8_t *src)) {
    self->pictures = (uint32_t)src;
    uint8_t *media = FIELD(uint8_t *, src, 0x8);
    int32_t total_ms = FIELD(int32_t, media, 0x64);
    int32_t end_ms = FIELD(int32_t, media, 0x5c);
    int32_t start_ms = FIELD(int32_t, media, 0x54);
    self->minimum = 0;
    int32_t seconds = total_ms / 1000;
    self->maximum = 15;
    self->height = seconds;
    self->arrow_width = seconds;
    self->knob_width = total_ms % 1000;
    self->track_width = end_ms / 1000 - start_ms / 1000 - seconds;
    self->page_step = 1;
    self->vertical = 1;
    self->unknown_34 = -1;
    if (self->shown != 1) {
        self->shown = 1;
        self->unknown_34 = -1;
    }
    media = FIELD(uint8_t *, src, 0x8);
    start_ms = FIELD(int32_t, media, 0x54);
    uint32_t *vtable = FIELD(uint32_t *, self, 0);
    CALL_THIS(vtable[1], self, (uint32_t)(start_ms / 1000), (uint32_t)(start_ms % 1000));
    vtable = FIELD(uint32_t *, self, 0);
    return CALL_THIS(vtable[3], self, 0, 0);
}
