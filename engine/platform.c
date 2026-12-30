// Clock, buttons and entry points.
#include <stdlib.h>
#include <string.h>
#include "doomgeneric.h"
#include "doomkeys.h"
#include "i_video.h"
#define EXPORT(n) __attribute__((export_name(n)))
unsigned char *wad_data; unsigned int wad_length;
static unsigned now; static unsigned char q[64][3]; static int qh, qt;
int frames_drawn;
void DG_Init() {}
void DG_DrawFrame() { frames_drawn++; }
void DG_SleepMs(uint32_t ms) { now += ms; }
uint32_t DG_GetTicksMs() { return now; }
unsigned char typed_character;
int DG_GetKey(int *p, unsigned char *k) { if (qh == qt) return 0; *p = q[qt][0]; *k = q[qt][1]; typed_character = q[qt][2]; qt = (qt + 1) & 63; return 1; }
void DG_SetWindowTitle(const char *t) {}
EXPORT("wad") unsigned char *wad(unsigned n) { wad_length = n; return wad_data = malloc(n); }
EXPORT("start") void start(void)
{
    static char *argv[] = { "freedoom", "-iwad", "freedoom1.wad", "-nosound", "-nomusic", "-nosfx", "-warp", "1", "1", "-skill", "2", 0 };
    doomgeneric_Create(11, argv);
}
EXPORT("key") void key(int down, int k, int typed) { q[qh][0] = down; q[qh][1] = k; q[qh][2] = typed; qh = (qh + 1) & 63; }
EXPORT("tick") void tick(unsigned ms) { if (ms > now) now = ms; doomgeneric_Tick(); }
extern int palette_number;
EXPORT("pixels") unsigned char *pixels(void) { return I_VideoBuffer; }
EXPORT("palette") int palette(void) { return palette_number; }
// the mouse: right and up are positive. menu(1) opens the menu, menu(0) closes it, but never a question that waits for an answer
int mouse_right, mouse_up;
EXPORT("mouse") void mouse(int right, int up) { mouse_right += right; mouse_up += up; }
extern int menuactive, messageToPrint;
void M_StartControlPanel(void), M_ClearMenus(void);
EXPORT("menu") void menu(int open) { if (open) M_StartControlPanel(); else if (menuactive && !messageToPrint) M_ClearMenus(); }
int system(const char *c) { return -1; }
extern int gameepisode, gamemap;
EXPORT("where") int where(void) { return gameepisode * 100 + gamemap; }
// for the checks in tools/: which screen is on, and leaving a level by its usual or its secret exit
extern int gamestate;
void G_ExitLevel(void), G_SecretExitLevel(void);
EXPORT("screen") int screen(void) { return gamestate; }
EXPORT("leave") void leave(int secret) { if (secret) G_SecretExitLevel(); else G_ExitLevel(); }
