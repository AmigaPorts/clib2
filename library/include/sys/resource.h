/*
 * $Id: resource.h,v 1.2 2006-07-28 14:02:32 obarthel Exp $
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
 *
 *****************************************************************************
 *
 * Documentation and source code for this library, and the most recent library
 * build are available from <http://sourceforge.net/projects/clib2>.
 *
 *****************************************************************************
 */

#ifndef	_SYS_RESOURCE_H
#define	_SYS_RESOURCE_H

/****************************************************************************/

#ifndef _SYS_CLIB2_STDC_H
#include <sys/clib2_stdc.h>
#endif /* _SYS_CLIB2_STDC_H */

/****************************************************************************/

#ifndef _SYS_TYPES_H
#include <sys/types.h>	/* For the definition of rlim_t */
#endif /* _SYS_TYPES_H */

/****************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/****************************************************************************/

/* The following is not part of the ISO 'C' (1994) standard. */

/****************************************************************************/

#define	RLIM_INFINITY	0xffffffffUL
#define	RLIM_SAVED_MAX	(RLIM_INFINITY-1)
#define	RLIM_SAVED_CUR	(RLIM_INFINITY-2)

/* The resources of Linux, with its numbers, as newlib and libnix have them */
#define	RLIMIT_CPU		0
#define	RLIMIT_FSIZE		1
#define	RLIMIT_DATA		2
#define	RLIMIT_STACK		3
#define	RLIMIT_CORE		4
#define	RLIMIT_RSS		5
#define	RLIMIT_NPROC		6
#define	RLIMIT_NOFILE		7
#define	RLIMIT_MEMLOCK		8
#define	RLIMIT_AS		9
#define	RLIMIT_LOCKS		10
#define	RLIMIT_SIGPENDING	11
#define	RLIMIT_MSGQUEUE		12
#define	RLIMIT_NICE		13
#define	RLIMIT_RTPRIO		14
#define	RLIMIT_RTTIME		15
#define	RLIM_NLIMITS		16

/* clib2's older names */
#define	RLIM_VMEM	RLIMIT_AS
#define	RLIM_AS		RLIMIT_AS
#define	RLIM_CORE	RLIMIT_CORE
#define	RLIM_CPU	RLIMIT_CPU
#define	RLIM_DATA	RLIMIT_DATA
#define	RLIM_FSIZE	RLIMIT_FSIZE
#define	RLIM_NOFILE	RLIMIT_NOFILE
#define	RLIM_OFILE	RLIMIT_NOFILE
#define	RLIM_STACK	RLIMIT_STACK

/****************************************************************************/

struct rlimit
{
	rlim_t	rlim_cur;
	rlim_t	rlim_max;
};

/****************************************************************************/

extern __stdargs int getrlimit(int resource,struct rlimit *rlp);
extern __stdargs int setrlimit(int resource,const struct rlimit *rlp);

/****************************************************************************/

#ifdef __cplusplus
}
#endif /* __cplusplus */

/****************************************************************************/

#endif /* _SYS_RESOURCE_H */
