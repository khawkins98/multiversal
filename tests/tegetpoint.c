/* Compile against newly generated headers, without a local override.
   Inspect native calling sequences; this is not a guest runtime test. */
#include <Multiverse.h>

Point point_at(INTEGER offset, TEHandle text)
{
    return TEGetPoint(offset, text);
}
