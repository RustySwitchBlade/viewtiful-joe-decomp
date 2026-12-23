#include "dolphin/os/OSAlloc.h"
#include "dolphin/os/OS.h"

#define ALIGNMENT  32
#define MINOBJSIZE 64

#define HEADERSIZE 32

#define InRange(addr, start, end) ((u8*)(start) <= (u8*)(addr) && (u8*)(addr) < (u8*)(end))
#define OFFSET(addr, align)       (((u32)(addr) & ((align)-1)))

static OSHeapCell* DLInsert(OSHeapCell* list, OSHeapCell* child) {
    OSHeapCell* prev = NULL;
    OSHeapCell* next = list;

    for (; next != NULL; prev = next, next = next->next) {
        if ((char*)child <= (char*)next) {
            break;
        }
    }

    child->next = next;
    child->prev = prev;

    if (next != NULL) {
        next->prev = child;

        if ((char*)child + child->size == (char*)next) {
            child->size += next->size;
            next = next->next;
            child->next = next;
            if (next != NULL) {
                next->prev = child;
            }
        }
    }

    if (prev != NULL) {
        prev->next = child;

        if ((char*)prev + prev->size == (char*)child) {
            prev->size += child->size;
            prev->next = next;
            if (next != NULL) {
                next->prev = prev;
            }
        }

        return list;
    } else {
        return child;
    }
}

inline OSHeapCell* DLExtract(OSHeapCell* list, OSHeapCell* child) {
    if (child->next != NULL) {
        child->next->prev = child->prev;
    }

    if (child->prev == NULL) {
        return child->next;
    }

    child->prev->next = child->next;
    return list;
}

static OSHeapDescriptor* HeapArray;

static inline void* DLAddFront(OSHeapCell* neighbor, OSHeapCell* cell)
{
    cell->next = neighbor;
    cell->prev = NULL;
    if (neighbor != NULL)
        neighbor->prev = cell;
    return cell;
}

void* OSAllocFromHeap(OSHeapHandle heap, u32 size)
{
    OSHeapDescriptor* hd = &HeapArray[heap];
    s32 sizeAligned = OSRoundUp32B(ALIGNMENT + size);
    OSHeapCell* cell;
    OSHeapCell* oldTail;
    u32 leftoverSpace;

    // find first cell with enough capacity
    for (cell = hd->free; cell != NULL; cell = cell->next) {
        if (sizeAligned <= (s32)cell->size)
            break;
    }
    if (cell == NULL)
        return NULL;

    leftoverSpace = cell->size - sizeAligned;
    if (leftoverSpace < MINOBJSIZE) {
        // remove this cell from the free list
        hd->free = DLExtract(hd->free, cell);
    } else {
        // remove this cell from the free list and make a new cell out of the
        // remaining space
        OSHeapCell* newcell = (void*)((u8*)cell + sizeAligned);
        cell->size               = sizeAligned;
        newcell->size            = leftoverSpace;
        newcell->prev            = cell->prev;
        newcell->next            = cell->next;
        if (newcell->next != NULL)
            newcell->next->prev = newcell;
        if (newcell->prev != NULL)
            newcell->prev->next = newcell;
        else
            hd->free = newcell;
    }

    // add the cell to the beginning of the allocated list
    hd->allocated = DLAddFront(hd->allocated, cell);

    return (u8*)cell + ALIGNMENT;
}

void OSFreeToHeap(OSHeapHandle handle, void* ptr) {
    OSHeapDescriptor* hd = &HeapArray[handle];
    OSHeapCell* cell = (OSHeapCell*)((char*)ptr - sizeof(OSHeapCell));
    hd->allocated = DLExtract(hd->allocated, cell);
    hd->free = DLInsert(hd->free, cell);
}

volatile s32 __OSCurrHeap = -1;

s32 OSSetCurrentHeap(OSHeapHandle handle) {
    s32 old = __OSCurrHeap;
    __OSCurrHeap = handle;
    return old;
}

static s32 NumHeaps;

static void* ArenaStart;

static void* ArenaEnd;

void* OSInitAlloc(void* lo, void* hi, s32 maxHeaps) {
    u32 totalSize = maxHeaps * sizeof(OSHeapDescriptor);
    int i;

    HeapArray = lo;
    NumHeaps = maxHeaps;

    for (i = 0; i < NumHeaps; i++) {
        OSHeapDescriptor* hd = &HeapArray[i];
        hd->size = -1;
        
        hd->free = hd->allocated = NULL;
    }

    __OSCurrHeap = -1;

    lo = (u8*)HeapArray + totalSize;
    lo = OSRoundUpPtr(lo, 0x20);

    ArenaStart = lo;
    ArenaEnd = OSRoundDownPtr(hi, 0x20);

    return ArenaStart;
}

OSHeapHandle OSCreateHeap(void* start, void* end) {
    int i;
    OSHeapCell* cell = OSRoundUpPtr(start, 0x20);
    end = OSRoundDownPtr(end, 0x20);

    for (i = 0; i < NumHeaps; i++) {
        OSHeapDescriptor* hd = &HeapArray[i];

        if (hd->size < 0) {
            hd->size = (u8*)end - (u8*)cell;
            cell->prev = NULL;
            cell->next = NULL;
            cell->size = hd->size;
            hd->free = cell;
            hd->allocated = NULL;
            return i;
        }
    }

    return -1;
}

void OSDestroyHeap(OSHeapHandle heap) {
    OSHeapDescriptor* hd;
    long size;

    hd = &HeapArray[heap];
    
    hd->size = -1;
}

// The linker strips OSCheckHeap and OSDumpHeap, but this game keeps their strings in .data,
// so they're force-active objects here.
#pragma push
#pragma force_active on
static char CheckHeap0[] = "OSCheckHeap: Failed HeapArray in %d";
static char CheckHeap1[] = "OSCheckHeap: Failed 0 <= heap && heap < NumHeaps in %d";
static char CheckHeap2[] = "OSCheckHeap: Failed 0 <= hd->size in %d";
static char CheckHeap3[] = "OSCheckHeap: Failed hd->allocated == NULL || hd->allocated->prev == NULL in %d";
static char CheckHeap4[] = "OSCheckHeap: Failed InRange(cell, ArenaStart, ArenaEnd) in %d";
static char CheckHeap5[] = "OSCheckHeap: Failed OFFSET(cell, ALIGNMENT) == 0 in %d";
static char CheckHeap6[] = "OSCheckHeap: Failed cell->next == NULL || cell->next->prev == cell in %d";
static char CheckHeap7[] = "OSCheckHeap: Failed MINOBJSIZE <= cell->size in %d";
static char CheckHeap8[] = "OSCheckHeap: Failed OFFSET(cell->size, ALIGNMENT) == 0 in %d";
static char CheckHeap9[] = "OSCheckHeap: Failed 0 < total && total <= hd->size in %d";
static char CheckHeap10[] = "OSCheckHeap: Failed hd->free == NULL || hd->free->prev == NULL in %d";
static char CheckHeap11[] = "OSCheckHeap: Failed cell->next == NULL || (char*) cell + cell->size < (char*) cell->next in %d";
static char CheckHeap12[] = "OSCheckHeap: Failed total == hd->size in %d";
static char DumpHeap13[] = "\nOSDumpHeap(%d):\n";
static char DumpHeap14[] = "--------Inactive\n";
static char DumpHeap15[] = "addr\tsize\t\tend\tprev\tnext\n";
static char DumpHeap16[] = "--------Allocated\n";
static char DumpHeap17[] = "%x\t%d\t%x\t%x\t%x\n";
static char DumpHeap18[] = "--------Free\n";
#pragma pop

// custom macro for OSCheckHeap
#define ASSERTREPORT(line, cond, msg) \
    if (!(cond)) { OSReport(msg, line); return -1; }

long OSCheckHeap(OSHeapHandle heap) {
    OSHeapDescriptor* hd;
    OSHeapCell* cell;
    long total = 0;
    long free = 0;

    ASSERTREPORT(0x37D, HeapArray, CheckHeap0);
    ASSERTREPORT(0x37E, 0 <= heap && heap < NumHeaps, CheckHeap1);
    hd = &HeapArray[heap];
    ASSERTREPORT(0x381, 0 <= hd->size, CheckHeap2);
    
    ASSERTREPORT(0x383, hd->allocated == NULL || hd->allocated->prev == NULL, CheckHeap3);

    for(cell = hd->allocated; cell; cell = cell->next) {
        ASSERTREPORT(0x386, InRange(cell, ArenaStart, ArenaEnd), CheckHeap4);
        ASSERTREPORT(0x387, OFFSET(cell, ALIGNMENT) == 0, CheckHeap5);
        ASSERTREPORT(0x388, cell->next == NULL || cell->next->prev == cell, CheckHeap6);
        ASSERTREPORT(0x389, MINOBJSIZE <= cell->size, CheckHeap7);
        ASSERTREPORT(0x38A, OFFSET(cell->size, ALIGNMENT) == 0, CheckHeap8);
        total += cell->size;
        ASSERTREPORT(0x38D, 0 < total && total <= hd->size, CheckHeap9);
    }

    
    ASSERTREPORT(0x395, hd->free == NULL || hd->free->prev == NULL, CheckHeap10); 
    
    for(cell = hd->free; cell; cell = cell->next) {
        ASSERTREPORT(0x398, InRange(cell, ArenaStart, ArenaEnd), CheckHeap4);
        ASSERTREPORT(0x399, OFFSET(cell, ALIGNMENT) == 0, CheckHeap5);
        ASSERTREPORT(0x39A, cell->next == NULL || cell->next->prev == cell, CheckHeap6);
        ASSERTREPORT(0x39B, MINOBJSIZE <= cell->size, CheckHeap7);
        ASSERTREPORT(0x39C, OFFSET(cell->size, ALIGNMENT) == 0, CheckHeap8);
        ASSERTREPORT(0x39D, cell->next == NULL || (char*) cell + cell->size < (char*) cell->next, CheckHeap11);
        total += cell->size;
        free = (cell->size + free);
        free -= HEADERSIZE;
        ASSERTREPORT(0x3A1, 0 < total && total <= hd->size, CheckHeap9);
    }
    ASSERTREPORT(0x3A8, total == hd->size, CheckHeap12);
    return free;
}

s32 OSReferentSize(void* ptr) {
    OSHeapCell* cell;

    cell = (void*)((u32)ptr - HEADERSIZE);
    return (long)((u32)cell->size - HEADERSIZE);
}

void OSDumpHeap(OSHeapHandle heap) {
    OSHeapDescriptor* hd;
    OSHeapCell* cell;

    OSReport(DumpHeap13, heap);
    hd = &HeapArray[heap];
    if (hd->size < 0) {
        OSReport(DumpHeap14);
        return;
    }

    OSReport(DumpHeap15);
    OSReport(DumpHeap16);

    for(cell = hd->allocated; cell; cell = cell->next) {
        OSReport(DumpHeap17, cell, cell->size, (char*)cell + cell->size, cell->prev, cell->next);
    }
    OSReport(DumpHeap18);
    for(cell = hd->free; cell; cell = cell->next) {
        OSReport(DumpHeap17, cell, cell->size, (char*)cell + cell->size, cell->prev, cell->next);
    }
}
