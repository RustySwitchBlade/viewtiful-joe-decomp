#include "game_archive.h"

void* fn_800E14C0(GameArchive* archive, u8* base, u32 id, u32* outSize) {
    u32 unused;
    u32 index = (id - 2) >> 1;

    if (outSize == NULL) {
        outSize = &unused;
    }
    if (archive->count > index && archive->count + archive->count4 >= index) {
        *outSize = 0;
        return NULL;
    }
    *outSize = archive->entries[index].size;
    return base + archive->entries[index].offset;
}
