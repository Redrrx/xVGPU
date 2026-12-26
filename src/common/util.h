// Read and write probe files and report errors.
#ifndef UTIL_H
#define UTIL_H

#include <stdint.h>
#include <stddef.h>

void die(const char *fmt, ...);

int write_raw_file(const char *path, const void *data, size_t size);

uint8_t *read_file(const char *path, size_t *out_size);

#endif
