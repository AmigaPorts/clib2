/*
 * $Id: socket_inet_aton.c,v 1.4 2006-01-08 12:04:24 obarthel Exp $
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

#if defined(SOCKET_SUPPORT)

/****************************************************************************/

#ifndef _SOCKET_HEADERS_H
#include "socket_headers.h"
#endif /* _SOCKET_HEADERS_H */

/****************************************************************************/

/*
 * The parser is musl's (src/network/inet_aton.c), which is
 *
 * Copyright (c) 2005-2020 Rich Felker, et al.
 *
 * Permission is hereby granted, free of charge, to any person obtaining
 * a copy of this software and associated documentation files (the
 * "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sublicense, and/or sell copies of the Software, and to
 * permit persons to whom the Software is furnished to do so, subject to
 * the following conditions:
 *
 * The above copyright notice and this permission notice shall be
 * included in all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
 * IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY
 * CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
 * TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE
 * SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 *
 * Unlike musl, and like glibc and the BSDs, whitespace may follow the
 * address: only ASCII whitespace, whatever the locale's ctype says. As in
 * libnix and newlib.
 *
 * Unlike musl with a 32-bit unsigned long, and like glibc, a part that
 * overflows strtoul() is rejected, rather than taken for 0xffffffff.
 */

#ifndef _STDLIB_NULL_POINTER_CHECK_H
#include "stdlib_null_pointer_check.h"
#endif /* _STDLIB_NULL_POINTER_CHECK_H */

/****************************************************************************/

#include <errno.h>
#include <stdlib.h>

/****************************************************************************/

static int
is_digit(char c)
{
	return (unsigned char)(c - '0') < 10;
}

static int
is_space(char c)
{
	return c == ' ' || (c >= '\t' && c <= '\r');
}

/* 1 and the address in network byte order if "cp" is a dotted address,
   0 if not. */
int
inet_aton(const char *cp, struct in_addr *addr)
{
	const char *s = cp;
	unsigned char *d = (unsigned char *)addr;
	unsigned long a[4] = { 0 };
	char *z;
	int i, saved = errno, overflow;

	assert( cp != NULL && addr != NULL );

	#if defined(CHECK_FOR_NULL_POINTERS)
	{
		if(cp == NULL || addr == NULL)
		{
			SHOWMSG("invalid parameters");

			__set_errno(EFAULT);
			return(0);
		}
	}
	#endif /* CHECK_FOR_NULL_POINTERS */

	for (i = 0; i < 4; i++)
	{
		errno = 0;
		a[i] = strtoul(s, &z, 0);
		overflow = errno == ERANGE;
		errno = saved;
		if (z == s || !is_digit(*s) || overflow)
		{
			return(0);
		}
		if (*z != '.')
		{
			if (*z && !is_space(*z))
			{
				return(0);
			}
			break;
		}
		s = z + 1;
	}
	if (i == 4)
	{
		return(0);
	}
	switch (i)
	{
	case 0:
		a[1] = a[0] & 0xffffff;
		a[0] >>= 24;
		/* fall through */
	case 1:
		a[2] = a[1] & 0xffff;
		a[1] >>= 16;
		/* fall through */
	case 2:
		a[3] = a[2] & 0xff;
		a[2] >>= 8;
	}
	for (i = 0; i < 4; i++)
	{
		if (a[i] > 255)
		{
			return(0);
		}
	}
	if (d != NULL)
	{
		for (i = 0; i < 4; i++)
		{
			d[i] = a[i];
		}
	}
	return(1);
}

/****************************************************************************/

#endif /* SOCKET_SUPPORT */
