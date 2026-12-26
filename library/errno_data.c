/*
 * $Id: errno_data.c,v 1.3 2006-01-08 12:04:22 obarthel Exp $
 *
 * :ts=4
 *
 * Portable ISO 'C' (1994) runtime library for the Amiga computer
 * Copyright (c) 2002-2015 by Olaf Barthel <obarthel (at) gmx.net>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *   - Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *
 *   - Neither the name of Olaf Barthel nor the names of contributors
 *     may be used to endorse or promote products derived from this
 *     software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

//#ifndef _ERRNO_H
//#include <errno.h>
//#endif /* _ERRNO_H */

/****************************************************************************/

#if defined(__amigaos4__)
/* A plain int: the libraries built with -msdata=sysv reach errno in the
   small data area, which an object of more than 8 bytes is not put in, so
   the array below would not link with them.  The C++ libraries of
   AmigaOS 4 are built with clib2's own headers, and need none of it. */
int errno;
#else
// errno has stdin,stdout,stderr attached for a minimal newlib compatibility
int errno[4];
#endif /* __amigaos4__ */

int *__errno (void) {
	return (int *)&errno;
}

#if !defined(__amigaos4__)
/* libstdc++ is built with newlib's headers, and for gcc's amigaos thread
   model they read errno through __amigaos_errno().  The same errno, for
   clib2 programs that link libstdc++. */
__stdargs int *__amigaos_errno (void) {
	return &errno[0];
}
#endif

// provide a minimal reent structure.
int * _impure_ptr = (int *)&errno;
