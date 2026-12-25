#include "../decomp.h"

typedef struct ExceptionRecord {
    uint32_t unknown_00[6];     /* 0x00 */
    uint32_t object;            /* 0x18  what was thrown */
} ExceptionRecord;

typedef struct TypeDescriptor {
    uint32_t unknown_00[2];     /* 0x00 */
    uint8_t name;               /* 0x08  first byte of the type's name */
} TypeDescriptor;

typedef struct CatchHandler {
    uint32_t adjectives;        /* 0x00  8 catches by reference */
    TypeDescriptor *type;       /* 0x04 */
    uint32_t object_offset;     /* 0x08  of the catch object in the frame */
} CatchHandler;

typedef struct CatchableType {
    uint32_t properties;        /* 0x00  1 is a plain value, 4 has a virtual base */
    uint32_t type;              /* 0x04 */
    int32_t cast[3];            /* 0x08  how to adjust the pointer */
    uint32_t size;              /* 0x14 */
    uint32_t copy_function;     /* 0x18 */
} CatchableType;

/* Puts the thrown object into the catch clause's variable: a reference, a byte copy or a copy constructor. */
GAME_FN(0x5c6aad, CDECLCALL, void, Exception_BuildCatchObject,
        (ExceptionRecord *record, uint32_t frame, CatchHandler *handler, CatchableType *caught)) {
    TypeDescriptor *type = handler->type;
    if (type == 0 || type->name == 0) {
        return;
    }
    uint32_t offset = handler->object_offset;
    if (offset == 0) {
        return;
    }
    uint32_t *target = (uint32_t *)(offset + frame + 0xc);

    if (*(uint8_t *)&handler->adjectives & 8) {
        if (CALL(Memory_IsReadable, record->object, 1) != 0 && CALL(Mem_IsWritable, target, 1) != 0) {
            uint32_t object = record->object;
            *target = object;
            *target = CALL(Exception_AdjustPointer, object, caught->cast);
            return;
        }
        CALL(Crt_Inconsistency);
        return;
    }

    if (*(uint8_t *)&caught->properties & 1) {
        if (CALL(Memory_IsReadable, record->object, 1) != 0 && CALL(Mem_IsWritable, target, 1) != 0) {
            uint32_t size = caught->size;
            uint32_t object = record->object;
            CALL(Mem_MoveBytes, target, object, size);
            if (caught->size != 4) {
                return;
            }
            uint32_t pointer = *target;
            if (pointer == 0) {
                return;
            }
            *target = CALL(Exception_AdjustPointer, pointer, caught->cast);
            return;
        }
        CALL(Crt_Inconsistency);
        return;
    }

    if (caught->copy_function == 0) {
        if (CALL(Memory_IsReadable, record->object, 1) != 0 && CALL(Mem_IsWritable, target, 1) != 0) {
            uint32_t size = caught->size;
            uint32_t object = record->object;
            uint32_t adjusted = CALL(Exception_AdjustPointer, object, caught->cast);
            CALL(Mem_MoveBytes, target, adjusted, size);
            return;
        }
        CALL(Crt_Inconsistency);
        return;
    }

    if (CALL(Memory_IsReadable, record->object, 1) != 0 &&
        CALL(Mem_IsWritable, target, 1) != 0 &&
        CALL(Memory_IsValidCodePointer, caught->copy_function) != 0) {
        if (*(uint8_t *)&caught->properties & 4) {
            uint32_t object = record->object;
            uint32_t adjusted = CALL(Exception_AdjustPointer, object, caught->cast);
            CALL_CDECL(0x5c3275, target, caught->copy_function, adjusted, 1);
        } else {
            uint32_t object = record->object;
            uint32_t adjusted = CALL(Exception_AdjustPointer, object, caught->cast);
            CALL_CDECL(0x5c326e, target, caught->copy_function, adjusted);
        }
        return;
    }
    CALL(Crt_Inconsistency);
}
