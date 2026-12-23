# Movie subsystem: MVPL player + Hudson HVQM4 codec

Status: evidence-based mapping, 2026-11-02; every player and codec function below is linked
since. The struct/function names are proposals derived from call sites, the Nintendo SDK
THP player, and the HVQM4 container layout.

## 1. Provenance evidence

Strings in `orig/GVJE08/sys/main.dol`:

| String | Meaning |
| --- | --- |
| `D:/NGC/redhot/prog/mvpl_sub.c` | Nintendo **MVPL** movie player, ported by Capcom |
| `D:/NGC/redhot/prog/movie.c` | Capcom's movie wrapper |
| `MvplSeqReadCrnt() Error !` | Capcom's renaming of the THP read-loop error |
| `DvdRead Callback : ` / `FATAL ERROR` / `IGNORED` / `CANCELED` | **verbatim** Nintendo `THPRead.c` callback text |
| `movie/title.h4m`, `movie/end.h4m`, `movie/vw.h4m`, `movie/pn03.h4m`, ... | movie files |

On-disc movie magic, read from the ISO at 0x3AA0xxxx and in the FST region:

```
48 56 51 4d 34 20 31 2e   "HVQM4 1."
35                        "5"
```

So the container/codec is **Hudson HVQM4 1.5**, not THP and not Capcom's own. `.h4m`
is the usual extension; HVQM4 is also used by Resident Evil 0 and Tales of Symphonia
(GC), and by Shrek: Extra Large as `.hvqm`.

Also present: `D:/NGC/redhot/prog/main.c`, `main_sub.c`, `aram.c`, `snd_seq2.cpp`.
Those are real TU boundaries (see `game_file_map.md`), not inferences.

Conclusion: **player shell = port of Nintendo's THP advanced player**, **codec =
licenced Hudson HVQM4 decoder**. Ring, state machine, DVD callback and buffer
ownership have a reference implementation; the decoder has a public format parser but
no public source.

## 2. Reference sources

- **HVQM4 container + audio**: vgmstream `src/meta/hvqm4.c`,
  `src/meta/hvqm4_streamfile.h`, `src/coding/` (`coding_HVQM4_IMA`,
  `layout_blocked_hvqm4`). Its header comments credit **hcs/Nisto's
  `h4m_audio_decode`**, which is the practical reference for the audio decoder.
- **THP player API and struct layouts**: `1superchip/ty-decomp`
  `include/Dolphin/thp/THPPlayer.h`, `THPRead.h`, `THPBuffer.h`
  (THPPlayer 0x1D0, read buffer 0xC, texture set 0x10, audio buffer 0xC).
- **THP manual** (archive.org, "Nintendo GameCube THP Library"): advanced player,
  three threads (read / video decode / audio decode), buffer counts.
- `doldecomp/melee`: `libs/dolphin/src/dolphin/thp/THPDec.c` and
  `src/melee/lb/lbmthp.c` (streaming THP player with a read ring).
- No file named `THPPlayer.c`/`THPRead.c` exists publicly, but the implementation is **not**
  missing: `zeldaret/tww` and `zeldaret/tp` carry the whole player inline in
  `src/d/actor/d_a_movie_player.cpp` (`daMP_THPPlayer*`, `__THPPlayerSetBuffer`,
  `__THPPlayerCalcNeedMemory`, `__THPReadFrameHeader`, the read/decode threads), with the
  player struct in `include/d/actor/d_a_movie_player.h` (`daMP_Player_c`: DVDFileInfo at
  0x00, THPHeader 0x3C, compInfo 0x6C, videoInfo 0x80, audioInfo 0x8C, thpWork 0x9C,
  `open`/`state`/`internalState` at 0xA0-0xA5, readBuffer[10] at 0x100).
- Caveat: Viewtiful Joe's handle (0x140) is a simplified, single-threaded rewrite with a
  different buffer scheme and an HVQM4 container, so the THP code is a guide to *shape*
  (alignment via `ALIGN_NEXT(x, 32)`, sequential pointer bumps, state machine order), not
  a source to copy. `fn_800E7BE8`/`fn_800E7E6C`/`fn_800E80D8` remain VJ-specific.

## 3. What was kept and what was rewritten

| Nintendo THP player | Viewtiful Joe |
| --- | --- |
| `OSMessageQueue` of 10 free/read buffers + reader thread | heap ring of `blockCount` blocks, `fillIndex`/`bufferedIndex`/`consumedIndex` |
| `THPReadBuffer` 0xC: `ptr`, `frameNumber`, `isValid` | `MovieReadBlock` 0x10: `buffer`, `flags`, `savedOffset`, `offset` |
| queued frames handed over by message | byte-stream reads that may span blocks (`fn_800E8AF4`) |
| no rewind | offsets saved/restored per pass (`fn_800E8AA4` begin, `fn_800E8C98` commit) |
| THP YUV decode (`THPDec.c`) | HVQM4 decoder and helpers at `0x801EF968..0x801F5554` |
| THP audio (DSP ADPCM per frame) | HVQM4 IMA audio, block layout |
| `THPPlayer` 0x1D0 | `MovieHandle` 0x140 |

The queue removal is why this code does not line up with the SDK source instruction
by instruction: it is a rewrite, not a copy.

## 4. Container header (confirmed against vgmstream)

`fn_800E7A64` reads 0x44 bytes into `handle + 0x0C`, i.e. the HVQM4 header at
`handle + 0x0C + H` for header offset `H`:

| H | Handle | HVQM4 field | Used by |
| --- | --- | --- | --- |
| 0x00 | 0x0C | `"HVQM4 1."` magic + version | — |
| 0x10 | 0x1C | header_size = 0x44 | — |
| 0x14 | 0x20 | body_size | — |
| 0x18 | 0x24 | block count | — |
| 0x1C | 0x28 | **video frame count** | `frameCount`, prep-finish target |
| 0x20 | 0x2C | audio frame count | — |
| 0x24 | 0x30 | frame interval | — |
| 0x28 | 0x34 | max video frame size | video stream buffer alloc |
| 0x2C | 0x38 | max SP packets | — |
| 0x30 | 0x3C | max audio frame size | audio stream buffer alloc |
| 0x34 | 0x40 | `{u16 width, u16 height, u8 h_sampling, u8 v_sampling}` | copied into decoder ctx |
| 0x38 | 0x44 | video_mode / user_defined | — |
| 0x3C | 0x48 | audio_format | passed to audio decoder |
| 0x40 | 0x4C | sample rate (0 => no audio) | `sampleRate`; `flags |= 4` |
| 0x44 | 0x50 | end of header | first per-frame subheader lands here |

`handle + 0x58` is past the header; the counter that wraps on it is game state, not
an HVQM4 field.

Frame payload, observed in `fn_800E7E04` / `fn_800E7E6C`:

```
frame
  +0x00 0x14-byte per-frame subheader          (fn_800E7E04)
  chunk
    0x00 u16 type (1 = video, else audio)
    0x04 u32 length
    0x08 u32 subheader length
    0x0C payload (length - 4)
```

## 5. Struct mapping

### MovieHandle (0x140) <-> THPPlayer (0x1D0)

| Offset | Current name | THP analogue | Note |
| --- | --- | --- | --- |
| 0x00 | `decoder` | `mFileInfo` (inline 0x3C) | here a **pointer** to MovieReader |
| 0x08 | `state`, `flags` | `mState` / play flags | 0 prep, 1 prepared, 2 play |
| 0x0C..0x4F | (header) | `mHeader`/`mCompInfo`/`mVideoInfo`/`mAudioInfo` | 0x44-byte HVQM4 header |
| 0x28 | `frameCount` | `mTotalFrame` | |
| 0x34/0x3C | (unnamed) | — | max video / audio frame size |
| 0x40 | (unnamed) | `mVideoInfo` | size + sampling |
| 0x48 | (unnamed) | `mAudioInfo` | audio format |
| 0x4C | `sampleRate` | `mAudioInfo` | 0 => no audio |
| 0x58 | (unnamed) | — | wrap period for the per-frame counter |
| 0x64 | `currentFrame` | `mCurVideoNumber` | |
| 0x68 | (unnamed) | `mCurAudioNumber` | compared against `frameCount` |
| 0x6A | (unnamed) | — | counter wrapping at +0x58 |
| 0x6C/0x70/0x74 | (unnamed) | read-buffer bookkeeping | current chunk `{type,len}`, subheader |
| 0x78..0x83 | (unnamed) | `mThpWorkArea` | 0xC-byte HVQM4 context: work pointer, `+0x7C w`, `+0x7E h`, `+0x80/81 sampling` |
| 0x84, 0x88 | `buffer84`, `buffer88` | `mMovieData` | 0x88 = compressed video stream |
| 0x8C/0x8E | `width`, `height` | `mVideoInfo` | copied from ctx |
| 0x90/0x94/0x95/0x96 | (unnamed) | texture indices | work size, write/display/free slot |
| 0x98 | `buffer98` | decoded texture memory | 3 slices |
| 0x9C | `videoFrames[3]` | `mTextureSet[3]` | `{s16 frame, u16 pad, void* buffer}` = 8 bytes vs THP 0x10 |
| 0xB4 | `nextAudioFrame` | `mCurAudioNumber` | |
| 0xB8/0xBC/0xC0/0xC4 | (unnamed) | audio chunk state | `{type,len}`, subheader, stream ptr |
| 0xD4/0xD8 | (unnamed) | audio ring pointers | |
| 0xF4 | `bufferF4` | audio compressed stream | |
| 0xF8, 0xFC | `bufferF8`, `bufferFC` | audio ring | |
| 0x100/0x104/0x108/0x10C | (unnamed) | audio ring pointers/size | |
| 0x110, 0x114 | `defaultAudioBuffer`, `defaultAudioLength` | silence buffer | returned when no audio |
| 0x118 | `audioChunks[3]` | `mAudioBuffer[3]` | `{u32 length, u16 frame, u16 pad, void* buffer}` |
| 0x13C | `transitionFrames` | `mRampCount` | volume ramp |

`include/movie.h` currently hides identified fields inside `pad*` members (0x68,
0x6A, 0x6C..0x77, 0xB8..0xD8, 0x100..0x10C). Naming them does not change layout as
long as sizes are preserved.

### MovieReader (0x6C) <-> THPRead state

| Offset | Field | Note |
| --- | --- | --- |
| 0x00 | `fileInfo[0x3C]` | `DVDFileInfo`-shaped; passed to `DVDReadAsyncPrio` as the file handle |
| 0x3C | `entry` | FST entry from `DVDConvertPathToEntrynum` |
| 0x40 | `fileLength` | |
| 0x44/0x48 | `readPosition`, `readLength` | |
| 0x4C | `flags` | bit0 open, bit1 error/closing |
| 0x50 | `blocks` | `MovieReadBlock[]` |
| 0x54 | `buffer` | `blockSize * blockCount` |
| 0x58/0x5C | `blockCount`, `blockSize` | defaults 8 and 0x8000 |
| 0x60/0x64/0x68 | `fillIndex`, `bufferedIndex`, `consumedIndex` | |

`MovieReadBlock.flags`: bit0 = filled by DMA, bit1 = fully consumed.
`savedOffset` is the read frontier, `offset` the consume frontier; `fn_800E8AA4`
restores one from the other, `fn_800E8C98` saves it back.

## 6. Function map

### Player, 0x800E7858-0x800E8F20

| Address | Size | Role (evidence) | THP analogue |
| --- | --- | --- | --- |
| `fn_800E7858` | A0 | allocates the 0x140 handle, creates reader, opens | `THPPlayerOpen` |
| `fn_800E78F8` | D4 | frees every buffer and the handle | `THPPlayerClose` |
| `fn_800E79CC` | 98 | per-frame state machine | `__THPPlayControl` |
| `fn_800E7A64` | 78 | reads the 0x44-byte header, state=1 | `THPPlayerPrepare` |
| `fn_800E7ADC` | 10C | video buffers + decoder ctx init | `THPPlayerSetBuffer` |
| `fn_800E7BE8` | F0 | audio buffers, skipped when sample rate 0 | `__THPPlayerSetBuffer` |
| `fn_800E7CD8` | 12C | pre-rolls 2 frames (1 when `flags&4`), then state=2 | `__THPPrepFinish` |
| `fn_800E7E04` | 68 | per-frame 0x14-byte subheader | — |
| `fn_800E7E6C` | FC | demux: 8-byte `{type,len}`, 4-byte subheader, payload | — |
| `fn_800E7F68` | 170 | picks a free texture slot, calls the HVQM4 decoder | `__THPVideoDecode` |
| `fn_800E80D8` | 238 | decodes audio, pushes into the 3-entry ring | `__THPAudioDecode` |
| `fn_800E8310` | 44 | sets frame/audio-ready flag | — |
| `fn_800E8398` | 84 | next displayable video texture | `THPPlayerDrawCurrentFrame` |
| `fn_800E842C` | 138 | next audio chunk for the mixer | — |
| `fn_800E8564..8584` | 8-C | accessors (frames, state, volume) | `THPPlayerGetTotalFrame/GetState/SetVolume` |
| `fn_800E858C` | 104 | ring + block descriptor allocation | `CreateReadThread` |
| `fn_800E8690` | 70 | reader teardown | `THPPlayerClose` (read half) |
| `fn_800E8700` | 5C | starts the reader | `ReadThreadStart` |
| `fn_800E875C` | 58 | per-frame read pump | `Reader()` loop |
| `fn_800E87B4` | B8 | submits `DVDReadAsyncPrio` | `__THPReadAsync` |
| `fn_800E886C` | 134 | DVD completion callback | `__THPReadAsyncCallback` |
| `fn_800E89A0` | 70 | queue availability query | `PopReadedBuffer` |
| `fn_800E8A10` | 24 | error propagation | — |
| `fn_800E8A34` | 60 | closes the file on EOF/error | — |
| `fn_800E8A94` | 10 | has pending data | — |
| `fn_800E8AA4` | 50 | begin read pass, `offset = savedOffset` | (no SDK equivalent) |
| `fn_800E8AF4` | 1A4 | reads N bytes across blocks | (no SDK equivalent) |
| `fn_800E8C98` | 58 | commit read pass, release finished blocks | (no SDK equivalent) |
| `fn_800E8CF0..8D88` | 48-90 | heap setup/wrappers (MmAlloc/MmFree) | — |
| `fn_800E8E18` | 108 | MmAlloc | — |
| `fn_800E8F20` | EC | MmFree | — |

All of these are linked, each from `src/game/`.

### Codec, 0x801EF968-0x801F5554 (37 functions, 0x5BEC bytes)

HVQM4 decoder, `fn_` symbols, built with CodeWarrior rather than ProDG. All 37 functions are linked from `src/hvqm4/`.
Start with "Matching the codec" in `docs/hvqm4_decode.md`, which also has inferred names; see also
`docs/hvqm4_audio.md` and `docs/hvqm4_video.md`. The earlier map omitted entropy
helpers before 0x801F40D8 and included unrelated runtime code after 0x801F5554.
The codec carries no assertion
strings, so it is most likely vendored Hudson code rather than a `movie.c` function.

| Address | Size | Role |
| --- | --- | --- |
| `fn_801EF968` | 614 | recursive Huffman table construction |
| `fn_801EFF7C` | 60 | byte reader with cache crossing |
| `fn_801EFFDC` | 40 | bit reader with cache refill |
| `fn_801F001C` | 70 | Huffman table initializer |
| `fn_801F008C` | 2BC | Huffman/zero-run block-code expansion |
| `fn_801F0348` | 1D8 | predictor/delta pass |
| `fn_801F0520` | 3A0 | local block window setup |
| `fn_801F08C0` | 118 | local window bounds pass |
| `fn_801F17F0` | F4 | per-plane reconstruction driver |
| `fn_801F38C0` | 5F4 | inter-frame reconstruction driver |
| `fn_801F3EB4` | 224 | global clamp/reciprocal initialization |
| `fn_801F40D8` | 24 | copy 6-byte video info into decoder ctx |
| `fn_801F40FC` | 68 | work size: padded luma/chroma tables plus 0x81A0, sampling-dependent |
| `fn_801F4164` | 6C4 | three plane descriptors, work pointers and sentinel borders |
| `fn_801F4828` | 454 | intra-frame entry (movie mode 0x10) |
| `fn_801F4C7C` | 24 | mode-0x20 wrapper, output aliases second reference |
| `fn_801F4CA0` | 488 | inter-frame entry (direct mode 0x30 or via wrapper) |
| `fn_801F5128` | 42C | audio decode (HVQM4 IMA); called from `fn_800E80D8` |

The table lists observed entry points and selected helpers, not all 37 functions.
The 0x20/0x30 movie values select frame paths; the former "chroma format" labels
were incorrect. All 21,163 on-disc video chunks are 0x10 or 0x20; no 0x30 packet
was found. The direct two-reference path has synthetic entry coverage only.

The block/sampling structure (`4x4` block grid plus half-resolution chroma) is
consistent with HVQM4's Cinepak-like vector quantisation, and the `0x81A0` constant
is the fixed codebook/table area.

## 7. Useful next steps

1. Rename `include/movie.h` members and game functions per these tables. `mvpl_sub.c`
   covers the player/ring; `movie.c` is the wrapper; the 0x801F4xxx block is the
   licensed HVQM4 decoder.
2. `MovieDefinition lbl_802233D8` lists the movies; `pn03.h4m` is shared with P.N.03
   assets, so an HVQM4 tool can validate header assumptions against a second game.
