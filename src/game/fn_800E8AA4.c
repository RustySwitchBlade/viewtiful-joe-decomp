#include "movie.h"

void fn_800E8AA4(MovieReader* reader) {
    u32 i;
    MovieReadBlock* block;
    reader->consumedIndex = reader->bufferedIndex;
    block = reader->blocks;
    for (i = 0; i < reader->blockCount; i++, block++) {
        if (block->flags & 1) {
            block->flags &= 0xFFFFFFFD;
            block->offset = block->savedOffset;
        }
    }
}
