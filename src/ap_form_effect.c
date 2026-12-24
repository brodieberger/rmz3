#include "ap.h"
#include "collision.h"
#include "constants/armor.h"
#include "constants/zero.h"
#include "constants/cyberelf.h"
#include "global.h"
#include "zero.h"

#if AP

// Zero 2's form bonuses 0x083359f4, combos 0x08335abd
// combo: saber routines in idle.c, 5 is up slash
static const struct {
  s8 buster;
  s8 saber;
  s8 rod;
  s8 shield;
  u8 combo[3];
  u8 color;
} sForms[1 + AP_FORM_ULTIMATE + 1] = {
    {0, 0, 0, 0, {1, 2, 3}, ZERO_COLOR_NEUTRAL},      // Normal
    {1, 0, 0, 0, {2, 2, 1}, ZERO_COLOR_THUNDER},      // Energy
    {0, 0, 0, 0, {2, 0, 0}, ZERO_COLOR_PINK},         // Erase
    {0, -4, 0, 2, {1, 2, 3}, ZERO_COLOR_LIGHT},       // Defense
    {0, 0, 0, 0, {1, 2, 5}, ZERO_COLOR_ABSORBER},     // Rise
    {1, 2, 1, 1, {3, 0, 0}, ZERO_COLOR_VIOLET},       // Power
    {0, 0, 0, 0, {1, 0, 0}, ZERO_COLOR_FLAME},        // Active
    {2, 0, 0, 0, {2, 0, 0}, ZERO_COLOR_ICE},          // X
    {2, 2, 2, 2, {1, 0, 0}, ZERO_COLOR_PROTO},        // Proto
    {1, 1, 1, 1, {1, 2, 3}, ZERO_COLOR_ULTIMATE},     // Ultimate
};

static u8 ApFormNow(void) { return ApInDemo() ? 0 : gApSavedata.form; }

bool32 ApFormOn(u8 form) { return ApFormNow() == form + 1; }

// Thrown shield cuts bullets too.
void ApShieldFlyErase(struct Body* b, struct Zero* z) {
  if (!ApFormOn(AP_FORM_ERASE) && !isElfUsed_2(z, ELF_ILETHAS)) return;
  b->nature = (b->collisions)->nature | BODY_NATURE_ILETHAS;
  b->forceFlags |= FORCE_NATURE;
}

u8 ApZeroColor(u8 chip) {
  if (ApInDemo()) return chip;
  if (gApSeedConfig.zeroColor == AP_ZERO_COLOR_FIXED) return gApSeedConfig.zeroFixedColor;
  if (ApFormNow() == 0 || (chip != BODY_CHIP_NONE && gApSeedConfig.zeroColor == AP_ZERO_COLOR_BODY_CHIP)) return chip;
  return sForms[ApFormNow()].color;
}

s8 ApFormBusterBonus(void) { return sForms[ApFormNow()].buster; }
s8 ApFormSaberBonus(void) { return sForms[ApFormNow()].saber; }
s8 ApFormRodBonus(void) { return sForms[ApFormNow()].rod; }
s8 ApFormShieldBonus(void) { return sForms[ApFormNow()].shield; }

EWRAM_DATA static u8 sSlashStep = 0;

u8 ApFormFirstSlash(void) {
  sSlashStep = 0;
  return sForms[ApFormNow()].combo[0];
}

// Energy's 2-2-1 still chains on bosses.
s16 ApFormComboLv(void) { return ApFormOn(AP_FORM_ENERGY) ? sSlashStep + 1 : -1; }

// Returns 0 when combo ends.
u8 ApFormNextSlash(u8 presses) {
  if (sSlashStep == 2 || presses <= sSlashStep) return 0;
  if (!ApHasWeaponAbility(sSlashStep == 0 ? AP_MOD_SABER_SLASH2 : AP_MOD_SABER_SLASH3)) return 0;
  if (sForms[ApFormNow()].combo[sSlashStep + 1] == 0) return 0;
  return sForms[ApFormNow()].combo[++sSlashStep];
}

u8 ApFormHardness(void) {
  if (ApFormOn(AP_FORM_DEFENSE)) return LITTLE_HARD;
  if (ApFormOn(AP_FORM_PROTO)) return HARDNESS_WEAK;
  return 0;
}

#endif /* AP */
