/*
 * $Id: resource_getrlimit.c,v 1.2 2006-07-28 14:37:27 obarthel Exp $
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

#include <sys/resource.h>

/****************************************************************************/

#ifndef _STDLIB_HEADERS_H
#include "stdlib_headers.h"
#endif /* _STDLIB_HEADERS_H */

/* The following is not part of the ISO 'C' (1994) standard. */

/* The same as newlib's and libnix's.  AmigaOS enforces no limit but the size
   of a task's stack, so setrlimit() only stores the values, and getrlimit()
   reports no more stack than the task has.  A limit setrlimit() has not set
   is RLIM_INFINITY: its bit in limits_set is clear. */
static struct rlimit limits[RLIM_NLIMITS];
static unsigned long limits_set;

int
getrlimit(int resource,struct rlimit *rlp)
{
	struct Task *self;
	rlim_t size;

	if((unsigned)resource >= RLIM_NLIMITS)
	{
		__set_errno(EINVAL);
		return(-1);
	}

	if(rlp == NULL)
	{
		__set_errno(EFAULT);
		return(-1);
	}

	if(limits_set & (1UL << resource))
	{
		(*rlp) = limits[resource];
	}
	else
	{
		rlp->rlim_cur = RLIM_INFINITY;
		rlp->rlim_max = RLIM_INFINITY;
	}

	if(resource == RLIMIT_STACK)
	{
		self = FindTask(NULL);
		size = (char *)self->tc_SPUpper - (char *)self->tc_SPLower;

		if(rlp->rlim_cur > size)
			rlp->rlim_cur = size;

		if(rlp->rlim_max > size)
			rlp->rlim_max = size;
	}

	return(0);
}

int
setrlimit(int resource,const struct rlimit *rlp)
{
	if((unsigned)resource >= RLIM_NLIMITS)
	{
		__set_errno(EINVAL);
		return(-1);
	}

	if(rlp == NULL)
	{
		__set_errno(EFAULT);
		return(-1);
	}

	if(rlp->rlim_cur > rlp->rlim_max)
	{
		__set_errno(EINVAL);
		return(-1);
	}

	limits[resource] = (*rlp);
	limits_set |= 1UL << resource;

	return(0);
}
