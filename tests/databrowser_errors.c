#include <DataBrowser.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(errDataBrowserNotConfigured==-4970 && errDataBrowserItemNotFound==-4971,"configuration and item errors");
CHECK(errDataBrowserPropertyNotFound==-4972 && errDataBrowserInvalidPropertyPart==-4973,"property lookup and part errors");
CHECK(errDataBrowserInvalidPropertyData==-4974 && errDataBrowserItemNotAdded==-4975,"property data and population errors");
CHECK(errDataBrowserPropertyNotSupported==-4979,"unsupported property error");
OSStatus unsupported_property(void){return errDataBrowserPropertyNotSupported;}
