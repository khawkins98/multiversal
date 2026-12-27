/* Public one-argument Process Manager contract; independent of Apple headers. */
#include <Processes.h>

typedef pascal OSErr (*FrontProcessFunction)(ProcessSerialNumber *);
FrontProcessFunction front_process = GetFrontProcess;

OSErr query_front_process(ProcessSerialNumber *number)
{
    return GetFrontProcess(number);
}

/* Negative probes: each must fail in both languages when enabled. */
#ifdef PROCESS_FRONT_EXTRA_ARG
OSErr bad_front_process(ProcessSerialNumber *number)
{
    return GetFrontProcess(number, -1);
}
#endif
#ifdef PROCESS_FRONT_WRONG_POINTER
OSErr bad_front_pointer(void)
{
    int number;
    return GetFrontProcess(&number);
}
#endif
