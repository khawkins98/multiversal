#include <Files.h>
#if defined(__cplusplus)
#define CHECK static_assert
#else
#define CHECK _Static_assert
#endif
CHECK(sizeof(FSIterator)==4,"opaque File Manager iterator pointer");
CHECK(sizeof(FSIteratorFlags)==4,"32-bit iterator options");
CHECK(sizeof(FSCatalogInfoBitmap)==4,"32-bit catalog field bitmap");
CHECK(sizeof(ItemCount)==4,"32-bit object count");
CHECK(sizeof(Boolean)==1,"byte container change flag");
CHECK(kFSIterateFlat==0 && kFSIterateSubtree==1 && kFSIterateDelete==2,"iterator options");
CHECK(kFSCatInfoNone==0 && errFSNoMoreItems==-1417,"no fields and enumeration end");
static OSErr (*volatile open_iterator)(const FSRef*,FSIteratorFlags,FSIterator*)=FSOpenIterator;
static OSErr (*volatile close_iterator)(FSIterator)=FSCloseIterator;
static OSErr (*volatile bulk)(FSIterator,ItemCount,ItemCount*,Boolean*,FSCatalogInfoBitmap,FSCatalogInfo*,FSRef*,FSSpecPtr,HFSUniStr255*)=FSGetCatalogInfoBulk;
/* This real call exercises all nine typed arguments while requesting only FSSpecs. */
OSErr catalog_specs(FSIterator iterator,ItemCount maximum,ItemCount *actual,FSSpec *specs){
 return bulk(iterator,maximum,actual,0,kFSCatInfoNone,0,0,specs,0);
}
int main(void){return open_iterator==0 || close_iterator==0 || bulk==0;}
