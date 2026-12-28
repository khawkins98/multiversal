#include <CoreFoundation.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(sizeof(CFStringRef)==4 && sizeof(CFAllocatorRef)==4 && sizeof(CFTypeRef)==4,"opaque object pointers");
CHECK(sizeof(CFStringEncoding)==4,"32-bit string encoding");
CHECK(kCFStringEncodingMacRoman==0 && kCFStringEncodingUTF8==0x08000100,"documented encodings");
static CFStringRef (*volatile create_string)(CFAllocatorRef,const char*,CFStringEncoding)=CFStringCreateWithCString;
static void (*volatile release_object)(CFTypeRef)=CFRelease;
void create_and_release(const char *text){
 CFStringRef string=create_string(0,text,kCFStringEncodingUTF8);
 if(string) release_object(string);
}
int main(void){return create_string==0 || release_object==0;}
