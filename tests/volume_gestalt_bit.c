/* Original public-reference constant and feature-gate checks. */
#include <Gestalt.h>
#define CHECK(n,e) typedef char n[(e)?1:-1]
CHECK(extended_volume_bit_index, gestaltFSSupports2TBVols == 5);
CHECK(extended_volume_bit_mask, (1UL << gestaltFSSupports2TBVols) == 0x20UL);
Boolean supports_extended_volume(int32_t attributes) {
    return (attributes & (1UL << gestaltFSSupports2TBVols)) != 0;
}
