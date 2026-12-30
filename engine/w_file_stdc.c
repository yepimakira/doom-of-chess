// The WAD is already lying on the boards in memory; reading it is only moving men.
#include <string.h>
#include "w_file.h"
#include "z_zone.h"
extern unsigned char *wad_data; extern unsigned int wad_length;
extern wad_file_class_t stdc_wad_file;
static wad_file_t the_wad;
static wad_file_t *Open(char *path) { the_wad.file_class = &stdc_wad_file; the_wad.mapped = NULL; the_wad.length = wad_length; return &the_wad; }
static void Close(wad_file_t *w) {}
static size_t Read(wad_file_t *w, unsigned int off, void *buf, size_t n)
{ if (off + n > wad_length) n = wad_length - off; memcpy(buf, wad_data + off, n); return n; }
wad_file_class_t stdc_wad_file = { Open, Close, Read };
