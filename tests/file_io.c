/* Compile as C and C++ with generated headers for both targets.
   Link callers to check inline calls and address-taken library definitions. */
#include <Multiverse.h>

static __typeof__(&FSRead) volatile read_proc = &FSRead;
static __typeof__(&FSWrite) volatile write_proc = &FSWrite;

OSErr file_io_read_direct(INTEGER ref, LONGINT *count, void *buffer)
{
    return FSRead(ref, count, buffer);
}

OSErr file_io_read_indirect(INTEGER ref, LONGINT *count, void *buffer)
{
    return read_proc(ref, count, buffer);
}

OSErr file_io_write_direct(INTEGER ref, LONGINT *count, const void *buffer)
{
    return FSWrite(ref, count, buffer);
}

OSErr file_io_write_indirect(INTEGER ref, LONGINT *count, const void *buffer)
{
    return write_proc(ref, count, buffer);
}
