#include "movie.h"

int DVDClose(void* file);

int fn_800E8A34(MovieReader* reader) {
    int result;
    if (!(reader->flags & 1)) return 1;
    if (DVDClose(reader) == 0) {
        result = 0;
    } else {
        reader->flags &= 0xFFFFFFFE;
        result = 1;
    }
    return result;
}
