#include "ap.h"

#include "gfx.h"
#include "global.h"
#include "gpu_regs.h"

#if AP

/* Over map 2 once InitTitleScreen has loaded it */
void ApLoadTitle(void) {
  u16* map = SCREEN_ADDR(2);
  s32 y;

  CpuFastCopy(gApTitleTiles, (void*)(VRAM + (u32)CHAR_BASE(2) + AP_TITLE_FIRST_TILE * 64), sizeof(gApTitleTiles));
  for (y = 0; y < 20; y++) {
    CpuCopy16(gApTitleMap[y], map + y * 32, sizeof(gApTitleMap[y]));
  }
  CpuCopy16(gApTitlePalette, &gPaletteManager.buf[AP_TITLE_ENTRY], sizeof(gApTitlePalette));
}

#endif
