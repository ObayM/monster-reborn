/* Plain PCM audio from a wav file */
#include "../types/audio_reader.h"

/* allocates a PcmReader, fills in its vtable pointers (virtual-base style layout) and returns the base subobject */
GAME_FN(0x492080, CDECLCALL, uint32_t, PcmReader_Create, (void)) {
    PcmReader *reader = (PcmReader *)CALL(Mem_Alloc, sizeof(PcmReader), 0);
    if (reader == NULL) {
        return 0;
    }
    reader->vbtable = 0x5dc008;
    reader->base_vtbl = ADDR(AudioReader_BaseVtable);
    reader->source = 0;
    reader->looping = 1;
    reader->vtbl = ADDR(PcmReader_Vtable) + 0x34;
    uint32_t base_offset = *(uint32_t *)(reader->vbtable + 4);
    *(uint32_t *)((uint8_t *)reader + base_offset + 4) = ADDR(PcmReader_Vtable);
    base_offset = *(uint32_t *)(reader->vbtable + 4);
    *(uint32_t *)((uint8_t *)reader + base_offset) = base_offset - 0x14;
    return (uint32_t)((uint8_t *)reader + 4 + *(uint32_t *)(reader->vbtable + 4));
}

/* tail-jumps to vtable slot 0x20 of the WavFile in reader->source */
GAME_FN(0x4920e0, THISCALL, uint32_t, PcmReader_GetDataSize, (PcmReader *reader)) {
    void *source = (void *)(uintptr_t)reader->source;
    uint32_t vtbl = FIELD(uint32_t, source, 0);
    uint32_t fn = FIELD(uint32_t, (void *)(uintptr_t)vtbl, 0x20);
    guest_shift(4);   /* a jmp */
    return CALL_THIS(fn, source);
}

GAME_EMPTY_INIT(0x4920f0, PcmReader_StaticInit)

/* deleting destructor, called on the virtual base at 0x18 */
GAME_FN(0x492120, THISCALL, uint8_t *, PcmReader_Delete, (uint8_t *self, uint32_t flags)) {
    PcmReader *reader = (PcmReader *)(self - *(uint32_t *)(self - 4) - 0x18);
    reader->vtbl = (ADDR(PcmReader_Vtable) + 0x34);
    FIELD(uint32_t, (uint8_t *)reader + FIELD(uint32_t, reader->vbtable, 4), 4) = ADDR(PcmReader_Vtable);
    uint32_t base = FIELD(uint32_t, reader->vbtable, 4);
    FIELD(uint32_t, reader, base) = base - 0x14;
    uint32_t source = reader->source;
    if (source) VCALL(source, 8, 1);
    reader->source = 0;
    reader->base_vtbl = ADDR(AudioReader_BaseVtable);
    if (flags & 1) CALL(Mem_Free, reader);
    return (uint8_t *)reader;
}

/* tail-forwards to PcmReader_Open with ECX shifted back by the dword stored just before the object */
GAME_FN(0x492190, THISCALL, uint32_t, PcmReader_OpenThunk, (uint8_t *self, uint32_t arg)) {
    return CALL(PcmReader_Open, self - *(uint32_t *)(self - 4), arg);
}

/* opens the path as a WavFile and stores it with its wave format; only PCM files are accepted */
GAME_FN(0x4921a0, THISCALL, uint8_t, PcmReader_Open, (uint8_t *self, uint32_t arg)) {
    PcmReader *reader = (PcmReader *)(self - 0x18);
    WavFile *file = (WavFile *)CALL(WavFile_OpenAny, arg);
    if (file == NULL) {
        return 0;
    }
    WaveFormat *format = (WaveFormat *)VCALL(file, 0x1c);
    reader->format = format;
    if (format == NULL || format->tag != 1) {
        VCALL(file, 8, 1);
        return 0;
    }
    reader->source = (uint32_t)file;
    return 1;
}

/* adjustor thunk: rebases `this` using the offset at [this-4] */
GAME_FN(0x492280, THISCALL, int32_t, PcmReader_ReadThunk, (uint8_t *self, uint32_t buf, uint32_t count)) {
    return CALL(PcmReader_Read, self - *(uint32_t *)(self - 4), buf, count);
}

/* reads from the WavFile: vtable slot 0xc(buf,count); on a short result with looping set, calls slot 0x10 and retries for the remainder */
GAME_FN(0x492290, THISCALL, int32_t, PcmReader_Read, (uint8_t *self, uint32_t buf, uint32_t count)) {
    if (count == 0 || buf == 0) {
        return 0;
    }
    PcmReader *reader = (PcmReader *)(self - 0x18);
    uint32_t done = VCALL(reader->source, 0xc, buf, count);
    if (done == count || reader->looping == 0) {
        return (int32_t)done;
    }
    VCALL(reader->source, 0x10);
    done += VCALL(reader->source, 0xc, done + buf, count - done);
    return (int32_t)done;
}

/* adjustor thunk that shifts this by the displacement at [this-4], then jumps to PcmReader_GetDurationMs */
GAME_FN(0x4922f0, THISCALL, uint32_t, PcmReader_GetDurationMsThunk, (uint8_t *self)) {
    return CALL(PcmReader_GetDurationMs, self - *(uint32_t *)(self - 4));
}

/* duration in milliseconds: the complete reader's byte size, times 1000, over the format's bytes per second */
GAME_FN(0x492300, THISCALL, uint32_t, PcmReader_GetDurationMs, (uint8_t *self)) {
    uint32_t vbtable = FIELD(uint32_t, self, -0x14);
    int32_t to_complete = FIELD(int32_t, vbtable, 4);
    uint8_t *reader = self + to_complete - 0x14;
    uint32_t size = VCALL(reader, READER_GET_SIZE);
    WaveFormat *format = FIELD(WaveFormat *, self, -0x10);
    uint64_t scaled = (uint64_t)size * 1000u;
    return (uint32_t)(scaled / format->bytes_per_second);
}

/* adjusts the this pointer by the vtordisp stored just before it, then tail-calls PcmReader_GetPositionMs */
GAME_FN(0x492340, THISCALL, uint32_t, PcmReader_GetPositionMsThunk, (void *self)) {
    uint32_t vtordisp = *(uint32_t *)((uint8_t *)self - 4);
    return CALL(PcmReader_GetPositionMs, (uint8_t *)self - vtordisp);
}

/* position of the source, times 1000, over the format's bytes per second */
GAME_FN(0x492350, THISCALL, uint32_t, PcmReader_GetPositionMs, (uint8_t *self)) {
    void *source = FIELD(void *, self, -0xc);
    uint32_t position = VCALL(source, 0x18);
    WaveFormat *format = FIELD(WaveFormat *, self, -0x10);
    uint64_t scaled = (uint64_t)position * 1000u;
    return CALL(Crt_DivideU64, (uint32_t)scaled, (uint32_t)(scaled >> 32), format->bytes_per_second, 0u);
}

/* thiscall thunk for the PcmReader base, for a virtual base the this comes from its vbtable */
GAME_FN(0x492380, THISCALL, uint32_t, PcmReader_SeekThunk, (uint8_t *self, uint32_t position))
{
    guest_shift(8);   /* a jmp */
    return CALL_THIS(AT_PcmReader_Seek, self - FIELD(uint32_t, self, -4), position);
}

/* forwards the register argument to the source's vtable 0x10 method and the stack argument to its 0x14 method,
   with the vtable pointer left in EDX as in the original */
GAME_FN(0x492390, FASTCALL, uint8_t, PcmReader_Seek, (void *self, uint32_t arg_edx, uint32_t arg_stack)) {
    void *source = FIELD(void *, self, -0xc);
    uint32_t *vtbl = *(uint32_t **)source;
    CALL_FAST(vtbl[4], source, arg_edx);
    source = FIELD(void *, self, -0xc);
    vtbl = *(uint32_t **)source;
    CALL_FAST(vtbl[5], source, (uint32_t)vtbl, arg_stack);
    return 1;
}

/* Returns the old value. */
GAME_FN(0x4923b0, THISCALL, uint8_t, AudioReader_SetLooping, (uint8_t *self, uint8_t value)) {
    uint8_t old = FIELD(uint8_t, self, -8);
    FIELD(uint8_t, self, -8) = value;
    return old;
}

/* returns the format pointer of the complete reader, read through an adjusted this */
GAME_FN(0x4923c0, THISCALL, uint32_t, PcmReader_GetWaveFormat, (void *self)) {
    uint32_t vtordisp = *(uint32_t *)((uint8_t *)self - 4);
    uint8_t *reader = (uint8_t *)self - vtordisp;
    return FIELD(uint32_t, reader, -0x10);
}

/* tail-calls the source's vtable 0x20 method through an adjusted this, or returns 0 without a source */
GAME_FN(0x4923e0, THISCALL, uint32_t, PcmReader_GetSize, (uint8_t *self)) {
    uint8_t *reader = self - *(int32_t *)(self - 4);
    void *source = FIELD(void *, reader, -0xc);
    if (source == NULL) return 0;
    return VCALL(source, 0x20);
}

/* bytes for a number of seconds: block align times samples per second, times the seconds */
GAME_FN(0x492400, THISCALL, uint32_t, PcmReader_SecondsToBytes, (void *self, int32_t scale)) {
    uint8_t *reader = (uint8_t *)self - *(uint32_t *)((uint8_t *)self - 4);
    WaveFormat *format = FIELD(WaveFormat *, reader, -0x10);
    return format->block_align * format->samples_per_second * (uint32_t)scale;
}

/* Whole seconds only. */
GAME_FN(0x492430, THISCALL, int32_t, PcmReader_MsToBytes, (uint8_t *self, int32_t ms)) {
    uint8_t *reader = self - *(int32_t *)(self - 4);
    WaveFormat *format = FIELD(WaveFormat *, reader, -0x10);
    return ms / 1000 * (int32_t)format->bytes_per_second;
}

/* 64 by 32 bit unsigned division, done bit by bit since the 32-bit build has no instruction for it */
static void div_u64_u32(uint32_t n_hi, uint32_t n_lo, uint32_t divisor, uint32_t *q_hi, uint32_t *q_lo)
{
    uint32_t rem = 0;
    uint32_t hi = 0;
    uint32_t lo = 0;

    for (int i = 63; i >= 0; --i) {
        uint32_t bit = i >= 32 ? (n_hi >> (i - 32)) & 1u : (n_lo >> i) & 1u;
        uint32_t shifted = (rem << 1) | bit;
        uint32_t qbit = 0;

        if ((rem >> 31) != 0 || shifted >= divisor) {
            shifted -= divisor;
            qbit = 1u;
        }

        rem = shifted;
        hi = (hi << 1) | (lo >> 31);
        lo = (lo << 1) | qbit;
    }

    *q_hi = hi;
    *q_lo = lo;
}

/* Turns a byte position into milliseconds: bytes * 1000 / bytes per second. */
GAME_FN(0x492470, THISCALL, uint64_t, PcmReader_BytesToMs, (uint32_t self, uint32_t bytes))
{
    /* this is the reader's virtual base at the end of the object; the vbtable just before it leads back */
    uint32_t reader = self - *(const uint32_t *)(self - 4);
    WaveFormat *format = *(WaveFormat **)((uint8_t *)reader - 0x10);
    uint32_t bytes_per_second = format->bytes_per_second;

    uint32_t low = (bytes & 0xFFFFu) * 1000u;
    uint32_t high = (bytes >> 16) * 1000u;
    uint32_t n_lo = low + ((high & 0xFFFFu) << 16);
    uint32_t n_hi = (high >> 16) + (n_lo < low);

    uint32_t q_hi;
    uint32_t q_lo;
    div_u64_u32(n_hi, n_lo, bytes_per_second, &q_hi, &q_lo);
    return ((uint64_t)q_hi << 32) | (uint64_t)q_lo;
}

GAME_EMPTY_INIT(0x4924b0, PcmReader_StaticInitExit)
