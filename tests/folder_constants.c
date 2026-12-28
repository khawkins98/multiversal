/* Original checks from public Apple Folder Manager reference facts. */
#include <Folders.h>
#define CHECK(n,e) typedef char n[(e)?1:-1]
CHECK(system_disk, kOnSystemDisk == -32768L);
CHECK(documents_type, kDocumentsFolderType == 0x646f6373UL);
OSErr lookup_documents(int16_t *volume, int32_t *directory) {
    return FindFolder(kOnSystemDisk, kDocumentsFolderType, false, volume, directory);
}
int main(void) { int16_t volume; int32_t directory; return lookup_documents(&volume, &directory); }
