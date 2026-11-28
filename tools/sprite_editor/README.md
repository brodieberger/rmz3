# Zero Sprite Editor

Paint Zero's animations and his saber trails from the rmz3 decomp a frame at a time, in the
browser, and save them straight back into the decomp. Each frame is one whole picture. On save,
the page cuts it into 8x8 tiles and the game's hardware-sprite boxes, and rewrites the files the
build reads.

Needs only Python 3. Nothing to install.

```
tools/sprite_editor/start.sh
```

starts it and opens <http://localhost:8766> in your browser, from any folder. Ctrl+C stops it.
If it is already running, it just opens the page. On Windows, run it in WSL: the page opens in
the Windows browser. `--sprites` points it at another checkout's `sprites/`. The page's Help
button has these steps too.

- **Pick** Zero's body under Zero, or a weapon under Weapons. The saber trail, the rod and the
  guarding shield are sprites of their own, drawn over Zero while he attacks
  (`sprites/dynamic/weapon/`, those at VRAM tile 48).
- **Drawn with it** shows Zero and his weapon together, as in the game, timed by both sequences. H
  hides the partner to paint under it, **Edit it instead** swaps which one you paint. Pairs come
  from the game's tables: `sSaberMotions` in `src/weapon/saber.c`, and `sMotions` in
  `src/weapon/rod.c` by each rod attack's `rodID`, `gShieldGuardMotions` in `src/weapon/shield.c`.
  Walking, the game moves the shield by Zero's step (`sCoords`), and so does the editor. Versions
  pair by number, except the wall slash: Zero's version 2 (charged) has the trail's version 1, and
  his version 1 is no attack. The weapon starts on the body step from which their timings match
  (`weaponStart`): a step in for most saber attacks, at once for triple slash 2 and 3, the charge
  slash, the rolling slash and every rod attack. − and + shift it. Multi-phase attacks (split
  heaven) pair each version with its partner's, and only the first carries the delay, except the
  air slash's landing, where the trail switches a frame after Zero. Zero holds his last frame once
  his animation ends, while a weapon is gone at its end, as in the game. The run slash is left
  unpaired: its trail starts wherever Zero is in his run. Left unpaired because they fly off: the
  thrown shield, buster shots, blizzard arrow and burst shot. `charge_saber_64` is Omega Zero's.
  `unk_8e` is only reached from asm, unknown. rmz3-to-ap's `tools/art/check_weapon_pairs.py`
  checks all this against the game.
- **Paint** with the pencil, eraser, fill and picker, in the sprite's 16 colours. Colour 0 is
  see-through. Right-click paints 0.
- **Select** (M) moves part of a frame: drag a box, then drag inside it, or Shift + arrows. The
  moved pixels float over the art under them until Esc or another tool drops them. Delete clears
  the box.
- **Shift + arrows** moves the whole frame a pixel. **Left/right** changes frame.
- **Tile space** shows each sheet against its limit as you paint: 48 tiles for Zero (VRAM tiles
  0..47), 96 for a weapon (48..143, before the cyber elves). Past it, Save is off
  and the sheet says which frames to trim. Moving one frame of a sheet costs tiles, because its
  art stops lining up with the frames it shares the sheet with.
- **Save** writes only the animation you changed: its sheet PNGs, `metasprite.json`,
  `sheet/header.inc`, and the sheets' `-num_tiles` in `sprites.mk`. Sheets whose frames you
  did not touch stay as they are.
- **Export/Import PNG** swaps one frame with Aseprite or another editor. Keep its size and
  palette.
- **Build ROM** runs `make` for the region beside it and shows where the ROM landed, with the
  end of make's output. It builds what is saved, so it waits until you save. `DEVKITARM` comes
  from the shell that started the editor, or `/usr` if unset.

`make REGION=us` or `make REGION=jp` by hand does the same. A `FAILED` checksum line is expected
once sprites change. `git checkout sprites/` undoes everything.

Zero faces left in the editor, as the game stores him. Eight animations (teleport, Gale
Attack, the smash, two rod charges, buster-air, `unk_51`) were packed by Capcom with
overlapping pieces, which this does not do, so redrawing them at full size runs past 48 tiles.
The door is not plain tiles, so it is not listed.
