/* src/libwrite/write.c -- DJGPP 2.01 libc `_write`, RECOVERED from the target.
 *
 * This is a COPY of toolchain/djlsr201/src/libc/dos/io/_write.c (the pinned
 * release source, sha256 in the round's trace) with ONE measured source-level
 * delta.  The pinned tree is read-only; the copy is what this build compiles.
 *
 * DELTA (round s94_writealloc, derived from BYTES, not invention): the target's
 * loop tail at 0x6a8bb updates `count` and `buffer` with %ebx -- the chunk size
 * `j` -- and loads r.x.ax (`i`) only for `nput`:
 *
 *     29 de        subl   %ebx,%esi
 *     01 5d 0c     addl   %ebx,0xc(%ebp)
 *     0f b7 45 e8  movzwl -0x18(%ebp),%eax
 *     01 c7        addl   %eax,%edi
 *
 * The pinned source writes `i = r.x.ax;` FIRST, which makes gcc keep `i` in %eax
 * and reuse it for all three updates (that is OUR 8-byte residual).  The
 * reordered form below reproduces the target's four instructions exactly, and is
 * the only .S difference in the whole translation unit.
 *
 * BEHAVIOUR NOTE: with `count -= j` instead of `count -= i` the two differ only
 * when a partial write happens (i < j), and there the loop exits and the result is
 * `nput`, which is unaffected -- the target's own bytes are the specification.
 */
/* Copyright (C) 1995 DJ Delorie, see COPYING.DJ for details */
#include <libc/stubs.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <go32.h>
#include <dpmi.h>
#include <io.h>
#include <sys/fsext.h>

#include <libc/dosio.h>

int
_write(int handle, const void* buffer, size_t count)
{
  size_t j, i;
  int nput;
  unsigned long tbsize;
  __dpmi_regs r;

  __FSEXT_Function *func = __FSEXT_get_function(handle);
  if (func)
  {
    int rv;
    if (func(__FSEXT_write, &rv, &handle))
      return rv;
  }

  tbsize = _go32_info_block.size_of_transfer_buffer;
  nput = 0;
  do {
    j = (count <= tbsize) ? count : tbsize;
    if (j)
      dosmemput(buffer, j, __tb);
    r.x.ax = 0x4000;
    r.x.bx = handle;
    r.x.cx = j;
    r.x.dx = __tb & 15;
    r.x.ds = __tb / 16;
    __dpmi_int(0x21, &r);
    if (r.x.flags & 1)
    {
      errno = __doserr_to_errno(r.x.ax);
      return -1;
    }
    count -= j;
    buffer = (void *)((int)buffer + j);
    i = r.x.ax;
    nput += i;
  } while(count && (i == j));

  if (count && nput == 0)
  {
    errno = ENOSPC;
    return -1;
  }

  return nput;
}
