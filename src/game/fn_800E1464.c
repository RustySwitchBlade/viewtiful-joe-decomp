#include "game_archive.h"

/* Finds the entry for `id` in an archive whose data follows its header: returns the entry's address and
 * stores its size, or returns NULL and stores 0 if there is no such entry.
 */
void* fn_800E1464(GameArchive* archive, u32 id, u32* outSize) {
    u32 unused;
    u32 index = (id - 2) >> 1;

    if (outSize == NULL) {
        outSize = &unused;
    }
    if (archive->count <= index) {
        *outSize = 0;
        return NULL;
    }
    *outSize = archive->entries[index].size;
    return (u8*)archive + archive->entries[index].offset;
}
