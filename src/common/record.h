// Record device identity, input layout and the raw output columns.
#pragma once
#ifndef __linux__
#error xVGPU requires Linux
#endif
#include "tests.h"

int physical_gpu(const char *name, const char *driver, const char *pci, unsigned vendor, unsigned device);
void describe_output(const char *path, const char *api, const char *group, const char *name,
                     const char *scalar, const char *columns, size_t width, size_t height,
                     const RenderConfig *draw, const Texture *input, int sample);
void describe_draw(const char *path, const Probe *p, const RenderConfig *c, const Texture *input, int sample, const char *api);
