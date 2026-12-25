/* std::exception and the logic errors built on it (length_error LengthError_Vtable, logic_error LogicError_Vtable, out_of_range OutOfRange_Vtable) */
#pragma once
#include "std.h"

typedef struct Exception {
    uint32_t vtbl;              /* 0x00 */
    char *message;              /* 0x04 */
    uint32_t owns_message;      /* 0x08 */
} Exception;
_Static_assert(sizeof(Exception) == 0x0c, "Exception");

/* length_error and out_of_range have the same layout */
typedef struct LogicError {
    Exception base;             /* 0x00 */
    String text;                /* 0x0c */
} LogicError;
_Static_assert(sizeof(LogicError) == 0x1c, "LogicError");
_Static_assert(offsetof(LogicError, text) == 0x0c, "LogicError.text");

enum { EXCEPTION_DELETE = 0x00, EXCEPTION_WHAT = 0x04, LOGIC_ERROR_THROW_COPY = 0x08 };
