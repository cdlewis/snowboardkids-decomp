# PAL ROM segment alignment

PAL SHA1: `b26802748f4cc15f44492bcc6941a487e75bbca6`.

Compared verified US, JP, and PAL ROMs and ELF function extents using `tools/match_rom_functions.py`. Exact matches compare bytes; address-normalized matches retain instructions and constants except recognized RAM addresses. Additional starts use ordered instruction alignment between confirmed anchors and unique normalized entry prefixes from either reference ROM.

The paths identify corresponding US/JP source groups. They do not establish the original PAL compilation units. Similarity evidence locates file starts. Whole-function matches supply function identities; corresponding address operands identify additional referenced symbols.

- CPU text: 210 named source groups (194 C, 16 assembly), plus explicit zero padding at ROM `0xA5A50..0xA5AB0`.
- PAL compiles 2,105 of 2,129 identified functions from C (98.9%). The audit reports zero remaining reusable instruction matches against either reference region.
- All C units use shared sources in `src/`; regional code and data differences use version conditionals.
- Data and rodata retain their original group boundaries, with C ownership where verified. The PAL audio scheduler has an additional rodata range at `0xE2A90..0xE2AA0`.
- Main BSS uses the US group boundaries shifted by `0x440`, established from corresponding address operands. Runtime buffers remain separate.
- RSP boot, audio, and graphics microcode remain separate text binaries.
- Assets: 255 named binary ranges, including 250 byte-identical US ranges. Asset VRAM symbols preserve the corresponding US identities.

`tools/audit_pal_c.py --output build/pal/c-reuse-audit.json` audits both verified reference builds. It includes recovered IDO static helpers and ignores unused trailing function alignment. In addition to address normalization, it compares instructions while masking only the exact fields relocated in reference compiler objects. It first checks those objects against their reference ROMs. Handwritten reference assembly has no C body to reuse.

## CPU text

| Source group | US ROM | PAL ROM | Evidence | Score |
| --- | ---: | ---: | --- | ---: |
| menu/main_menu/controller_subsystem | `0x1050` | `0x1050` | whole function | 1.000 |
| menu/main_menu/controller_main_menu_flow | `0x1560` | `0x1560` | whole function | 1.000 |
| menu/race_setup/race_setup_menu | `0x3D40` | `0x3D40` | ordered function alignment | 0.930 |
| menu/character_select/character_select_menu | `0x5560` | `0x5560` | ordered function alignment | 0.936 |
| menu/splitscreen_select/race_splitscreen_select_menu | `0x6140` | `0x6140` | whole function | 1.000 |
| menu/character_select/character_select_course_menu | `0x6870` | `0x6870` | whole function | 1.000 |
| menu/course_select/multiplayer_course_select_menu | `0x7B30` | `0x7B30` | ordered function alignment | 0.964 |
| menu/race_type_select/race_type_select_menu | `0x9220` | `0x9220` | whole function | 1.000 |
| menu/controller_pak/controller_pak_race_record_save_flow | `0x9960` | `0x9960` | ordered function alignment | 0.897 |
| menu/course_select/course_select_menu | `0xA3E0` | `0xA3E0` | ordered function alignment | 0.926 |
| menu/controller_pak/controller_pak_continue_prompt_flow | `0xCE80` | `0xCE80` | ordered function alignment | 0.902 |
| menu/controller_pak/controller_pak_file_delete_flow | `0xD200` | `0xD200` | ordered function alignment | 0.910 |
| menu/controller_pak/controller_pak_replay_save_message_flow | `0xDB70` | `0xDB70` | ordered function alignment | 0.963 |
| ending/ending_credits_flow | `0xDF40` | `0xDF40` | ordered function alignment | 0.912 |
| menu/training/training_course_ui | `0xE3F0` | `0xE3F0` | whole function | 1.000 |
| menu/renderer/menu_renderer | `0xF680` | `0xF680` | ordered function alignment | 0.997 |
| menu/race_setup/race_setup_ui | `0x15200` | `0x15200` | whole function | 1.000 |
| menu/character_select/character_select_ui | `0x17DF0` | `0x17DF0` | whole function | 1.000 |
| menu/splitscreen_select/race_splitscreen_select_ui | `0x19DD0` | `0x19DD0` | whole function | 1.000 |
| menu/character_select/character_select_course_ui | `0x1C970` | `0x1C970` | ordered function alignment | 0.980 |
| menu/course_select/course_select_ui | `0x24480` | `0x24480` | ordered function alignment | 0.975 |
| menu/race_type_select/race_type_select_ui | `0x29E00` | `0x29E00` | whole function | 1.000 |
| menu/controller_pak/controller_pak_race_record_save_ui | `0x2C160` | `0x2C160` | whole function | 1.000 |
| menu/course_select/course_select_shop_ui | `0x2D0E0` | `0x2D0E0` | whole function | 1.000 |
| menu/controller_pak/controller_pak_ui | `0x30BD0` | `0x30BD0` | whole function | 1.000 |
| menu/main_menu/main_menu_title_ui | `0x33220` | `0x33060` | whole function | 1.000 |
| ending/ending_credits_slash | `0x33680` | `0x334C0` | whole function | 1.000 |
| ending/ending_credits_nancy | `0x35E20` | `0x35C60` | whole function | 1.000 |
| ending/ending_credits_tommy | `0x36F80` | `0x36DC0` | whole function | 1.000 |
| ending/ending_credits_jam | `0x37FE0` | `0x37E20` | whole function | 1.000 |
| ending/ending_credits_linda | `0x3A0E0` | `0x39F20` | whole function | 1.000 |
| ending/ending_credits_ui | `0x3C3C0` | `0x3C200` | whole function | 1.000 |
| ending/ending_credits_effects | `0x3CAF0` | `0x3C930` | whole function | 1.000 |
| race/effects/race_start_transition | `0x3E9D0` | `0x3E810` | whole function | 1.000 |
| demo/main_menu_demo_race_intro | `0x3F200` | `0x3F040` | ordered function alignment | 0.990 |
| demo/title_demo_race_intro | `0x3F900` | `0x3F740` | ordered function alignment | 0.987 |
| menu/main_menu/main_menu_race_flow | `0x40120` | `0x3FF60` | whole function | 1.000 |
| menu/main_menu/training_course_race_flow | `0x40BD0` | `0x40A10` | whole function | 1.000 |
| menu/main_menu/main_menu_scene_model | `0x41880` | `0x416C0` | whole function | 1.000 |
| engine/relocatable_heap | `0x437C0` | `0x43600` | whole function | 1.000 |
| engine/asset_manager | `0x43CD0` | `0x43B10` | ordered function alignment | 0.950 |
| race/scene/race_scene_setup | `0x44550` | `0x44390` | unique normalized prefix | 0.906 |
| menu/renderer/menu_render_utils | `0x464E0` | `0x46320` | whole function | 1.000 |
| math/spatial_math | `0x49C00` | `0x49A40` | whole function | 1.000 |
| race/items/race_projectiles | `0x4A040` | `0x49E80` | whole function | 1.000 |
| race/effects/race_visual_effects | `0x4E760` | `0x4E5A0` | ordered function alignment | 0.909 |
| menu/main_menu/main_menu_panel_ui | `0x51BF0` | `0x51A30` | whole function | 1.000 |
| menu/renderer/menu_screen_effects | `0x54260` | `0x540A0` | ordered function alignment | 0.973 |
| race/effects/race_intro_effects | `0x562B0` | `0x560F0` | ordered function alignment | 0.989 |
| race/ui/race_ui_effects | `0x57EA0` | `0x57CE0` | whole function | 1.000 |
| race/course/race_course_props_and_pickups | `0x67360` | `0x671A0` | ordered function alignment | 0.980 |
| race/course/race_course_effects | `0x6A490` | `0x6A2D0` | ordered function alignment | 0.970 |
| race/camera/race_camera | `0x6E120` | `0x6DF60` | ordered function alignment | 0.958 |
| engine/viewport_manager | `0x710F0` | `0x70F30` | whole function | 1.000 |
| engine/callback_task_scheduler | `0x71AC0` | `0x71960` | whole function | 1.000 |
| audio/sound_manager | `0x72430` | `0x722D0` | ordered function alignment | 0.977 |
| race/flow/race_flow | `0x73830` | `0x736D0` | ordered function alignment | 0.909 |
| race/motion/race_motion_animation_debug_viewer | `0x78E50` | `0x78CF0` | whole function | 1.000 |
| race/ui/race_hud | `0x79030` | `0x78ED0` | ordered function alignment | 0.949 |
| race/player/race_player_progress | `0x7BE50` | `0x7BCF0` | unique JP normalized prefix | 0.969 |
| race/player/race_player_model_renderer | `0x7CA80` | `0x7C8E0` | whole function | 1.000 |
| race/motion/race_motion | `0x7DD90` | `0x7DBF0` | whole function | 1.000 |
| race/player/race_player_rumble | `0x83CC0` | `0x83B20` | whole function | 1.000 |
| race/course/race_surface_cues | `0x83DC0` | `0x83C20` | whole function | 1.000 |
| race/effects/snowboard_trail_effects | `0x843D0` | `0x84230` | whole function | 1.000 |
| race/player/race_player_input | `0x84980` | `0x847E0` | whole function | 1.000 |
| race/player/race_player_equipment_use | `0x855E0` | `0x85440` | ordered function alignment | 0.952 |
| race/player/race_player_collision | `0x85B50` | `0x859B0` | ordered function alignment | 0.979 |
| race/player/race_player_movement | `0x88200` | `0x88060` | ordered function alignment | 0.997 |
| race/player/race_player_update | `0x8CAB0` | `0x8C910` | ordered function alignment | 0.930 |
| math/fixed_point_math | `0x98680` | `0x984C0` | whole function | 1.000 |
| engine/game_task_scheduler | `0x99980` | `0x997C0` | whole function | 1.000 |
| engine/system_runtime | `0x9A2A0` | `0x9A0E0` | whole function | 1.000 |
| audio/scheduler | `0x9CE70` | `0x9CC90` | ordered function alignment | 0.888 |
| libmus/player | `0x9D8A0` | `0x9D6E0` | whole function | 1.000 |
| libmus/aud_thread | `0xA0410` | `0xA0250` | ordered function alignment | 0.996 |
| libmus/aud_samples | `0xA0B40` | `0xA0980` | ordered function alignment | 0.875 |
| libmus/aud_dma | `0xA0B80` | `0xA09C0` | ordered function alignment | 0.991 |
| ultra/os/createmesgqueue | `0xA0E90` | `0xA0CD0` | whole function | 1.000 |
| ultra/os/seteventmesg | `0xA0EC0` | `0xA0D00` | whole function | 1.000 |
| ultra/io/controller | `0xA0F30` | `0xA0D70` | whole function | 1.000 |
| ultra/os/createthread | `0xA12F0` | `0xA1130` | whole function | 1.000 |
| ultra/os/startthread | `0xA1440` | `0xA1280` | whole function | 1.000 |
| ultra/os/recvmesg | `0xA1590` | `0xA13D0` | whole function | 1.000 |
| ultra/io/contreaddata | `0xA16D0` | `0xA1510` | ordered function alignment | 0.980 |
| ultra/os/sendmesg | `0xA1930` | `0xA1770` | whole function | 1.000 |
| ultra/io/motor | `0xA1A80` | `0xA18C0` | ordered function alignment | 0.990 |
| ultra/io/pfsinitpak | `0xA2220` | `0xA2060` | whole function | 1.000 |
| ultra/io/pfssearchfile | `0xA2490` | `0xA22D0` | whole function | 1.000 |
| ultra/io/pfsnumfiles | `0xA2650` | `0xA2490` | whole function | 1.000 |
| ultra/io/pfsfreeblocks | `0xA27A0` | `0xA25E0` | whole function | 1.000 |
| ultra/io/pfsreadwritefile | `0xA28F0` | `0xA2730` | unique normalized prefix | 1.000 |
| ultra/io/pfsallocatefile | `0xA2DF0` | `0xA2C30` | whole function | 1.000 |
| ultra/io/pfsrepairid | `0xA35A0` | `0xA33E0` | whole function | 1.000 |
| ultra/io/pfsfilestate | `0xA3800` | `0xA3640` | whole function | 1.000 |
| ultra/libc/sprintf | `0xA4100` | `0xA3F40` | unique normalized prefix | 1.000 |
| ultra/libc/syncprintf | `0xA4180` | `0xA3FC0` | ordered function alignment | 1.000 |
| ultra/libc/ll | `0xA41C0` | `0xA4000` | whole function | 1.000 |
| ultra/os/writebackdcache | `0xA4480` | `0xA42C0` | whole function | 1.000 |
| ultra/gu/perspective | `0xA4500` | `0xA4340` | whole function | 1.000 |
| ultra/os/stopthread | `0xA4790` | `0xA45D0` | whole function | 1.000 |
| ultra/os/initialize | `0xA4850` | `0xA4690` | whole function | 1.000 |
| ultra/io/pimgr | `0xA4AE0` | `0xA4920` | whole function | 1.000 |
| ultra/os/setthreadpri | `0xA4C70` | `0xA4AB0` | whole function | 1.000 |
| ultra/io/viblack | `0xA4DB0` | `0xA4D20` | whole function | 1.000 |
| ultra/os/invaldcache | `0xA4E20` | `0xA4D90` | whole function | 1.000 |
| ultra/io/pidma | `0xA4ED0` | `0xA4E40` | whole function | 1.000 |
| ultra/io/visetspecial | `0xA4FE0` | `0xA4F50` | whole function | 1.000 |
| ultra/io/vimgr | `0xA51A0` | `0xA5110` | whole function | 1.000 |
| ultra/io/visetmode | `0xA5500` | `0xA5470` | whole function | 1.000 |
| ultra/io/visetevent | `0xA5570` | `0xA54E0` | whole function | 1.000 |
| ultra/os/writebackdcacheall | `0xA55E0` | `0xA5550` | whole function | 1.000 |
| ultra/io/sptask | `0xA5610` | `0xA5580` | unique normalized prefix | 1.000 |
| ultra/io/sptaskyield | `0xA58D0` | `0xA5840` | whole function | 1.000 |
| ultra/io/viswapbuf | `0xA5970` | `0xA58E0` | whole function | 1.000 |
| ultra/os/setintmask | `0xA59C0` | `0xA5930` | ordered function alignment | 0.975 |
| ultra/io/vigetcurrframebuf | `0xA5A60` | `0xA59D0` | ordered function alignment | 1.000 |
| ultra/io/vigetnextframebuf | `0xA5AA0` | `0xA5A10` | ordered function alignment | 1.000 |
| ultra/audio/heapinit | `0xA5AE0` | `0xA5AB0` | whole function | 1.000 |
| ultra/audio/heapalloc | `0xA5B20` | `0xA5AF0` | whole function | 1.000 |
| ultra/audio/synaddplayer | `0xA5B80` | `0xA5B50` | whole function | 1.000 |
| ultra/audio/synallocvoice | `0xA5BD0` | `0xA5BA0` | whole function | 1.000 |
| ultra/audio/synstopvoice | `0xA5E00` | `0xA5DD0` | whole function | 1.000 |
| ultra/audio/synstartvoice | `0xA5E80` | `0xA5E50` | whole function | 1.000 |
| ultra/audio/synsetfxmix | `0xA5F10` | `0xA5EE0` | whole function | 1.000 |
| ultra/audio/synsetvol | `0xA5FB0` | `0xA5F80` | whole function | 1.000 |
| ultra/audio/synsetpan | `0xA6050` | `0xA6020` | whole function | 1.000 |
| ultra/audio/synsetpitch | `0xA60E0` | `0xA60B0` | whole function | 1.000 |
| ultra/gu/sinf | `0xA6170` | `0xA6140` | ordered function alignment | 0.991 |
| ultra/io/aisetfreq | `0xA6330` | `0xA6300` | whole function | 1.000 |
| ultra/audio/sl | `0xA6490` | `0xA6460` | whole function | 1.000 |
| ultra/os/virtualtophysical | `0xA6550` | `0xA6520` | whole function | 1.000 |
| ultra/io/aisetnextbuf | `0xA65D0` | `0xA65A0` | whole function | 1.000 |
| ultra/io/aigetlen | `0xA6680` | `0xA6650` | whole function | 1.000 |
| ultra/audio/synthesizer | `0xA6690` | `0xA6660` | unique normalized prefix | 1.000 |
| ultra/os/thread | `0xA6D70` | `0xA6D40` | whole function | 1.000 |
| ultra/os/interrupt | `0xA6DB0` | `0xA6D80` | whole function | 1.000 |
| ultra/os/gettime | `0xA6DF0` | `0xA6DC0` | whole function | 1.000 |
| ultra/os/settimer | `0xA6E80` | `0xA6E50` | whole function | 1.000 |
| ultra/io/sirawdma | `0xA6F60` | `0xA6F30` | whole function | 1.000 |
| ultra/io/siacs | `0xA7010` | `0xA6FE0` | whole function | 1.000 |
| ultra/os/exceptasm | `0xA70D0` | `0xA70A0` | unique normalized prefix | 1.000 |
| ultra/io/pfsisplug | `0xA79E0` | `0xA79B0` | unique normalized prefix | 1.000 |
| ultra/io/crc | `0xA7D50` | `0xA7D20` | whole function | 1.000 |
| ultra/io/contramwrite | `0xA7ED0` | `0xA7EA0` | whole function | 1.000 |
| ultra/io/contramread | `0xA8250` | `0xA8220` | whole function | 1.000 |
| ultra/io/pfsgetstatus | `0xA85E0` | `0xA85B0` | whole function | 1.000 |
| ultra/io/contpfs | `0xA86F0` | `0xA86C0` | whole function | 1.000 |
| ultra/io/pfschecker | `0xA9450` | `0xA9420` | whole function | 1.000 |
| ultra/libc/xprintf | `0xA9EB0` | `0xA9E80` | unique normalized prefix | 0.969 |
| ultra/libc/string | `0xAAB70` | `0xAAB40` | whole function | 1.000 |
| ultra/gu/mtxutil | `0xAAC10` | `0xAABE0` | whole function | 1.000 |
| ultra/gu/cosf | `0xAAE80` | `0xAAE50` | ordered function alignment | 0.978 |
| ultra/os/setsr | `0xAAFF0` | `0xAAFC0` | whole function | 1.000 |
| ultra/os/getsr | `0xAB000` | `0xAAFD0` | whole function | 1.000 |
| ultra/os/setfpccsr | `0xAB010` | `0xAAFE0` | whole function | 1.000 |
| ultra/io/sirawread | `0xAB020` | `0xAAFF0` | whole function | 1.000 |
| ultra/io/sirawwrite | `0xAB070` | `0xAB040` | whole function | 1.000 |
| ultra/os/invalicache | `0xAB0C0` | `0xAB090` | whole function | 1.000 |
| ultra/os/maptlbrdb | `0xAB140` | `0xAB110` | whole function | 1.000 |
| ultra/io/pirawread | `0xAB1A0` | `0xAB170` | whole function | 1.000 |
| ultra/libc/bzero | `0xAB200` | `0xAB1D0` | whole function | 1.000 |
| ultra/io/cartrominit | `0xAB2A0` | `0xAB270` | whole function | 1.000 |
| ultra/io/leodiskinit | `0xAB390` | `0xAB360` | whole function | 1.000 |
| ultra/io/piacs | `0xAB490` | `0xAB460` | whole function | 1.000 |
| ultra/os/getthreadpri | `0xAB550` | `0xAB520` | whole function | 1.000 |
| ultra/io/pirawdma | `0xAB570` | `0xAB540` | whole function | 1.000 |
| ultra/io/epirawdma | `0xAB650` | `0xAB620` | ordered function alignment | 0.985 |
| ultra/io/devmgr | `0xAB880` | `0xAB850` | ordered function alignment | 0.997 |
| ultra/io/vi | `0xABD10` | `0xABCE0` | whole function | 1.000 |
| ultra/os/jammesg | `0xABE50` | `0xABE20` | whole function | 1.000 |
| ultra/io/pigetcmdq | `0xABFA0` | `0xABF70` | whole function | 1.000 |
| ultra/os/timerintr | `0xABFD0` | `0xABFA0` | whole function | 1.000 |
| ultra/io/vigetcurrcontext | `0xAC3D0` | `0xAC3A0` | whole function | 1.000 |
| ultra/io/viswapcontext | `0xAC3E0` | `0xAC3B0` | whole function | 1.000 |
| ultra/os/getcount | `0xAC740` | `0xAC710` | whole function | 1.000 |
| ultra/libc/bcopy | `0xAC750` | `0xAC720` | whole function | 1.000 |
| ultra/io/spsetstat | `0xACA60` | `0xACA30` | whole function | 1.000 |
| ultra/io/spsetpc | `0xACA70` | `0xACA40` | whole function | 1.000 |
| ultra/io/sprawdma | `0xACAB0` | `0xACA80` | whole function | 1.000 |
| ultra/io/sp | `0xACB40` | `0xACB10` | whole function | 1.000 |
| ultra/io/spgetstat | `0xACB70` | `0xACB40` | ordered function alignment | 1.000 |
| ultra/audio/syndelete | `0xACB80` | `0xACB50` | ordered function alignment | 1.000 |
| ultra/os/probetlb | `0xACB90` | `0xACB60` | whole function | 1.000 |
| ultra/io/ai | `0xACC50` | `0xACC20` | whole function | 1.000 |
| ultra/audio/drvrnew | `0xACC80` | `0xACC50` | whole function | 1.000 |
| ultra/audio/synallocfx | `0xAD420` | `0xAD3F0` | whole function | 1.000 |
| ultra/audio/mainbus | `0xAD4C0` | `0xAD490` | whole function | 1.000 |
| ultra/audio/load | `0xAD610` | `0xAD5E0` | ordered function alignment | 0.983 |
| ultra/audio/resample | `0xAE160` | `0xAE130` | ordered function alignment | 0.983 |
| ultra/audio/env | `0xAE460` | `0xAE430` | whole function | 1.000 |
| ultra/audio/auxbus | `0xAF0C0` | `0xAF090` | whole function | 1.000 |
| ultra/audio/save | `0xAF1D0` | `0xAF1A0` | whole function | 1.000 |
| ultra/io/si | `0xAF290` | `0xAF260` | whole function | 1.000 |
| ultra/io/leointerrupt | `0xAF2C0` | `0xAF290` | whole function | 1.000 |
| ultra/os/destroythread | `0xAFB40` | `0xAFB10` | whole function | 1.000 |
| ultra/libc/xlitob | `0xAFC40` | `0xAFC10` | whole function | 1.000 |
| ultra/libc/xldtob | `0xAFEE0` | `0xAFEB0` | unique normalized prefix | 1.000 |
| ultra/os/resetglobalintmask | `0xB09A0` | `0xB0970` | whole function | 1.000 |
| ultra/io/epirawwrite | `0xB0A00` | `0xB09D0` | whole function | 1.000 |
| ultra/io/epirawread | `0xB0A50` | `0xB0A20` | whole function | 1.000 |
| ultra/os/setglobalintmask | `0xB0AA0` | `0xB0A70` | whole function | 1.000 |
| ultra/os/yieldthread | `0xB0AF0` | `0xB0AC0` | whole function | 1.000 |
| ultra/os/setcompare | `0xB0B40` | `0xB0B10` | whole function | 1.000 |
| ultra/audio/filter | `0xB0B50` | `0xB0B20` | whole function | 1.000 |
| ultra/audio/reverb | `0xB0B70` | `0xB0B40` | whole function | 1.000 |
| ultra/audio/copy | `0xB17C0` | `0xB1790` | whole function | 1.000 |
| ultra/libc/ldiv | `0xB1840` | `0xB1810` | whole function | 1.000 |

## Data and rodata

Range comparison masks RAM and asset-ROM pointer words, retaining other data. Ambiguous repeated constants and zero-filled ranges are constrained by surrounding unique matches and unchanged distances, rather than assigned from a unique byte match.

| US ROM interval | PAL displacement | Notes |
| --- | ---: | --- |
| `0xB3CF0..0xE0C60` | `-0x30` | Main data; the VI table grows by `0x460` before the next file. |
| `0xE0C60..0xE2660` | `+0x430` | Remaining data and early rodata; audio-scheduler rodata adds `0x10`. |
| `0xE2660..0xE35C0` | `+0x440` | Remaining rodata, including RSP data. |

The race-flow data range changes contents but preserves its extent; its start is bounded by the sound-manager and player-properties ranges. System-runtime rodata remains `0x30` bytes; the following audio-scheduler constants occupy `0x10` bytes. BSS begins at `0x800E2E00`.

## Assets

Full-range byte matches establish 250 US asset ranges. Four changed payloads and the final ROM fill are bounded as follows. `0x5E2C20` is independently confirmed by the start/end operands of the PAL controller-pak file-delete asset loads at ROM `0xD2D0..0xD344`.

| US asset | PAL start | PAL end |
| --- | ---: | ---: |
| _541D50 | `0x542190` | `0x546AB0` |
| _54AFE0 | `0x54C2E0` | `0x554F90` |
| _5DFDD0 | `0x5E2720` | `0x5E2C20` |
| _5E0350 | `0x5E2C20` | `0x5E38F0` |
| _60F990 | `0x612440` | `0x800000` |

All asset ranges retain `bin` extraction. Format comments in the PAL YAML follow the corresponding US/JP asset identities, including the two sample-bank ranges and the final ROM padding. Semantic US decoders are not assumed compatible with PAL. The YAML preserves shared asset identities while defining PAL ROM addresses.

## Shared C reuse

All three regions use the same C source files. PAL conditionals preserve scheduler/video setup, viewport and HUD positions, Controller Pak identities and file-list layout, CPU pace policies, and race configuration tables. PAL shares several table values and UI behaviors with JP while retaining US behavior elsewhere. There are no separate PAL C copies or game assembly placeholders. The remaining 24 assembly functions are original boot and libultra assembly routines (cache, interrupt, exception, TLB, register access, and memory-copy primitives).

## Validation

`./tools/build-and-verify.sh --version pal` must reproduce the original SHA1 after splitting. The checksum validates the reconstruction, not the semantic identity of a proposed source group.
