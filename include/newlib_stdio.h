/* newlib 1.9/1.10 <sys/reent.h> / <stdio.h> subset for the game's ProDG libc units
 * (0x801B7E04..0x801BD618).  FILE here is 0x60 bytes with _data at 0x5C, as the linked
 * sprintf/printf code lays it out; stock newlib 1.10 has _data at 0x54, so the SN build's
 * struct carries two extra words (names unknown) before _data. */
/* The notice of newlib's stdio.h. Its other licences: LICENSES/newlib.txt. */
/*
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms are permitted
 * provided that the above copyright notice and this paragraph are
 * duplicated in all such forms and that any documentation,
 * and/or other materials related to such
 * distribution and use acknowledge that the software was developed
 * by the University of California, Berkeley.  The name of the
 * University may not be used to endorse or promote products derived
 * from this software without specific prior written permission.
 * THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 *
 *	@(#)stdio.h	5.3 (Berkeley) 3/15/86
 */
#ifndef NEWLIB_STDIO_H
#define NEWLIB_STDIO_H

struct _reent;

struct __sbuf {
    unsigned char *_base;
    int _size;
};

typedef struct __sFILE {
    unsigned char *_p; /* current position in (some) buffer */
    int _r;            /* read space left for getc() */
    int _w;            /* write space left for putc() */
    short _flags;      /* flags, below; this FILE is free if 0 */
    short _file;       /* fileno, if Unix descriptor, else -1 */
    struct __sbuf _bf; /* the buffer (at least 1 byte, if !NULL) */
    int _lbfsize;      /* 0 or -_bf._size, for inline putc */

    /* operations */
    void *_cookie; /* cookie passed to io functions */

    int (*_read)(void *_cookie, char *_buf, int _n);
    int (*_write)(void *_cookie, const char *_buf, int _n);
    long (*_seek)(void *_cookie, long _offset, int _whence);
    int (*_close)(void *_cookie);

    /* separate buffer for long sequences of ungetc() */
    struct __sbuf _ub;  /* ungetc buffer */
    unsigned char *_up; /* saved _p when _p is doing ungetc data */
    int _ur;            /* saved _r when _r is counting ungetc data */

    /* tricks to meet minimum requirements even when malloc() fails */
    unsigned char _ubuf[3]; /* guarantee an ungetc() buffer */
    unsigned char _nbuf[1]; /* guarantee a getc() buffer */

    /* separate buffer for fgetline() when line crosses buffer boundary */
    struct __sbuf _lb; /* buffer for fgetline() */

    /* Unix stdio files get aligned to block boundaries on fseek() */
    int _blksize; /* stat.st_blksize (may be != _bf._size) */
    int _offset;  /* current lseek offset */

    int _unknown54; /* not in newlib 1.10's struct; see header comment */
    int _unknown58;

    struct _reent *_data;
} FILE;

struct _reent {
    int _errno;
    struct __sFILE *_stdin, *_stdout, *_stderr;
    /* the rest is not needed by the linked units */
};

#define __SWR 0x0008  /* OK to write */
#define __SSTR 0x0200 /* this is an sprintf/snprintf string */
#define INT_MAX 0x7fffffff

extern struct _reent *lbl_80337D64; /* _impure_ptr */
#define _impure_ptr lbl_80337D64
#define _REENT _impure_ptr
#define _stdout_r(x) ((x)->_stdout)

#endif
