/* US + Archipelago (REGION=us AP=1). Based on from ld_script-us.ld: ROM grows to 16M among other things */
OUTPUT_FORMAT("elf32-littlearm", "elf32-bigarm", "elf32-littlearm")
OUTPUT_ARCH(arm)
MEMORY {
    ewram   : ORIGIN = 0x02000000, LENGTH = 256k
    iwram   : ORIGIN = 0x03000000, LENGTH = 32k
		rom     : ORIGIN = (0x08000000), LENGTH = 16M
}

gMaxLines = 0;
gNumMusicPlayers = 15;
gPadTerrainTail = 0;
gPadSpriteStaticTail = 0;
gPadSpriteDynamic = 0;

SECTIONS {
	. = 0x2000000;
	ewram (NOLOAD) :
	ALIGN(4)
    {
      INCLUDE "linker/ewram.txt"

      /* ARCHIPELAGO STATE. */
      . = ALIGN(4);
      __ap_ewram_start = .;
      src/ap.o (ewram_data);
      src/ap_stage_select.o (ewram_data);
      src/ap_trap.o (ewram_data);
      src/ap_import.o (ewram_data);
		src/ap_z2_chain.o (ewram_data);
      src/ap_z2_kuwagust.o (ewram_data);
      src/ap_import_elf.o (ewram_data);
      src/ap_result.o (ewram_data);
      src/ap_congrats.o (ewram_data);
      src/ap_sheets.o (ewram_data);
      src/ap_save.o (ewram_data);
      src/ap_form.o (ewram_data);
      src/ap_form_effect.o (ewram_data);
      __ap_ewram_end = .;
    } >ewram = 0x00

	. = 0x3000000;
    iwram (NOLOAD) :
    ALIGN(4)
    {
        src/libs/m4a.o(.bss.code);
        INCLUDE "linker/iwram.txt"
    } >iwram = 0x00

    . = 0x8000000;
    .text :
    ALIGN(4)
    {
      src/rom_header.o (.text);
			src/crt0.o (.text);
			src/sprite2.o (.text);
			src/sprite2.o (.rodata);
			src/sprite2.o (.data);
			src/mmbn4.o (.rodata);
			src/mmbn4.o (.text);
			src/main.o (.text);
			INCLUDE "linker/text.txt"
    } >rom = 0x00

	lib_text :
	ALIGN(4)
	{
		src/libs/m4a_1.o (.text);
		src/libs/m4a.o (.text);
		src/libs/libagbsyscall.o (.text);
		src/libs/agb_sram.o (.text);
		*libgcc.a:*_call_via_rX*.o(.text);
		*libgcc.a:*_divsi3*.o(.text);
		*libgcc.a:*_dvmd_tls*.o(.text);
		*libgcc.a:*_modsi3*.o(.text);
		*libgcc.a:*_udivsi3*.o(.text);
		*libgcc.a:*_umodsi3*.o(.text);
		*libc.a:*memcpy*.o(.text);
		*libc.a:*memset*.o(.text);
	} >rom = 0x00

	/*
	  Archipelago code and data, between the game's code and its data so every AP function
	  is inside Thumb BL range of every vanilla caller: plain calls both ways, no veneers, no
	  function pointers. .rodata moves down by this block's size, which is fine now that the
	  AP build reaches every data table by symbol (anim_loader.h STATIC_GRAPHICS) -- and
	  nothing is pinned, so .text may grow too. Vanilla's own ld scripts are untouched and
	  still byte-match.
	*/
	.ap_text :
	ALIGN(4)
	{
		__ap_rom_start = .;
		src/ap.o (.text);
		src/ap.o (.rodata);
		src/ap.o (.data);
		src/ap_base_npc.o (.text);
		src/ap_base_npc.o (.rodata);
		src/ap_cmd_room.o (.text);
		src/ap_cmd_room.o (.rodata);
		src/data/texts/ap_cmd_room.o (.rodata);
		src/data/texts/ap_npc.o (.rodata);
		src/data/texts/ap_elf.o (.rodata);
		src/ap_item_names.o (.rodata);
		src/ap_disk_menu.o (.text);
		src/ap_disk_menu.o (.rodata);
		src/ap_shop_palettes.o (.rodata);
		src/ap_shop_icons.o (.rodata);
		src/data/texts/ap_disk.o (.rodata);
		src/ap_stage_select.o (.text);
		src/ap_stage_select.o (.rodata);
		src/ap_result.o (.text);
		src/ap_result.o (.rodata);
		src/ap_congrats.o (.text);
		src/ap_congrats.o (.rodata);
		src/data/texts/ap_congrats.o (.rodata);
		src/ap_logo32_data.o (.rodata);
		src/ap_title.o (.text);
		src/ap_title_data.o (.rodata);
		src/ap_trap.o (.text);
		src/data/texts/ap_trap.o (.rodata);
		src/ap_pickup_marker.o (.text);
		src/ap_pickup_marker.o (.rodata);
		src/ap_enemy_marker.o (.text);
		src/ap_enemy_marker.o (.rodata);
		src/ap_npc_marker.o (.text);
		src/ap_npc_marker.o (.rodata);
		src/ap_marker_data.o (.rodata);
		src/ap_pickup_places.o (.rodata);
		src/ap_marker_slots.o (.rodata);
		src/ap_mugshot_data.o (.rodata);
		src/ap_icon_data.o (.rodata);
		src/ap_spawn.o (.rodata);
		src/ap_sheets.o (.text);
		src/data/ap_sheets.o (.rodata);
		src/ap_z2_hopper.o (.text);
		src/ap_z2_hopper.o (.rodata);
		src/ap_z2_hottalook.o (.text);
		src/ap_z2_hottalook.o (.rodata);
		src/ap_z2_soldier.o (.text);
		src/ap_z2_soldier.o (.rodata);
		src/ap_z2_carryarm.o (.text);
		src/ap_z2_carryarm.o (.rodata);
		src/ap_z2_signaloid.o (.text);
		src/ap_z2_signaloid.o (.rodata);
		src/ap_z2_golem.o (.text);
		src/ap_z2_golem.o (.rodata);
		src/ap_z2_harpuia.o (.text);
		src/ap_z2_harpuia.o (.rodata);
		src/ap_z2_copter.o (.text);
		src/ap_z2_copter.o (.rodata);
		src/ap_z2_eye.o (.text);
		src/ap_z2_eye.o (.rodata);
		src/ap_z2_leaper.o (.text);
		src/ap_z2_leaper.o (.rodata);
		src/ap_z2_barrier_ship.o (.text);
		src/ap_z2_barrier_ship.o (.rodata);
		src/ap_z2_snowballer.o (.text);
		src/ap_z2_snowballer.o (.rodata);
		src/ap_z2_ring_cannon.o (.text);
		src/ap_z2_ring_cannon.o (.rodata);
		src/ap_z2_shield_guard.o (.text);
		src/ap_z2_shield_guard.o (.rodata);
		src/ap_z2_bee.o (.text);
		src/ap_z2_bee.o (.rodata);
		src/ap_z2_mole.o (.text);
		src/ap_z2_mole.o (.rodata);
		src/ap_z2_tower.o (.text);
		src/ap_z2_tower.o (.rodata);
		src/ap_z2_spikeball.o (.text);
		src/ap_z2_spikeball.o (.rodata);
		src/ap_z2_shell.o (.text);
		src/ap_z2_shell.o (.rodata);
		src/ap_z2_wolf.o (.text);
		src/ap_z2_wolf.o (.rodata);
		src/ap_z2_flower.o (.text);
		src/ap_z2_flower.o (.rodata);
		src/ap_z2_spider.o (.text);
		src/ap_z2_spider.o (.rodata);
		src/ap_z2_vulture.o (.text);
		src/ap_z2_vulture.o (.rodata);
		src/ap_z2_crab.o (.text);
		src/ap_z2_crab.o (.rodata);
		src/ap_z2_boss0.o (.text);
		src/ap_z2_boss0.o (.rodata);
		src/ap_z2_fefnir.o (.text);
		src/ap_z2_fefnir.o (.rodata);
		src/ap_z2_leviathan.o (.text);
		src/ap_z2_leviathan.o (.rodata);
		src/ap_z2_door.o (.text);
		src/ap_z2_door.o (.rodata);
		src/ap_z2_chain.o (.text);
		src/ap_z2_chain.o (.rodata);
		src/ap_z2_wall.o (.text);
		src/ap_z2_wall.o (.rodata);
		src/ap_z2_blob.o (.text);
		src/ap_z2_blob.o (.rodata);
		src/ap_z2_flame_golem.o (.text);
		src/ap_z2_flame_golem.o (.rodata);
		src/ap_z2_frost_golem.o (.text);
		src/ap_z2_frost_golem.o (.rodata);
		src/ap_z2_mine.o (.text);
		src/ap_z2_mine.o (.rodata);
		src/ap_z2_pylon.o (.text);
		src/ap_z2_pylon.o (.rodata);
		src/ap_z2_bulldozer.o (.text);
		src/ap_z2_bulldozer.o (.rodata);
		src/ap_z2_fish.o (.text);
		src/ap_z2_fish.o (.rodata);
		src/ap_z2_box.o (.text);
		src/ap_z2_box.o (.rodata);
		src/ap_z2_snake.o (.text);
		src/ap_z2_snake.o (.rodata);
		src/ap_z2_raptor.o (.text);
		src/ap_z2_raptor.o (.rodata);
		src/ap_z2_vent.o (.text);
		src/ap_z2_vent.o (.rodata);
		src/ap_z2_crawler.o (.text);
		src/ap_z2_crawler.o (.rodata);
		src/ap_z2_bear.o (.text);
		src/ap_z2_bear.o (.rodata);
		src/ap_z2_panter.o (.text);
		src/ap_z2_panter.o (.rodata);
		src/ap_z2_reactor.o (.text);
		src/ap_z2_reactor.o (.rodata);
		src/ap_z2_fortress.o (.text);
		src/ap_z2_fortress.o (.rodata);
		src/ap_z2_magnion.o (.text);
		src/ap_z2_magnion.o (.rodata);
		src/ap_z2_machine.o (.text);
		src/ap_z2_machine.o (.rodata);
		src/ap_z2_score.o (.text);
		src/ap_z2_score.o (.rodata);
		src/ap_z2_craft.o (.text);
		src/ap_z2_craft.o (.rodata);
		src/ap_z2_fefnir_foot.o (.text);
		src/ap_z2_fefnir_foot.o (.rodata);
		src/ap_z2_floor_mine.o (.text);
		src/ap_z2_floor_mine.o (.rodata);
		src/ap_z2_leviathan_first.o (.text);
		src/ap_z2_leviathan_first.o (.rodata);
		src/ap_z2_frog.o (.text);
		src/ap_z2_frog.o (.rodata);
		src/ap_z2_gunship.o (.text);
		src/ap_z2_gunship.o (.rodata);
		src/ap_z2_kuwagust.o (.text);
		src/ap_z2_kuwagust.o (.rodata);
		src/ap_z2_raider.o (.text);
		src/ap_z2_raider.o (.rodata);
		src/ap_z2_cargo.o (.text);
		src/ap_z2_cargo.o (.rodata);
		src/ap_z2_teleporter.o (.text);
		src/ap_z2_teleporter.o (.rodata);
		src/ap_z2_elpizo.o (.text);
		src/ap_z2_elpizo.o (.rodata);
		src/ap_z2_seal.o (.text);
		src/ap_z2_seal.o (.rodata);
		src/ap_z2_elpizo_final.o (.text);
		src/ap_z2_elpizo_final.o (.rodata);
		src/ap_z2_hatch.o (.text);
		src/ap_z2_hatch.o (.rodata);
		src/ap_z2_recoil.o (.text);
		src/ap_z2_recoil.o (.rodata);
		src/ap_import_elf.o (.text);
		src/ap_import_elf.o (.rodata);
		src/ap_z2_elf_box.o (.text);
		src/ap_z2_elf_box.o (.rodata);
		src/ap_import.o (.text);
		src/ap_import.o (.rodata);
		src/ap_save.o (.text);
		src/ap_form.o (.text);
		src/ap_form.o (.rodata);
		src/ap_form_effect.o (.text);
		src/ap_form_effect.o (.rodata);
		src/ap_import_stages.o (.rodata);
		src/data/texts/ap_import.o (.rodata);
		src/data/texts/ap_form.o (.rodata);
		INCLUDE "linker/ap_imports.txt"
		src/data/ap_z2_songs.o (.rodata);
		src/data/ap_import_stages.o (.rodata);
		. = ALIGN(4);
		__ap_rom_end = .;
	} >rom = 0x00

	.rodata :
	ALIGN(4)
	{
			INCLUDE "linker/rodata.txt"
	} >rom = 0x00


	/DISCARD/ :
    {
        *(*);
    }
}