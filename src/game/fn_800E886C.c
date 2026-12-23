#include "movie.h"

void OSReport(const char* format, ...);

void fn_800E886C(s32 result, MovieReader* reader) {
    MovieReadBlock* block;
    if (result != reader->readLength) {
        OSReport("DvdRead Callback : ");
        switch (result) {
        case -1:
            OSReport("FATAL ERROR\n");
            break;
        case -2:
            OSReport("IGNORED\n");
            break;
        case -3:
            OSReport("CANCELED\n");
            break;
        default:
            OSReport("Unknown %d\n", result);
            break;
        }
        fn_800E8A34(reader);
        return;
    }
    block = &reader->blocks[reader->fillIndex];
    block->savedOffset = 0;
    block->flags = 1;
    block->offset = 0;
    reader->readPosition += reader->readLength;
    reader->fillIndex = (reader->fillIndex + 1) % reader->blockCount;
    if (reader->readPosition < reader->fileLength) {
        fn_800E87B4(reader);
    } else {
        fn_800E8A34(reader);
    }
}
