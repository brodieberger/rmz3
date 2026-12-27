#include "ap.h"
#include "ap_icon.h"
#include "constants/song.h"
#include "entity.h"
#include "game.h"
#include "gfx.h"
#include "global.h"
#include "gpu_regs.h"
#include "input.h"
#include "menu.h"
#include "motion.h"
#include "sound.h"
#include "text.h"
#include "trig.h"
#include "widget.h"
#include "widget/cursor_square.h"

#if AP

extern const u8 u8_ARRAY_ARRAY_08386398[7][4];

// Cursor returns to this row.
EWRAM_DATA static u8 sApFigureRow = 0;

u8 ApMenuNext(struct GameState* g, u8 prev, u8 dir) {
  if (!(MENU->enabledItems & (1 << AP_MENU_FORM))) {
    return u8_ARRAY_ARRAY_08386398[prev][dir];
  }
  if (prev == AP_MENU_FORM) {
    if (dir == 1) return sApFigureRow + 3;
    if (dir == 2) return 6;
    if (dir == 3) return sApFigureRow;
    return AP_MENU_FORM;
  }
  if (dir == 1 && prev <= 2) {
    sApFigureRow = prev;
    return AP_MENU_FORM;
  }
  if (dir == 3 && prev >= 3 && prev <= 5) {
    sApFigureRow = prev - 3;
    return AP_MENU_FORM;
  }
  if (dir == 0 && prev == 6) {
    sApFigureRow = 2;
    return AP_MENU_FORM;
  }
  return u8_ARRAY_ARRAY_08386398[prev][dir];
}

// Border uses palette 15, form color only tints 7.
#define FIGURE_PAL 7
#define OUTLINE_PAL 15
EWRAM_DATA static u16 sApOutlineSaved[16] = {0};
EWRAM_DATA static u16 sApArmSaved[4] = {0};
EWRAM_DATA static u8 sApOutlineFrame = 0;
EWRAM_DATA static bool8 sApOutlineOn = FALSE;

static void ApFigureBorderPal(struct GameState* g, u16 pal) {
  u16* map = g->menuBgMap1;
  u8 x, y;

  for (y = 7; y <= 14; y++) {
    for (x = 12; x <= 17; x++) {
      if (y == 7 || y == 14 || x == 12 || x == 17) {
        map[y * 32 + x] = (u16)((map[y * 32 + x] & 0x0FFF) | (pal << 12));
      }
    }
  }
  RequestBgMapTransfer(map, (void*)((gVideoRegBuffer.bgcnt[1] & 0x1F00) << 3), 0x1000);
}

void ApFigureOutlineOn(struct GameState* g) {
  u8 i;

  for (i = 0; i < 16; i++) {
    sApOutlineSaved[i] = gPaletteManager.buf[OUTLINE_PAL * 16 + i];
  }
  for (i = 0; i < 4; i++) {
    sApArmSaved[i] = gPaletteManager.buf[FIGURE_PAL * 16 + 3 + i];
  }
  sApOutlineFrame = 0;
  sApOutlineOn = TRUE;
}

void ApFigureOutlineStep(void) {
  u16* buf = gPaletteManager.buf;
  u8 i, t, green;

  // Arms copy head colors.
  buf[FIGURE_PAL * 16 + 3] = buf[FIGURE_PAL * 16 + 7];
  buf[FIGURE_PAL * 16 + 4] = buf[FIGURE_PAL * 16 + 8];
  buf[FIGURE_PAL * 16 + 5] = buf[FIGURE_PAL * 16 + 9];
  buf[FIGURE_PAL * 16 + 6] = buf[FIGURE_PAL * 16 + 9];

  for (i = 0; i < 16; i++) {
    buf[OUTLINE_PAL * 16 + i] = buf[FIGURE_PAL * 16 + i];
  }
  t = sApOutlineFrame++ & 31;
  green = (u8)(21 + (t < 16 ? t : 31 - t) * 10 / 15);
  buf[OUTLINE_PAL * 16 + 5] = (u16)(green << 5);
  buf[OUTLINE_PAL * 16 + 6] = (u16)((green - 6) << 5);
}

void ApFigureOutlineOff(struct GameState* g) {
  u8 i;

  for (i = 0; i < 16; i++) {
    gPaletteManager.buf[OUTLINE_PAL * 16 + i] = sApOutlineSaved[i];
  }
  for (i = 0; i < 4; i++) {
    gPaletteManager.buf[FIGURE_PAL * 16 + 3 + i] = sApArmSaved[i];
  }
  sApOutlineOn = FALSE;
}

// Form ring
#define RING_TILES 10
#define RING_STEP 256  // full turn is 2560
#define RING_X 121
#define RING_Y 86
#define RING_OPEN_FRAMES 12
#define RING_FLY_FRAMES 30

enum { RING_OPENING, RING_OPEN, RING_PICKED, RING_CLOSING, RING_GONE };

// Zero 2's menu order
static const u8 sRingForm[RING_TILES] = {
    0,
    AP_FORM_ACTIVE + 1,
    AP_FORM_ENERGY + 1,
    AP_FORM_DEFENSE + 1,
    AP_FORM_RISE + 1,
    AP_FORM_POWER + 1,
    AP_FORM_ERASE + 1,
    AP_FORM_X + 1,
    AP_FORM_PROTO + 1,
    AP_FORM_ULTIMATE + 1,
};

EWRAM_DATA static u8 sApRingPhase = RING_GONE;
EWRAM_DATA static u8 sApRingFrame = 0;
EWRAM_DATA static u8 sApRingSel = 0;
EWRAM_DATA static s16 sApRingTurn = 0;
EWRAM_DATA static u16 sApRingRadius = 0;  // 0..256
EWRAM_DATA static bool8 sApPicked = FALSE;
EWRAM_DATA static bool8 sApPanelUp = FALSE;

EWRAM_DATA static u8 sApRingDim = 0;  // 0..7, out of 16

static void ApDimColors(u16* c, u8 n) {
  u32 k = 16 - sApRingDim;
  u8 i;

  for (i = 0; i < n; i++) {
    u32 v = c[i];
    c[i] = (u16)((((v & 0x1F) * k >> 4) & 0x1F) | ((((v >> 5) & 0x1F) * k >> 4) << 5) |
                 ((((v >> 10) & 0x1F) * k >> 4) << 10));
  }
}

// Skips text and figure palettes.
static void ApRingDim(void) {
  u16* pltt = (u16*)PLTT;
  u8 b;

  for (b = 1; b < 16; b++) {
    if (b != 7 && b != 15) ApDimColors(pltt + b * 16, 16);
  }
}

EWRAM_DATA static struct WramBlendRegister sApBlendSaved = {0};

static void ApSetRingDim(u8 dim) {
  if (dim != 0 && sApRingDim == 0) {
    sApBlendSaved = gBlendRegBuffer;
    gBlendRegBuffer.bldclt = BLDCNT_TGT2_BG1 | BLDCNT_TGT2_BG2 | BLDCNT_TGT2_BG3;
    gBlendRegBuffer.bldalpha = BLDALPHA_BLEND(9, 7);
  }
  if (dim == 0 && sApRingDim != 0) {
    gBlendRegBuffer = sApBlendSaved;
  }
  sApRingDim = dim;
}

// 5-bit RGB
static const u8 sFormTint[1 + AP_FORM_ULTIMATE + 1][3] = {
    {0, 0, 0},    {31, 26, 4},  {31, 10, 24}, {14, 28, 6},  {31, 31, 31},
    {22, 14, 31}, {31, 16, 3},  {8, 14, 31},  {20, 21, 24}, {31, 6, 6},
};

EWRAM_DATA static u8 sApTintForm = 0;
EWRAM_DATA static u8 sApTintFrames = 0;  // runs out after leaving Status page

// Color spreads from body, to arms and head, to feet.
#define SPREAD_EACH 16
#define SPREAD_FRAMES 30
static const u8 sSpreadStart[16] = {0, 0, 0, 7, 7, 7, 7, 7, 7, 7, 0, 0, 0, 14, 14, 14};
EWRAM_DATA static u8 sApTintFrom = 0;
EWRAM_DATA static u8 sApSpread = 0;  // 0 when done

static void ApTint(u16 c, u8 form, s32* rgb) {
  const u8* hue = sFormTint[form];
  s32 l;

  rgb[0] = c & 31;
  rgb[1] = (c >> 5) & 31;
  rgb[2] = (c >> 10) & 31;
  if (form == 0) return;
  l = rgb[0] > rgb[1] ? rgb[0] : rgb[1];
  if (rgb[2] > l) l = rgb[2];
  l = l * 5 / 4;
  if (l > 31) l = 31;
  rgb[0] = (hue[0] * l / 31 * 7 + rgb[0]) / 8;
  rgb[1] = (hue[1] * l / 31 * 7 + rgb[1]) / 8;
  rgb[2] = (hue[2] * l / 31 * 7 + rgb[2]) / 8;
}

static const u8 sEdgeColor[7] = {0, 0, 0, 8, 10, 11, 12};

static void ApEdgeColors(u32* row) {
  u32 v = *row;
  u32 out = 0;
  u8 i, c;

  for (i = 0; i < 32; i += 4) {
    c = (v >> i) & 15;
    if (c >= 3 && c < 7) c = sEdgeColor[c];
    out |= (u32)c << i;
  }
  *row = out;
}

void ApFigureEdges(void) {
  u32* tiles = (u32*)(VRAM + (u32)CHAR_BASE(1));
  u8 i;

  for (i = 0; i < 4; i++) {
    ApEdgeColors(&tiles[(0x180 + i) * 8 + 6]);
    ApEdgeColors(&tiles[(0x180 + i) * 8 + 7]);
    ApEdgeColors(&tiles[(0x19C + i) * 8 + 0]);
    ApEdgeColors(&tiles[(0x19C + i) * 8 + 1]);
  }
}

static void ApFormPalette(void) {
  u16* pltt = (u16*)PLTT;
  u8 i, j;
  s32 from[3], to[3], w, glow, v;

  if (sApTintFrames == 0 || gGameState.mode[0] != MODE_MENU) {
    gPaletteManager.post_process = NULL;
    return;
  }
  sApTintFrames--;
  if (!sApOutlineOn) {
    for (i = 0; i < 16; i++) pltt[OUTLINE_PAL * 16 + i] = pltt[FIGURE_PAL * 16 + i];
  }
  for (i = 3; i < 16; i++) {
    ApTint(pltt[FIGURE_PAL * 16 + i], sApTintForm, to);
    w = 256;
    if (sApSpread != 0) {
      ApTint(pltt[FIGURE_PAL * 16 + i], sApTintFrom, from);
      w = ((s32)sApSpread - sSpreadStart[i]) * 256 / SPREAD_EACH;
      if (w < 0) w = 0;
      if (w > 256) w = 256;
    }
    glow = w * (256 - w) >> 10;  // peaks at 16 halfway
    for (j = 0; j < 3; j++) {
      v = (sApSpread != 0 ? (from[j] * (256 - w) + to[j] * w) >> 8 : to[j]) + glow;
      to[j] = v > 31 ? 31 : v;
    }
    pltt[FIGURE_PAL * 16 + i] = (u16)(to[0] | (to[1] << 5) | (to[2] << 10));
  }
  // Border tiles hold part of figure.
  for (i = 7; i < 16; i++) pltt[OUTLINE_PAL * 16 + i] = pltt[FIGURE_PAL * 16 + i];
  for (i = 3; i < 7; i++) pltt[OUTLINE_PAL * 16 + sEdgeColor[i]] = pltt[FIGURE_PAL * 16 + i];
  if (sApSpread != 0 && ++sApSpread > SPREAD_FRAMES) sApSpread = 0;
  if (sApRingDim != 0) ApRingDim();
  if (sApPanelUp) pltt[0] = (u16)((gPaletteManager.filter[0] / 8) << 10);  // EX Skills box navy
}

// Chip plate, 20x20
static const u32 sFormPlateTiles[16][8] = {
    {0x66666660, 0x22222226, 0x11111126, 0x11111126, 0x11111126, 0x11111126, 0x11111126, 0x11111126},
    {0x55555566, 0x22222222, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111},
    {0x00000555, 0x00004222, 0x00004211, 0x00004211, 0x00004211, 0x00004211, 0x00004211, 0x00004211},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000},
    {0x11111126, 0x11111126, 0x11111125, 0x11111125, 0x11111125, 0x11111125, 0x11111125, 0x11111125},
    {0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111, 0x11111111},
    {0x00004211, 0x00004211, 0x00004211, 0x00004211, 0x00004211, 0x00004211, 0x00004211, 0x00004211},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000},
    {0x11111125, 0x11111125, 0x22222225, 0x44444440, 0x00000000, 0x00000000, 0x00000000, 0x00000000},
    {0x11111111, 0x11111111, 0x22222222, 0x44444444, 0x00000000, 0x00000000, 0x00000000, 0x00000000},
    {0x00004211, 0x00004211, 0x00004222, 0x00000444, 0x00000000, 0x00000000, 0x00000000, 0x00000000},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000},
    {0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000},
};

// Zero 2's form icons
static const u32 sFormIconTiles[4][4][8] = {
    {
        {0x00000000, 0x00000000, 0x90000000, 0xA9770000, 0xBA937000, 0xBBA88700, 0xABB36690, 0x7ABA3690},
        {0x00000000, 0x09AAAA99, 0x0099BBBA, 0x00999ABB, 0x000999AB, 0x0007799A, 0x00778879, 0x00788838},
        {0x87ABA390, 0x8799BBA0, 0x87779990, 0xA7777000, 0xB3877700, 0x36687870, 0x33337770, 0x77770000},
        {0x08778888, 0x33387777, 0x36663A97, 0x8366ABBB, 0x0883AAAB, 0x0008AAAA, 0x000099AA, 0x00000099},
    },
    {
        {0x00000000, 0x00000000, 0xC0000000, 0xDC770000, 0xEDC37000, 0xEED88700, 0xDEE366C0, 0x7DED36C0},
        {0x00000000, 0x0CDDDDCC, 0x00CCEEED, 0x00CCCDEE, 0x000CCCDE, 0x00077CCD, 0x0077887C, 0x00788838},
        {0x87DED3C0, 0x87CCEED0, 0x8777CCC0, 0xD7777000, 0xE3877700, 0x36687870, 0x33337770, 0x77770000},
        {0x08778888, 0x33387777, 0x36663DC7, 0x8366DEEE, 0x0883DDDE, 0x0008DDDD, 0x0000CCDD, 0x000000CC},
    },
    {
        {0x00000000, 0x00000000, 0x90000000, 0xA9770000, 0xBA937000, 0xBBA88700, 0xABB36690, 0x7ABA3690},
        {0x00000000, 0x09AAAA99, 0x0099BBBA, 0x00999ABB, 0x000999AB, 0x0007799A, 0x00778879, 0x00788838},
        {0x87ABA390, 0x8799BBA0, 0x87779990, 0xA7777000, 0xB3877700, 0x36687870, 0x33337770, 0x77770000},
        {0x08778888, 0x33387777, 0x36663A97, 0x8366ABBB, 0x0883AAAB, 0x0008AAAA, 0x000099AA, 0x00000099},
    },
    {
        {0x00000000, 0x00000000, 0x70000000, 0x87770000, 0x987A7000, 0x99833700, 0x899A6670, 0x7898A670},
        {0x00000000, 0x07888877, 0x00779998, 0x00777899, 0x00077789, 0x00077778, 0x00773377, 0x007333A3},
        {0x37898A70, 0x37779980, 0x37777770, 0x87777000, 0x9A377700, 0xA6637370, 0xAAAA7770, 0x77770000},
        {0x03773333, 0xAAA37777, 0xA666A877, 0x3A668999, 0x033A8889, 0x00038888, 0x00007788, 0x00000077},
    },
};

// Zero 2's icon colors, chip plate grays at 1, 2, 4, 5, 6
static const u16 sFormIconPals[7][16] = {
    {0x0000, 0x2109, 0x3DAD, 0x6AD2, 0x6716, 0x73DB, 0x7FFF, 0x34A0, 0x4588, 0x2053, 0x2C9A, 0x315F, 0x30CD, 0x4115, 0x515D, 0x0000},
    {0x0000, 0x2109, 0x3DAD, 0x6AD2, 0x6716, 0x73DB, 0x7FFF, 0x34A0, 0x4588, 0x3189, 0x466C, 0x6F57, 0x2D25, 0x2D68, 0x41CD, 0x0000},
    {0x0000, 0x2109, 0x3DAD, 0x6AD2, 0x6716, 0x73DB, 0x7FFF, 0x34A0, 0x4588, 0x19EF, 0x1A7A, 0x033F, 0x4D2B, 0x61EB, 0x7E68, 0x0000},
    {0x0000, 0x2109, 0x3DAD, 0x6AD2, 0x6716, 0x73DB, 0x7FFF, 0x34A0, 0x4588, 0x0DA8, 0x126C, 0x1351, 0x0000, 0x0000, 0x0000, 0x0000},
    {0x0000, 0x2109, 0x3DAD, 0x6AD2, 0x6716, 0x73DB, 0x7FFF, 0x34A0, 0x4588, 0x44CC, 0x6110, 0x75D4, 0x0000, 0x0000, 0x0000, 0x0000},
    {0x0000, 0x2109, 0x3DAD, 0x6AD2, 0x6716, 0x73DB, 0x7FFF, 0x34A0, 0x4588, 0x1596, 0x0DBF, 0x0ABF, 0x0000, 0x0000, 0x0000, 0x0000},
    {0x0000, 0x2109, 0x3DAD, 0x3933, 0x6716, 0x73DB, 0x7FFF, 0x2C50, 0x2C9A, 0x393F, 0x7F1F, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000},
};

// Tiles 64..95 and OBJ palettes 8..14 free on Status screen.
#define FORM_PLATE_TILE 64
#define FORM_ICON_TILE 80

// helmet, OBJ palette
static const u8 sFormIcon[1 + AP_FORM_ULTIMATE + 1][2] = {
    {0, 8}, {0, 10}, {1, 8}, {2, 11}, {0, 9}, {2, 12}, {2, 13}, {1, 10}, {1, 9}, {3, 14},
};

static void ApLoadFormIcons(void) {
  MemCopy32(sFormPlateTiles, (void*)(VRAM + BG_VRAM_SIZE + FORM_PLATE_TILE * 32), sizeof(sFormPlateTiles));
  MemCopy32(sFormIconTiles, (void*)(VRAM + BG_VRAM_SIZE + FORM_ICON_TILE * 32), sizeof(sFormIconTiles));
  MemCopy32(sFormIconPals, &gPaletteManager.buf[256 + 8 * 16], sizeof(sFormIconPals));
}

struct ApFormIconSprite {
  struct MetaspriteHeader hdr[5];
  struct Subsprite part[10];
};

// Helmets 0..3, then chip_icon's locked frame
static const struct ApFormIconSprite sFormIconSprite = {
    hdr : {
      {ofs : 20, subspriteCount : 2, texture : 0},
      {ofs : 28, subspriteCount : 2, texture : 0},
      {ofs : 36, subspriteCount : 2, texture : 0},
      {ofs : 44, subspriteCount : 2, texture : 0},
      {ofs : 52, subspriteCount : 2, texture : 0},
    },
    part : {
      {tileNum : 16, size : 1, shape : 0, x : 0, y : 0},
      {tileNum : 0, size : 2, shape : 0, x : -2, y : -2},
      {tileNum : 20, size : 1, shape : 0, x : 0, y : 0},
      {tileNum : 0, size : 2, shape : 0, x : -2, y : -2},
      {tileNum : 24, size : 1, shape : 0, x : 0, y : 0},
      {tileNum : 0, size : 2, shape : 0, x : -2, y : -2},
      {tileNum : 28, size : 1, shape : 0, x : 0, y : 0},
      {tileNum : 0, size : 2, shape : 0, x : -2, y : -2},
      {tileNum : 512 + 24 - FORM_PLATE_TILE, size : 1, shape : 0, x : 0, y : 0},
      {tileNum : 0, size : 2, shape : 0, x : -2, y : -2},
    },
};

static void ApSetFormIcon(struct Widget* w, u8 form) {
  (w->s).spr.sprites = (struct MetaspriteHeader*)sFormIconSprite.hdr;
  (w->s).spr.spriteIdx = sFormIcon[form][0];
  (w->s).spr.oam.tileNum = FORM_PLATE_TILE;
  ForceEntityPalette(&w->s, sFormIcon[form][1]);
}

static bool32 ApFormOwned(u8 form) { return form == 0 || (gApSavedata.formOwned & (1 << (form - 1))); }

// 0..256, slows at end
static s32 ApRingEase(u8 t) {
  s32 k = 256 - (t << 8) / RING_OPEN_FRAMES;
  return 256 - ((k * k >> 8) * k >> 8);
}

static void ApRingTilePos(u8 i, s32* x, s32* y, s32* depth) {
  u8 angle = (u8)((640 - i * RING_STEP + sApRingTurn) / 10);

  *x = RING_X - 8 + Cos(angle, 42 * sApRingRadius >> 8);
  *y = RING_Y - 8 + Sin(angle, 24 * sApRingRadius >> 8);
  *depth = SIN(angle);
}

static void ApFormTile_Init(struct Widget* w);
static void ApFormTile_Update(struct Widget* w);
static void ApFormTile_Die(struct Widget* w);

// clang-format off
const WidgetRoutine gApFormTileRoutine = {
    [ENTITY_INIT] =      (void*)ApFormTile_Init,
    [ENTITY_UPDATE] =    (void*)ApFormTile_Update,
    [ENTITY_DIE] =       (void*)ApFormTile_Die,
    [ENTITY_DISAPPEAR] = (void*)DeleteWidget,
    [ENTITY_EXIT] =      (void*)DeleteEntity,
};
// clang-format on

static void ApFormTile_Init(struct Widget* w) {
  SET_WIDGET_ROUTINE(w, ENTITY_UPDATE);
  InitNonAffineMotion(&w->s);
  (w->s).flags |= DISPLAY;
  if (ApFormOwned(sRingForm[(w->s).work[0]])) {
    ApSetFormIcon(w, sRingForm[(w->s).work[0]]);
  } else {
    (w->s).spr.sprites = (struct MetaspriteHeader*)sFormIconSprite.hdr;
    (w->s).spr.spriteIdx = 4;
    (w->s).spr.oam.tileNum = FORM_PLATE_TILE;
    ForceEntityPalette(&w->s, 4);
  }
  ApFormTile_Update(w);
}

// Invisible, tints figure.
static void ApFigureTint_Update(struct Widget* w) {
  struct GameState* g = &gGameState;

  (w->s).flags &= ~DISPLAY;
  if (MENU->unk_4c != 0 && MENU->unk_4d != 0) {
    SET_WIDGET_ROUTINE(w, ENTITY_DISAPPEAR);
    return;
  }
  if (sApRingPhase == RING_GONE && sApTintForm != gApSavedata.form) {
    sApTintFrom = sApTintForm;
    sApTintForm = gApSavedata.form;
    sApSpread = 1;
  }
  sApTintFrames = 2;
  gPaletteManager.post_process = ApFormPalette;
  if ((g->menuBgMap1[7 * 32 + 12] >> 12) != OUTLINE_PAL) ApFigureBorderPal(g, OUTLINE_PAL);
}

static void ApFormTile_Update(struct Widget* w) {
  s32 x, y, depth, k;
  bool32 flying;

  if ((w->s).work[1]) {
    ApFigureTint_Update(w);
    return;
  }

  if (sApRingPhase == RING_GONE) {
    (w->s).flags &= ~DISPLAY;
    SET_WIDGET_ROUTINE(w, ENTITY_DISAPPEAR);
    return;
  }
  ApRingTilePos((w->s).work[0], &x, &y, &depth);
  flying = sApPicked && sApRingPhase == RING_CLOSING && (w->s).work[0] == sApRingSel;
  if (flying) {
    k = (sApRingFrame << 8) / RING_FLY_FRAMES;
    k = k * k * (768 - 2 * k) >> 16;
    x = RING_X - 8;
    y = RING_Y + 16 - (24 * k >> 8) - Sin(k >> 1, 12);
    depth = 1;
  }
  (w->s).coord.x = PIXEL(x);
  (w->s).coord.y = PIXEL(y);
  (w->s).spr.oam.priority = depth < 0 ? 1 : 0;
  (w->s).spr.oam.objMode = depth < 0 ? 1 : 0;  // behind hologram
  if ((sApRingRadius < 96 && !flying) || (sApRingPhase == RING_PICKED && (w->s).work[0] == sApRingSel && (sApRingFrame & 2))) {
    (w->s).flags &= ~DISPLAY;
  } else {
    (w->s).flags |= DISPLAY;
  }
}

static void ApFormTile_Die(struct Widget* w) { SET_WIDGET_ROUTINE(w, ENTITY_EXIT); }

static void ApRingCursorTo(struct GameState* g) {
  s32 x, y, depth;

  ApRingTilePos(sApRingSel, &x, &y, &depth);
  (MENU->cursor)->px = (u16)x;
  (MENU->cursor)->py = (u16)y;
}

u8 ApFormSelected(void) { return sRingForm[sApRingSel]; }

// Form info, covers header while ring is open.
#define PANEL_BOTTOM 48
#define BOTTOM_LINE_Y 144
#define PANEL_GROW 10  // frames
#define PANEL_FADE 16  // frames
#define STATS_X 20

extern const char_t gApFormInfoNormal[];
extern const char_t gApFormInfoEnergy[];
extern const char_t gApFormInfoErase[];
extern const char_t gApFormInfoDefense[];
extern const char_t gApFormInfoRise[];
extern const char_t gApFormInfoPower[];
extern const char_t gApFormInfoActive[];
extern const char_t gApFormInfoX[];
extern const char_t gApFormInfoProto[];
extern const char_t gApFormInfoUltimate[];
extern const char_t gApFormStatsNormal[];
extern const char_t gApFormStatsEnergy[];
extern const char_t gApFormStatsErase[];
extern const char_t gApFormStatsDefense[];
extern const char_t gApFormStatsRise[];
extern const char_t gApFormStatsPower[];
extern const char_t gApFormStatsActive[];
extern const char_t gApFormStatsX[];
extern const char_t gApFormStatsProto[];
extern const char_t gApFormStatsUltimate[];

static const char_t* const sFormInfo[1 + AP_FORM_ULTIMATE + 1] = {
    gApFormInfoNormal, gApFormInfoEnergy, gApFormInfoErase, gApFormInfoDefense, gApFormInfoRise,
    gApFormInfoPower,  gApFormInfoActive, gApFormInfoX,     gApFormInfoProto,   gApFormInfoUltimate,
};

// Normal is 2 stars, only differences shown.
static const char_t* const sFormStats[1 + AP_FORM_ULTIMATE + 1] = {
    gApFormStatsNormal, gApFormStatsEnergy, gApFormStatsErase, gApFormStatsDefense, gApFormStatsRise,
    gApFormStatsPower,  gApFormStatsActive, gApFormStatsX,     gApFormStatsProto,   gApFormStatsUltimate,
};
static const u8 sFormStars[1 + AP_FORM_ULTIMATE + 1][3] = {
    {2, 2, 2}, {3, 1, 1}, {3, 1, 0}, {1, 4, 3}, {3, 3, 0},
    {4, 3, 1}, {4, 1, 0}, {4, 3, 1}, {4, 1, 1}, {3, 3, 3},
};

EWRAM_DATA static char_t sApStarRows[3 * 7 + 1] = {0};
EWRAM_DATA static struct WramWindowRegister sApWinSaved = {0};
EWRAM_DATA static u8 sApPanelH[2] = {0};  // half height, this frame and last
EWRAM_DATA static u8 sApPanelT = 0;

// WIN0: panel
// WIN1: bottom line, doesn't fade
static void ApHeaderPanel(s32 k) {
  u8 h = (u8)((PANEL_BOTTOM / 2) * k >> 8);

  sApPanelH[1] = sApPanelH[0];
  sApPanelH[0] = h;
  if (k == 0) {
    if (sApPanelUp) gWindowRegBuffer = sApWinSaved;
    sApPanelUp = FALSE;
    return;
  }
  if (!sApPanelUp) sApWinSaved = gWindowRegBuffer;
  sApPanelUp = TRUE;
  gWindowRegBuffer.winH.half[0] = DISPLAY_WIDTH;
  gWindowRegBuffer.winH.half[1] = DISPLAY_WIDTH;
  gWindowRegBuffer.winV.half[0] = (u16)(((PANEL_BOTTOM / 2 - h) << 8) | (PANEL_BOTTOM / 2 + h));
  gWindowRegBuffer.winV.half[1] = (BOTTOM_LINE_Y << 8) | DISPLAY_HEIGHT;
  gWindowRegBuffer.winin[0] = WININ_WIN0_BG0 | WININ_WIN0_CLR;
  gWindowRegBuffer.winin[1] = 0x1F;
  gWindowRegBuffer.winin[2] = 0x3F;
  gWindowRegBuffer.dispcnt |= DISPCNT_WIN0_ON | DISPCNT_WIN1_ON;
}

static void ApHeaderPanelStep(bool32 closing) {
  s32 k;

  if (closing) {
    sApPanelT = sApPanelT > 3 ? sApPanelT - 3 : 0;
  } else if (sApPanelT < PANEL_GROW + PANEL_FADE) {
    sApPanelT++;
  }
  k = 256 - (sApPanelT << 8) / PANEL_GROW;
  k = sApPanelT >= PANEL_GROW ? 256 : 256 - ((k * k >> 8) * k >> 8);
  ApHeaderPanel(k != 0 ? k : 1);
  gBlendRegBuffer.bldclt &= ~(BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_DARKEN);
  if (sApPanelT > PANEL_GROW && sApPanelT < PANEL_GROW + PANEL_FADE) {
    gBlendRegBuffer.bldclt |= BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_DARKEN;
    gBlendRegBuffer.bldy = (u16)(16 - (sApPanelT - PANEL_GROW) * 16 / PANEL_FADE);
  }
}

void ApPrintFormInfo(u8 form) {
  char_t* c = sApStarRows;
  u8 row, i;

  // Text waits for panel to open.
  if (sApPanelT <= PANEL_GROW || sApPanelH[0] < PANEL_BOTTOM / 2 || sApPanelH[1] < PANEL_BOTTOM / 2) return;
  if (!ApFormOwned(form)) return;
  PrintString(sFormInfo[form], 1, 0);
  for (row = 0; row < 3 && sFormStars[form][row] != 0; row++) {
    if (row != 0) *c++ = AP_CHAR_LF;
    *c++ = AP_CHAR_RED;
    for (i = 0; i < sFormStars[form][row]; i++) *c++ = AP_CHAR_STAR_FULL;
    *c++ = AP_CHAR_RED_END;
    for (; i < 4; i++) *c++ = AP_CHAR_STAR_EMPTY;
  }
  *c = AP_CHAR_END;
  PrintString(sFormStats[form], STATS_X, 0);
  PrintString(sApStarRows, STATS_X + 6, 0);
}

void ApFormFocusLoop(struct GameState* g) {
  u8 i;
  s32 k;
  s16 target;
  struct Widget* cursor;

  if (sApRingPhase != RING_OPEN) MENU->unk_51 = 1;
  switch (MENU->unk_4b) {
    case 0:
      ApLoadFormIcons();
      sApRingSel = 0;
      for (i = 0; i < RING_TILES; i++) {
        if (sRingForm[i] == gApSavedata.form) sApRingSel = i;
      }
      for (i = 0; i < RING_TILES; i++) {
        struct Widget* w = (struct Widget*)AllocEntityLast(gWidgetHeaderPtr);
        if (w != NULL) {
          INIT_WIDGET_ROUTINE(w, AP_WIDGET_FORM_TILE);
          (w->s).work[0] = i;
          (w->s).work[1] = 0;
        }
      }
      sApRingPhase = RING_OPENING;
      sApRingFrame = 0;
      sApPanelT = 0;
      ApHeaderPanel(1);
      sApRingRadius = 0;
      sApRingTurn = (s16)(sApRingSel * RING_STEP);
      MENU->unk_4b++;
      break;

    case 1:
      target = (s16)(sApRingSel * RING_STEP);
      ApHeaderPanelStep(sApRingPhase == RING_CLOSING);
      if (sApRingPhase == RING_OPENING) {
        k = ApRingEase(++sApRingFrame);
        sApRingRadius = (u16)k;
        ApSetRingDim((u8)(k * 7 >> 8));
        sApRingTurn = (s16)(target - (2560 * (256 - k) >> 8));
        if (sApRingFrame == RING_OPEN_FRAMES) {
          sApRingPhase = RING_OPEN;
          sApRingTurn = target;
          // CreateSquareCursor, drawn over plates
          cursor = (struct Widget*)AllocEntityFirst(gWidgetHeaderPtr);
          if (cursor != NULL) {
            INIT_WIDGET_ROUTINE(cursor, 2);
            (cursor->s).unk_28 = (void*)g;
            (cursor->s).work[0] = FALSE;
            (cursor->s).work[1] = 0;
          }
          MENU->cursor = (struct SquareCursorWidget*)cursor;
          ApRingCursorTo(g);
        }
        break;
      }
      if (sApRingPhase == RING_PICKED) {
        if (++sApRingFrame == 8) {
          sApRingPhase = RING_CLOSING;
          sApRingFrame = 0;
        }
        break;
      }
      if (sApRingPhase == RING_CLOSING) {
        k = ApRingEase(++sApRingFrame < RING_OPEN_FRAMES ? sApRingFrame : RING_OPEN_FRAMES);
        sApRingRadius = (u16)(256 - k);
        ApSetRingDim((u8)((256 - k) * 7 >> 8));
        sApRingTurn = (s16)(target + (2560 * k >> 8));
        if (sApRingFrame == (sApPicked ? RING_FLY_FRAMES : RING_OPEN_FRAMES)) {
          sApRingPhase = RING_GONE;
          ApSetRingDim(0);
          ApHeaderPanel(0);
          g->mode[3] = 0;
        }
        break;
      }

      if (sApRingTurn != target) {
        sApRingTurn += (s16)((target - sApRingTurn) / 3);
        if (sApRingTurn - target < 8 && target - sApRingTurn < 8) sApRingTurn = target;
      }
      if (gJoypad[0].pressed & A_BUTTON) {
        if (!ApFormOwned(sRingForm[sApRingSel])) {
          PlaySound(SE_NOT_ALLOWED);
          break;
        }
        gApSavedata.form = sRingForm[sApRingSel];
        PlaySound(SE_YES);
      } else if (gJoypad[0].pressed & B_BUTTON) {
        PlaySound(SE_NO);
      } else {
        if (gJoypad[0].field3_0x6 & DPAD_RIGHT) {
          sApRingSel = (sApRingSel + 1) % RING_TILES;
          if (sApRingSel == 0) sApRingTurn -= RING_TILES * RING_STEP;
          PlaySound(SE_CURSOR);
        }
        if (gJoypad[0].field3_0x6 & DPAD_LEFT) {
          sApRingSel = (sApRingSel + RING_TILES - 1) % RING_TILES;
          if (sApRingSel == RING_TILES - 1) sApRingTurn += RING_TILES * RING_STEP;
          PlaySound(SE_CURSOR);
        }
        ApRingCursorTo(g);
        break;
      }
      (MENU->cursor)->dead = TRUE;
      sApPicked = (gJoypad[0].pressed & A_BUTTON) != 0;
      sApRingPhase = sApPicked ? RING_PICKED : RING_CLOSING;
      sApRingFrame = 0;
      break;
  }
}

extern const char_t gApFormNameNormal[];
extern const char_t gApFormNameEnergy[];
extern const char_t gApFormNameErase[];
extern const char_t gApFormNameDefense[];
extern const char_t gApFormNameRise[];
extern const char_t gApFormNamePower[];
extern const char_t gApFormNameActive[];
extern const char_t gApFormNameX[];
extern const char_t gApFormNameProto[];
extern const char_t gApFormNameUltimate[];
extern const char_t gApFormNameLocked[];

static const char_t* const sFormNames[1 + AP_FORM_ULTIMATE + 1] = {
    gApFormNameNormal, gApFormNameEnergy, gApFormNameErase, gApFormNameDefense, gApFormNameRise,
    gApFormNamePower,  gApFormNameActive, gApFormNameX,     gApFormNameProto,   gApFormNameUltimate,
};

const char_t* ApFormName(u8 form) { return ApFormOwned(form) ? sFormNames[form] : gApFormNameLocked; }

void ApCreateFigureTint(struct GameState* g) {
  struct Widget* w = (struct Widget*)AllocEntityLast(gWidgetHeaderPtr);

  sApRingPhase = RING_GONE;
  sApRingDim = 0;
  sApPanelUp = FALSE;
  sApOutlineOn = FALSE;
  sApTintForm = gApSavedata.form;
  sApSpread = 0;
  if (w != NULL) {
    INIT_WIDGET_ROUTINE(w, AP_WIDGET_FORM_TILE);
    (w->s).work[0] = 0;
    (w->s).work[1] = 1;
  }
}

#endif /* AP */
