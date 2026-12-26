/*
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

#ifndef EXEC_EXECBASE_H
#include <exec/execbase.h>
#endif /* EXEC_EXECBASE_H */

#ifndef EXEC_MEMORY_H
#include <exec/memory.h>
#endif /* EXEC_MEMORY_H */

/****************************************************************************/

#ifndef PROTO_TIMER_H
#include <proto/timer.h>
#endif /* PROTO_TIMER_H */

/****************************************************************************/

#ifndef _UNISTD_HEADERS_H
#include "unistd_headers.h"
#endif /* _UNISTD_HEADERS_H */

/****************************************************************************/

/* The following is not part of the ISO 'C' (1994) standard. */

/****************************************************************************/

/* The same as newlib's and libnix's. The Amiga has no hardware random number
   generator, so this collects what differs between runs and between calls,
   and stirs it into the output with an add-rotate-xor permutation:

   - timer.device's E-clock, read again for every 4 bytes of output: it
     counts the time since the system started, and its low bits vary with
     interrupts, DMA and caches
   - the date and time
   - exec's task switch and idle counters: interrupts that wake tasks raise
     the first; exec has no interrupt counter
   - the addresses of the task, its stack and the buffer, and the free memory,
     which vary with what was loaded before, though little after a boot from
     floppy

   That is enough to seed arc4random() and std::random_device, but it is not
   cryptographic randomness: on an idle machine, and in an emulator that runs
   the same way every time, much of it can be guessed. */

/****************************************************************************/

#define ROTL(x,n) ((x) << (n) | (x) >> (32 - (n)))

/****************************************************************************/

/* Add w to the state, then stir it with two of ChaCha's quarter rounds. */
STATIC VOID
mix(ULONG s[4],ULONG w)
{
	int i;

	s[0] += w;

	for(i = 0 ; i < 2 ; i++)
	{
		s[0] += s[1]; s[3] ^= s[0]; s[3] = ROTL(s[3],16);
		s[2] += s[3]; s[1] ^= s[2]; s[1] = ROTL(s[1],12);
		s[0] += s[1]; s[3] ^= s[0]; s[3] = ROTL(s[3],8);
		s[2] += s[3]; s[1] ^= s[2]; s[1] = ROTL(s[1],7);
	}
}

/****************************************************************************/

/* At most 256 bytes per call, as with glibc. */
int
getentropy(void * buffer,size_t length)
{
	#if defined(__amigaos4__)
	struct TimerIFace * ITimer = __ITimer;
	#else
	struct Library * TimerBase = __TimerBase;
	#endif /* __amigaos4__ */

	/* ChaCha's constant, "expand 32-byte k" */
	ULONG s[4] = { 0x61707865, 0x3320646e, 0x79622d32, 0x6b206574 };
	struct ExecBase * exec = (struct ExecBase *)SysBase;
	unsigned char * p = buffer;
	struct DateStamp ds;
	int result = ERROR;

	ENTER();

	if(length > 256)
	{
		__set_errno(EIO);
		goto out;
	}

	PROFILE_OFF();

	DateStamp(&ds);

	mix(s,ds.ds_Days);
	mix(s,ds.ds_Minute);
	mix(s,ds.ds_Tick);
	mix(s,exec->DispCount);
	mix(s,exec->IdleCount);
	mix(s,(ULONG)FindTask(NULL));
	mix(s,(ULONG)s);
	mix(s,(ULONG)buffer);
	mix(s,AvailMem(MEMF_ANY));

	while(length > 0)
	{
		size_t n = (length < 4) ? length : 4;
		ULONG w;
		int i;

		for(i = 0 ; i < 4 ; i++)
		{
			struct EClockVal ev;

			ReadEClock(&ev);

			mix(s,ev.ev_lo);
			mix(s,ev.ev_hi);
		}

		w = s[1] ^ s[3];
		memcpy(p,&w,n);

		p += n;
		length -= n;
	}

	PROFILE_ON();

	result = OK;

 out:

	RETURN(result);
	return(result);
}
