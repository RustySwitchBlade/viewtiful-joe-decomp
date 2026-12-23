#include "movie.h"


void fn_800E78F8(MovieHandle* handle) {
    if (handle) {
        fn_800E8690(handle->decoder);
        if (handle->buffer84) {
            lbl_803381E0(handle->buffer84);
        }
        if (handle->buffer88) {
            lbl_803381E0(handle->buffer88);
        }
        if (handle->bufferF4) {
            lbl_803381E0(handle->bufferF4);
        }
        if (handle->buffer98) {
            lbl_803381E0(handle->buffer98);
        }
        if (handle->bufferF8) {
            lbl_803381E0(handle->bufferF8);
        }
        if (handle->bufferFC) {
            lbl_803381E0(handle->bufferFC);
        }
        lbl_803381E0(handle);
    }
}
