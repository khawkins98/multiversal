/* Original checks derived from public Apple reference facts. */
#include <AEObjects.h>
#define CHECK(n,e) typedef char n[(e)?1:-1]

OSErr (pascal *create_object)(DescType, AEDesc *, DescType, AEDesc *, Boolean, AEDesc *) = CreateObjSpecifier;
#ifdef REJECT_SIGNATURE
OSErr (pascal *bad)(DescType, const AEDesc *, DescType, const AEDesc *, Boolean, AEDesc *) = CreateObjSpecifier;
#endif
int main(void) { return create_object == 0; }
