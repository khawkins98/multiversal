#include <URLAccess.h>

#define CHECK(name, expression) typedef char name[(expression) ? 1 : -1]
CHECK(state_width, sizeof(URLState) == 4);
CHECK(flags_width, sizeof(URLOpenFlags) == 4);
CHECK(mask_width, sizeof(URLEventMask) == 4);
CHECK(state_unsigned, (URLState)-1 > 0);
CHECK(flags_unsigned, (URLOpenFlags)-1 > 0);
CHECK(mask_unsigned, (URLEventMask)-1 > 0);
CHECK(status_signed, (OSStatus)-1 < 0);
CHECK(size_signed, (Size)-1 < 0);
CHECK(status_width, sizeof(OSStatus) == 4);
CHECK(size_width, sizeof(Size) == 4);
CHECK(reference_width, sizeof(URLReference) == 4);
CHECK(buffer_state, kURLDataAvailableState == 21);
CHECK(complete_state, kURLCompletedState == 9);
CHECK(upload_flag, kURLUploadFlag == 32);

#ifdef REJECT_OPAQUE
CHECK(reference_is_opaque, sizeof(*((URLReference)0)) > 0);
#endif

/* Address checks require every signature without making a network request. */
OSStatus (*volatile new_reference)(const char *, URLReference *) = URLNewReference;
OSStatus (*volatile open_reference)(URLReference, FSSpec *, URLOpenFlags, URLNotifyUPP,
                          URLEventMask, void *) = URLOpen;
OSStatus (*volatile idle_reference)(void) = URLIdle;
OSStatus (*volatile available_data)(URLReference, Size *) = URLGetDataAvailable;
OSStatus (*volatile get_buffer)(URLReference, void **, Size *) = URLGetBuffer;
OSStatus (*volatile release_buffer)(URLReference, void *) = URLReleaseBuffer;
OSStatus (*volatile get_state)(URLReference, URLState *) = URLGetCurrentState;
OSStatus (*volatile get_error)(URLReference, OSStatus *) = URLGetError;
OSStatus (*volatile abort_reference)(URLReference) = URLAbort;
OSStatus (*volatile dispose_reference)(URLReference) = URLDisposeReference;
#ifdef REJECT_SIGNATURE
OSStatus (*wrong_size)(URLReference, uint32_t *) = URLGetDataAvailable;
#endif

/* Volatile reads keep every import in the final PEF without executing it. */
int main(void)
{
    return !new_reference || !open_reference || !idle_reference ||
           !available_data || !get_buffer || !release_buffer || !get_state ||
           !get_error || !abort_reference || !dispose_reference;
}
