// Read probe inputs, write raw results and report errors.
#include "util.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

void die(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    fprintf(stderr, "\n");
    exit(!strncmp(fmt,"unsupported:",12) ? 77 : 1);
}

int write_raw_file(const char *path, const void *data, size_t size) {
    FILE *f = fopen(path, "wb");
    if (!f) return -1;
    size_t written = fwrite(data, 1, size, f);
    return fclose(f) == 0 && written == size ? 0 : -1;
}

uint8_t *read_file(const char *path, size_t *out_size) {
    FILE *f = fopen(path, "rb");
    if (!f) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) die("cannot seek %s", path);
    long length = ftell(f);
    if (length <= 0 || fseek(f, 0, SEEK_SET) != 0) die("empty or invalid file: %s", path);
    *out_size = (size_t)length;
    uint8_t *buf = malloc(*out_size);
    if (!buf || fread(buf, 1, *out_size, f) != *out_size) die("cannot read %s", path);
    fclose(f);
    return buf;
}
