/* Public Control Manager table: Appearance button uses CDEF 23, variant 0. */
#include <Multiverse.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(kControlPushButtonProc == 16 * 23, "Appearance push button definition");
CHECK((int)kControlPushButtonProc != (int)pushButProc, "Legacy and Appearance definitions differ");
short appearanceButtonDefinition(void) { return kControlPushButtonProc; }
int main(void) { return appearanceButtonDefinition() != 368; }
