/* Based on assets/ldscript.lcf of github.com/encounter/decomp-toolkit (MIT or Apache-2.0), changed for this game. */
MEMORY
{
    text : origin = $ORIGIN
}

SECTIONS
{
    GROUP:
    {
        $SECTIONS
        .stack ALIGN(0x100):{}
    } > text

    _stack_end = $LAST_SECTION_SYMBOL + SIZEOF($LAST_SECTION_NAME);
    _stack_addr = (_stack_end + $STACKSIZE + 0x7) & ~0x7;
    // The game was linked without a separate debugger stack; the original __ArenaLo is 0x20
    // past the stack top, rounded down to 32 bytes
    _db_stack_addr = _stack_addr;
    _db_stack_end = _stack_addr;
    __ArenaLo = (_stack_addr + 0x20) & ~0x1f;
    __ArenaHi = $ARENAHI;

    /* ProDG's linker resolves every small-data relocation (.sdata2 included) against
       r13/_SDA_BASE_. Give .sdata2 the same base so mwld computes the same offsets;
       tools/prodg_sda_fixup.py then swaps the r2 base register it emits for r13. */
    _SDA2_BASE_ = _SDA_BASE_;

    /* The GX write-gather FIFO. Game code writes vertices to it through the SDK's
       GXWGFifo symbol, so the compiler knows those stores cannot alias game data. */
    GXWGFifo = 0xCC008000;
}

FORCEACTIVE
{
    $FORCEACTIVE
}
