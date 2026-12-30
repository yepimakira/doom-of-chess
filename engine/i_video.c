// Host side of the wall: the engine paints palette numbers, the chess screen (chess.cpp) turns them into men.
#include "config.h"
#include "v_video.h"
#include "d_event.h"
#include "d_main.h"
#include "i_video.h"
#include "z_zone.h"
#include "w_wad.h"
#include <string.h>
#include "doomkeys.h"
#include "doomgeneric.h"

static byte wall[SCREENWIDTH * SCREENHEIGHT];
byte *I_VideoBuffer = wall;
int usemouse = 0, usegamma = 0, mouse_threshold = 10, vanilla_keyboard_mapping = 0;
float mouse_acceleration = 2.0;
boolean screensaver_mode = false, screenvisible = true;
unsigned int joywait = 0;
int palette_number = 0;
static byte *playpal;
extern unsigned char typed_character;
extern int mouse_right, mouse_up;

void I_InitGraphics(void) { screenvisible = true; }
void I_ShutdownGraphics(void) {}
void I_StartFrame(void) {}
void I_StartTic(void)
{
    int pressed; unsigned char key; event_t e;
    while (DG_GetKey(&pressed, &key))
    {
        e.type = pressed ? ev_keydown : ev_keyup;
        e.data1 = key; e.data2 = pressed ? typed_character : 0; e.data3 = 0;
        D_PostEvent(&e);
    }
    if (mouse_right || mouse_up)
    {
        e.type = ev_mouse; e.data1 = 0; e.data2 = mouse_right; e.data3 = mouse_up;
        mouse_right = mouse_up = 0;
        D_PostEvent(&e);
    }
}
void I_UpdateNoBlit(void) {}
void I_FinishUpdate(void) { DG_DrawFrame(); }
void I_ReadScreen(byte *scr) { memcpy(scr, wall, sizeof wall); }
void I_SetPalette(byte *p)
{
    playpal = W_CacheLumpName("PLAYPAL", PU_STATIC);
    palette_number = p >= playpal && p < playpal + 14 * 768 ? (p - playpal) / 768 : 0;
}
int I_GetPaletteIndex(int r, int g, int b) { return 0; }
void I_BeginRead(void) {}
void I_EndRead(void) {}
void I_SetWindowTitle(char *t) {}
void I_GraphicsCheckCommandLine(void) {}
void I_SetGrabMouseCallback(grabmouse_callback_t f) {}
void I_EnableLoadingDisk(void) {}
void I_BindVideoVariables(void) {}
void I_DisplayFPSDots(boolean on) {}
void I_CheckIsScreensaver(void) {}
