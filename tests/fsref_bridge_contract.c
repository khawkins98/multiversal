#include <Files.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(sizeof(FSRef)==80,"opaque 80-byte File Manager reference");
static OSErr (*volatile bridge)(const FSSpec*,FSRef*)=FSpMakeFSRef;
int main(void){return bridge==0;}
