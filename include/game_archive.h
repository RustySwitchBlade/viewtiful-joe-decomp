#ifndef GAME_ARCHIVE_H
#define GAME_ARCHIVE_H

#include "types.h"

/*
 * Header of a loaded data/*.dat file, as read by fn_800E1464 and fn_800E14C0. An id maps to
 * entry (id - 2) / 2. Offsets are from the start of the file or a caller's base address.
 */
typedef struct GameArchiveEntry {
    u32 offset;
    u32 size;
} GameArchiveEntry;

typedef struct GameArchive {
    u32 count;
    u32 count4;
    GameArchiveEntry entries[1];
} GameArchive;

#endif
