/*
 * sys/mman.h - for toolchains whose libnix has none (build.sh puts this
 * directory on the include path only then).  port-amiga.c has mmap(), a
 * copy of a file in memory, and munmap().
 */
#ifndef AMIGA_SYS_MMAN_H
#define AMIGA_SYS_MMAN_H

#include <sys/types.h>

#define PROT_NONE	0x0
#define PROT_READ	0x1
#define PROT_WRITE	0x2
#define PROT_EXEC	0x4
#define MAP_SHARED	0x01
#define MAP_PRIVATE	0x02
#define MAP_FIXED	0x10
#define MAP_ANON	0x20
#define MAP_ANONYMOUS	MAP_ANON
#define MAP_FAILED	((void *)-1)

void *mmap(void *, size_t, int, int, int, off_t);
int munmap(void *, size_t);

#endif
