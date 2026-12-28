/* Original fixtures from public Apple reference facts and MIT types. */
#include <Files.h>
#include <stddef.h>
#define CHECK(n,e) typedef char n[(e)?1:-1]
CHECK(wide_size, sizeof(UnsignedWide)==8);
CHECK(wide_hi, offsetof(UnsignedWide,hi)==0);
CHECK(wide_lo, offsetof(UnsignedWide,lo)==4);
struct volume_alignment_probe { char byte; XVolumeParam volume; };
CHECK(volume_alignment, offsetof(struct volume_alignment_probe,volume)==2);
CHECK(volume_size, sizeof(XVolumeParam)==138);
CHECK(version_offset, offsetof(XVolumeParam,ioXVersion)==24);
CHECK(index_offset, offsetof(XVolumeParam,ioVolIndex)==28);
CHECK(bitmap_offset, offsetof(XVolumeParam,ioVBitMap)==42);
CHECK(alloc_offset, offsetof(XVolumeParam,ioAllocPtr)==44);
CHECK(block_size_offset, offsetof(XVolumeParam,ioVAlBlkSiz)==48);
CHECK(finder_offset, offsetof(XVolumeParam,ioVFndrInfo)==90);
CHECK(total_offset, offsetof(XVolumeParam,ioVTotalBytes)==122);
CHECK(free_offset, offsetof(XVolumeParam,ioVFreeBytes)==130);
#ifndef LINK_CALLS_ONLY
OSErr (pascal * volatile extended_volume_signature)(XVolumeParamPtr) = PBXGetVolInfoSync;
#ifdef REJECT_WIDE_RETURN
OSStatus (pascal *bad)(XVolumeParamPtr) = PBXGetVolInfoSync;
#endif
#ifdef REJECT_CONST_INPUT
OSErr (pascal *bad)(const XVolumeParam *) = PBXGetVolInfoSync;
#endif
#endif
OSErr extended_volume_call(XVolumeParamPtr pb) {
    return PBXGetVolInfoSync(pb);
}
int main(void) {
    static XVolumeParam pb;
    OSErr direct = extended_volume_call(&pb);
#ifndef LINK_CALLS_ONLY
    return direct | extended_volume_signature(&pb);
#else
    return direct;
#endif
}
