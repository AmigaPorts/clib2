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

#ifndef _STDLIB_HEADERS_H
#include "stdlib_headers.h"
#endif /* _STDLIB_HEADERS_H */

/****************************************************************************/

#ifndef _STDLIB_MEMORY_H
#include "stdlib_memory.h"
#endif /* _STDLIB_MEMORY_H */

/****************************************************************************/

/* The data starts at an aligned address inside of a larger allocation. In
   front of it are a pointer to the allocation's own memory node and a second
   memory node, whose MN_SIZE_ALIGNED flag tells __free_memory_node() to
   follow the pointer. */
void *
aligned_alloc(size_t alignment,size_t size)
{
	const size_t header_size = sizeof(struct MemoryNode *) + sizeof(struct MemoryNode);
	struct MemoryNode * mn;
	struct MemoryNode * aligned_mn;
	size_t total_size;
	char * ptr;
	char * result;

	if(alignment == 0 || (alignment & (alignment - 1)) != 0)
	{
		__set_errno(EINVAL);
		return(NULL);
	}

	/* malloc() aligns to 32 bits. */
	if(alignment <= 4)
		return(malloc(size));

	total_size = size + header_size + alignment - 4;
	if(total_size < size || total_size < alignment)
	{
		__set_errno(ENOMEM);
		return(NULL);
	}

	#ifdef __MEM_DEBUG
	{
		/* The memory debugging code finds an allocation only by the
		   address which malloc() returned. */
		__set_errno(ENOMEM);
		return(NULL);
	}
	#endif /* __MEM_DEBUG */

	ptr = malloc(total_size);
	if(ptr == NULL || ((ULONG)ptr & (alignment - 1)) == 0)
		return(ptr);

	mn = __find_memory_node(ptr);

	result = (char *)(((ULONG)ptr + header_size + alignment - 1) & ~(alignment - 1));

	aligned_mn = __find_memory_node(result);
	aligned_mn->mn_Size = (GET_MN_SIZE(mn) - (result - ptr)) | MN_SIZE_ALIGNED;
	((struct MemoryNode **)aligned_mn)[-1] = mn;

	return(result);
}
