#include "movie.h"
#include "movie_memory.h"

void fn_800E8CF0(MovieHeap* heap, void* end) {
    register MovieHeap* originalHeap __asm__("r30") = heap;
    fn_800E8D88(heap, end);
    lbl_803381DC = fn_800E8D38;
    lbl_803381E0 = fn_800E8D60;
    lbl_803381E4 = originalHeap;
}
