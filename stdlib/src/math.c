#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <bea/runtime.h>

/* raise value to power */
extern Int std__math__pow____0(Int x, Int y) {

	Int r = 1;
	for (Int i = 0; i < y; i++)
		r *= x;
	return r;
}
