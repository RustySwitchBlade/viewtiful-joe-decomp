#include "movie.h"

void fn_800E8690(MovieReader* reader) {
    if (reader->blocks) {
        lbl_803381E0(reader->blocks);
    }
    if (reader->buffer) {
        lbl_803381E0(reader->buffer);
    }
    if (reader) {
        lbl_803381E0(reader);
    }
}
