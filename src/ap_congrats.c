#include "ap.h"

#include "constants/bg.h"
#include "constants/game.h"
#include "constants/song.h"
#include "constants/stage_id.h"
#include "game.h"
#include "gfx.h"
#include "global.h"
#include "gpu_regs.h"
#include "input.h"
#include "palette_animation.h"
#include "score.h"
#include "sound.h"
#include "text.h"

#if AP

/*
  The congratulations screen, once, between the ending and the minigame messages.
  The title screen's three Zeros as the backdrop, greyed toward purple.
*/

extern const struct Graphic gGraphic_TitleZero;
extern const struct Palette gPalette_TitleZero;
extern const char_t gApCongratsTitle[];
extern const char_t gApCongratsPlayTime[];
extern const char_t gApCongratsChecks[];
extern const char_t gApCongratsItems[];
extern const char_t gApCongratsDisks[];
extern const char_t gApCongratsStages[];
extern const char_t gApCongratsDeaths[];

#define CONGRATS_FADE_STEP 1
#define CONGRATS_LABEL_X 3
#define CONGRATS_VALUE_X 20
/* The logo on BG1 in 256 colours, tiles after the Zeros' in char base 2, palette from bank 9 */
#define CONGRATS_BLANK_TILE 252
#define CONGRATS_LOGO_ENTRY 144
#define CONGRATS_LOGO_X8 13
#define CONGRATS_LOGO_Y8 1
#define CONGRATS_STATS 6

/* Circles light one by one, then a glint runs round them now and then */
#define CONGRATS_LIGHT_START 24
#define CONGRATS_LIGHT_GAP 8
#define CONGRATS_GLINT_START (CONGRATS_LIGHT_START + CONGRATS_LIGHT_GAP * (AP_LOGO32_CIRCLES + 1))
#define CONGRATS_GLINT_PERIOD 150
#define CONGRATS_GLINT_GAP 4
#define CONGRATS_GLINT_LENGTH 8

EWRAM_DATA static char_t sApCongratsValues[CONGRATS_STATS][12] = {0};
EWRAM_DATA static u16 sApCongratsFrame = 0;

static char_t* ApCongratsNumber(char_t* p, u16 n) {
  u16 place = 10000;

  while (place > 1 && place > n) {
    place /= 10;
  }
  for (; place != 0; place /= 10) {
    *p++ = (char_t)(AP_CHAR_ZERO + (n / place) % 10);
  }
  return p;
}

static char_t* ApCongratsTwoDigits(char_t* p, u32 n) {
  *p++ = (char_t)(AP_CHAR_ZERO + n / 10);
  *p++ = (char_t)(AP_CHAR_ZERO + n % 10);
  return p;
}

static u16 ApCongratsChecksFound(void) {
  u16 n = 0;
  u16 loc;

  for (loc = 1; loc <= AP_MAX_LOCATION_ID; loc++) {
    if (ApLocationFound(loc)) {
      n++;
    }
  }
  return n;
}

static u8 ApCongratsStagesCleared(void) {
  u8 n = 0;
  u8 i;

  for (i = STAGE_SPACE_CRAFT; i <= AP_STAGE_FINAL; i++) {
    if (ApStageBestRank(i) != AP_RANK_NONE) {
      n++;
    }
  }
  for (i = 0; i < ApImportCount(); i++) {
    if (gApSavedata.importRank[i] != AP_RANK_NONE) {
      n++;
    }
  }
  return n;
}

static void ApCongratsBuildValues(void) {
  u32 seconds = (gScore.total)->playTime / 60;
  char_t* p;

  p = ApCongratsNumber(sApCongratsValues[0], (u16)(seconds / 3600));
  *p++ = AP_CHAR_COLON;
  p = ApCongratsTwoDigits(p, (seconds / 60) % 60);
  *p++ = AP_CHAR_COLON;
  p = ApCongratsTwoDigits(p, seconds % 60);
  *p = AP_CHAR_END;

  p = ApCongratsNumber(sApCongratsValues[1], ApCongratsChecksFound());
  *p++ = AP_CHAR_SLASH;
  p = ApCongratsNumber(p, gApSeedConfig.totalChecks);
  *p = AP_CHAR_END;

  p = ApCongratsNumber(sApCongratsValues[2], gAp.itemsApplied);
  *p = AP_CHAR_END;

  p = ApCongratsNumber(sApCongratsValues[3], gAp.disksOwned);
  *p = AP_CHAR_END;

  p = ApCongratsNumber(sApCongratsValues[4], ApCongratsStagesCleared());
  *p++ = AP_CHAR_SLASH;
  p = ApCongratsNumber(p, (u16)(AP_STAGE_FINAL + ApImportCount()));
  *p = AP_CHAR_END;

  p = ApCongratsNumber(sApCongratsValues[5], gApSavedata.deaths);
  *p = AP_CHAR_END;
}

/* Mostly grey, then dark purple */
static void ApCongratsCool(u8 bank) {
  u16* c = &gPaletteManager.buf[bank * 16];
  u8 i;

  for (i = 0; i < 32; i++) {
    u16 r = c[i] & 0x1F;
    u16 g = (c[i] >> 5) & 0x1F;
    u16 b = (c[i] >> 10) & 0x1F;
    u16 grey = (u16)((r * 77 + g * 151 + b * 28) >> 8);

    r = (u16)(((r + grey * 3) >> 2) * 7 / 32 + 1);
    g = (u16)(((g + grey * 3) >> 2) * 5 / 32 + 1);
    b = (u16)(((b + grey * 3) >> 2) * 7 / 32 + 2);
    if (b > 31) {
      b = 31;
    }
    c[i] = (u16)(r | (g << 5) | (b << 10));
  }
}

static void ApCongratsSetup(struct GameState* g) {
  u16* map;
  u32* tiles;
  u16 i;

  RemoveAllPaletteAnimations();
  gWindowRegBuffer.dispcnt = 0;
  gBlendRegBuffer.bldclt = 0;
  gVideoRegBuffer.dispcnt = DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG3_ON;
  BGCNT16(0) = BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(31);
  BGCNT16(1) = BGCNT_PRIORITY(1) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(29) | BGCNT_256COLOR;
  BGCNT16(3) = BGCNT_PRIORITY(3) | BGCNT_CHARBASE(2) | BGCNT_SCREENBASE(28);
  RESET_BGOFS(0);
  RESET_BGOFS(1);
  RESET_BGOFS(3);

  EnableBG0(gGameState.bg0, SCREEN_BASE(0), 1408, 0x3C0);
  LoadAsciiBold();
  FUN_080e981c();

  LoadGraphic(&gGraphic_TitleZero, CHAR_BASE(3));
  LoadPalette(&gPalette_TitleZero, 0);
  LoadBgMap(USE_BG3, gBgMapOffsets, BG_TITLE_ZERO, 0, 0);
  ApCongratsCool(gPalette_TitleZero.dst);

  // Pale blue text and an orange title, each with its edge colour half way to the backdrop
  gPaletteManager.buf[1] = RGB(19, 21, 26);
  gPaletteManager.buf[2] = RGB(10, 11, 15);
  gPaletteManager.buf[4] = RGB(29, 17, 5);
  gPaletteManager.buf[5] = RGB(15, 9, 4);

  CpuFill32(0, (void*)(VRAM + (u32)CHAR_BASE(1) + CONGRATS_BLANK_TILE * 64), 64);
  tiles = (u32*)(VRAM + (u32)CHAR_BASE(1) + (CONGRATS_BLANK_TILE + 1) * 64);
  for (i = 0; i < AP_LOGO32_TILES * 16; i++) {
    u32 w = gApLogo32Tiles[i >> 4][i & 15];
    u8 k;

    for (k = 0; k < 32; k += 8) {
      if ((w >> k) & 0xFF) {
        w += CONGRATS_LOGO_ENTRY << k;
      }
    }
    tiles[i] = w;
  }
  gPaletteManager.buf[CONGRATS_LOGO_ENTRY + AP_LOGO32_COLOURS - 1] = gApLogo32Palette[AP_LOGO32_COLOURS - 1];
  map = (u16*)(VRAM + SCREEN_BASE(1));
  for (i = 0; i < 32 * 32; i++) {
    map[i] = CONGRATS_BLANK_TILE;
  }
  for (i = 0; i < AP_LOGO32_TILES; i++) {
    map[(CONGRATS_LOGO_Y8 + i / 4) * 32 + CONGRATS_LOGO_X8 + i % 4] = (u16)(CONGRATS_BLANK_TILE + 1 + i);
  }
  sApCongratsFrame = 0;

  ApCongratsBuildValues();
  gPaletteManager.filter[0] = gPaletteManager.filter[1] = gPaletteManager.filter[2] = FILTER_BLACK;
  g->frames = FILTER_BLACK;
}

/* A circle's brightness: 0 dark, 256 itself, up to 512 white */
static u16 ApCongratsCircleLight(u8 circle) {
  s16 t = (s16)(sApCongratsFrame - CONGRATS_LIGHT_START - circle * CONGRATS_LIGHT_GAP);
  s16 g;

  if (t < 0) {
    return 0;
  }
  if (t < 2) {
    return 448;
  }
  if (t < CONGRATS_LIGHT_GAP) {
    return (u16)(384 - (t - 2) * 128 / (CONGRATS_LIGHT_GAP - 2));
  }
  if (sApCongratsFrame < CONGRATS_GLINT_START) {
    return 256;
  }
  g = (s16)((sApCongratsFrame - CONGRATS_GLINT_START) % CONGRATS_GLINT_PERIOD - circle * CONGRATS_GLINT_GAP);
  if (g >= 0 && g < CONGRATS_GLINT_LENGTH) {
    return (u16)(256 + (CONGRATS_GLINT_LENGTH - g) * 14);
  }
  return 256;
}

static void ApCongratsLogoColours(void) {
  u8 circle;
  u8 tone;

  for (circle = 0; circle < AP_LOGO32_CIRCLES; circle++) {
    u16 lit = ApCongratsCircleLight(circle);

    for (tone = 0; tone < AP_LOGO32_TONES; tone++) {
      u8 e = (u8)(1 + circle * AP_LOGO32_TONES + tone);
      u16 c = gApLogo32Palette[e];
      s32 r = c & 0x1F, g = (c >> 5) & 0x1F, b = (c >> 10) & 0x1F;

      if (lit < 256) {
        // toward the dark navy behind the art
        r = (r * lit + 1 * (256 - lit)) >> 8;
        g = (g * lit + 1 * (256 - lit)) >> 8;
        b = (b * lit + 3 * (256 - lit)) >> 8;
      } else {
        r += ((31 - r) * (lit - 256)) >> 8;
        g += ((31 - g) * (lit - 256)) >> 8;
        b += ((31 - b) * (lit - 256)) >> 8;
      }
      gPaletteManager.buf[CONGRATS_LOGO_ENTRY + e] = (u16)(r | (g << 5) | (b << 10));
    }
  }
}

static void ApCongratsPrint(void) {
  static const char_t* const labels[CONGRATS_STATS] = {
      gApCongratsPlayTime, gApCongratsChecks, gApCongratsItems,
      gApCongratsDisks,    gApCongratsStages, gApCongratsDeaths,
  };
  u8 i;

  PrintString(gApCongratsTitle, 7, 5);
  for (i = 0; i < CONGRATS_STATS; i++) {
    PrintString(labels[i], CONGRATS_LABEL_X, (u8)(7 + i * 2));
    PrintString(sApCongratsValues[i], CONGRATS_VALUE_X, (u8)(7 + i * 2));
  }
}

void ApCongratsLoop(struct GameState* g) {
  switch (g->mode[2]) {
    case 0:
      ApCongratsSetup(g);
      g->mode[2]++;
      return;

    case 1:
      g->frames += CONGRATS_FADE_STEP;
      gPaletteManager.filter[0] = gPaletteManager.filter[1] = gPaletteManager.filter[2] = (u8)g->frames;
      if (g->frames >= FILTER_NONE) {
        g->mode[2]++;
      }
      break;

    case 2:
      if (gJoypad[0].pressed & (START_BUTTON | A_BUTTON)) {
        PlaySound(SE_YES);
        g->mode[2]++;
      }
      break;

    case 3:
      g->frames -= CONGRATS_FADE_STEP;
      gPaletteManager.filter[0] = gPaletteManager.filter[1] = gPaletteManager.filter[2] = (u8)g->frames;
      if (g->frames <= FILTER_BLACK) {
        SetGameMode(g, GAMEMODE(MAINGAME, UNLOCK_MINIGAME, 0, 0));
        return;
      }
      break;
  }
  ApCongratsLogoColours();
  sApCongratsFrame++;
  ApCongratsPrint();
}

#endif /* AP */
