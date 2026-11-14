#ifndef UTIL_H
#define UTIL_H

#include <stdint.h>
#include <stddef.h>

/* Print message and exit(1) */
void die(const char *fmt, ...);

/* Write raw bytes to file. Returns 0 on success. */
int write_raw_file(const char *path, const void *data, size_t size);

/* Read entire file into malloc'd buffer. Caller frees. Sets *out_size. */
uint8_t *read_file(const char *path, size_t *out_size);

#endif
