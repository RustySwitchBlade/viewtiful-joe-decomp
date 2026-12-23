#include "movie.h"

int DVDFastOpen(s32 entry, void* file);

int fn_800E8700(MovieReader* reader) {
    if (!DVDFastOpen(reader->entry, reader)) {
        return 0;
    }
    reader->flags |= 1;
    reader->fileLength = *(u32*)&reader->fileInfo[0x34];
    return 1;
}
