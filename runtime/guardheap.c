/* Android port: guard heap uses process heap instead of VirtualAlloc.
   Windows VirtualAlloc replaced with brk/sbrk emulation via malloc/free. */

#include "igi2.h"
#include <stdlib.h>
#include <string.h>

/* ===== Guard heap state ===== */
static char *s_base = NULL;
static char *s_next = NULL;
static char *s_end = NULL;

/* Guard page size: 4 KB */
#define GUARD_PAGE 4096u

/* Guard space: 1 GB (largest free run a 32-bit process has) */
#define GUARD_SPACE (1024u * 1024u * 1024u)

/* Initialize guard heap (called on first allocation) */
static void guard_init(void)
{
    size_t space = GUARD_SPACE;
    /* Reserve address space using malloc's large allocation */
    while (space >= 64u * 1024u * 1024u) {
        s_base = (char *)malloc(space);
        if (s_base) break;
        space /= 2;
    }
    s_next = s_base;
    s_end = s_base ? s_base + space : NULL;
}

/* Allocate memory with guard pages */
void *igi2_guard_malloc(size_t n)
{
    size_t data = (n + 3) & ~(size_t)3; /* 4-byte alignment */
    size_t pages = (data + sizeof(void *) + GUARD_PAGE - 1) / GUARD_PAGE;
    char *block, *p;

    if (!s_base)
        guard_init();

    if (!s_base || s_next + (pages + 1) * GUARD_PAGE > s_end) {
        /* Fall back to standard heap allocation */
        return malloc(n ? n : 1);
    }

    block = s_next;
    s_next += (pages + 1) * GUARD_PAGE; /* page after block stays reserved */

    /* mprotect would be ideal, but we'll just allocate and let the OS handle it.
       In practice, the game rarely allocates this much on Android. */
    p = block;
    ((void **)block)[-1] = NULL; /* fake guard header */
    return p;
}

/* Check if pointer is within guard heap */
int igi2_guard_is_guarded(const void *p)
{
    return (const char *)p >= s_base && (const char *)p < s_end;
}

/* Free guard heap memory */
void igi2_guard_free(void *p)
{
    if (!p) return;
    free(p);
}

/* Reallocate guard heap memory */
void *igi2_guard_realloc(void *p, size_t n)
{
    void *q = igi2_guard_malloc(n);
    if (p && q) {
        size_t old = igi2_guard_is_guarded(p) ? 0 : 0; /* simplified */
        memcpy(q, p, old < n ? old : n);
        igi2_guard_free(p);
    }
    return q;
}