//
// Project: Rebol/Triangulate extension
// SPDX-License-Identifier: Apache-2.0
// ===========================================================================
// Entry points of the Triangle binding.
//
//   REB_EXT defined ... standalone triangulate-x64.rebx
//   REB_EXT absent .... compiled into the host
//
// One-time setup lives in Triangulate_Init(), called from the generated
// `_init` command when the module body evaluates - not from the entry points,
// so that `Options: [delay]` can postpone it until the module is imported.
//
// The entry points themselves (RX_Init, RX_Quit, RX_Abi, RX_Call of the
// library build, OS_Init_Ext_Triangulate of the embedded one) are generated
// into gen-triangulate.c. Triangle is compiled into this library, so it is
// built with -fvisibility=hidden (see the nest file); the entry points are
// declared with `RXIEXT`, which carries API_EXPORT on every platform, so
// they stay exported.
//

#include "gen-triangulate.h"
#include "triangulate.h"


// There are no handle types to register and Triangle keeps no state of its
// own between calls, so this only checks that the C types the binding hands
// to Triangle really do match the Rebol vectors it reads them from.
//
// Returns plain TRUE/FALSE, NOT an RXR_* code: RXR_FALSE is 3, which is
// truthy in C. The generated handler raises an error on FALSE, so the import fails.
int Triangulate_Init(void) {
	// `points` and friends are #(f64!) vectors passed to Triangle as REAL*,
	// `markers` and the index lists are #(i32!) vectors passed as int*.
	STATIC_ASSERT(sizeof(REAL) == 8);
	STATIC_ASSERT(sizeof(int)  == 4);
	return TRUE;
}