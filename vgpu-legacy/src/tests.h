#ifndef TESTS_H
#define TESTS_H

#include "render.h"

/* Fill verts array for a given test. Returns vertex count.
   Caller provides array big enough (2048 verts max). */
int test_edge_sweep(Vertex *verts);
int test_quads(Vertex *verts);
int test_interp(Vertex *verts);
int test_bary(Vertex *verts);

/* Lookup test by name. Returns function pointer or NULL. */
typedef int (*TestFunc)(Vertex *verts);
TestFunc find_test(const char *name);

#endif
