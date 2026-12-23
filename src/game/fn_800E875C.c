#include "movie.h"

int DVDGetCommandBlockStatus(void* file);

int fn_800E875C(MovieReader* reader) {
    if (!(reader->flags & 1)) return 0;
    if (DVDGetCommandBlockStatus(reader) != 0) return 1;
    fn_800E87B4(reader);
    return 1;
}
