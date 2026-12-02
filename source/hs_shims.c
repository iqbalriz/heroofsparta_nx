/* hs_shims.c -- the bionic symbols libheroofsparta.so imports that the
 * runtime has no shim for. MIT.
 *
 *   __dso_handle         the module's handle for __cxa_atexit (only its
 *                        address is used: the destructors registered with it
 *                        never run here)
 *
 * The library logs with printf / puts only (the runtime writes them to
 * debug.log); no import is answered differently (no port_imports).
 */
#include <stddef.h>

#include "imports.h"

void *b___dso_handle = &b___dso_handle;

