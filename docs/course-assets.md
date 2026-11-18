# Course asset inventory

Snowboard Kids has ten course environments in ROM: the nine race courses and
Animal Land, which is used by the Trick Game. The course index used by race code
is not progression order; Rookie Mountain is index 9 even though it is the first
normal race course presented to the player.

The canonical course-index mapping is:

| Course index | Course | Primary use |
| ---: | --- | --- |
| 0 | Big Snowman | Race and skill games |
| 1 | Sunset Rock | Race and skill games |
| 2 | Night Highway | Race |
| 3 | Grass Valley | Race |
| 4 | Dizzy-Land | Race |
| 5 | Quicksand Valley | Race |
| 6 | Silver Mountain | Race |
| 7 | Animal Land | Trick Game |
| 8 | Ninja Land | Secret race |
| 9 | Rookie Mountain | Race, training, and transition scenes |

The machine-readable source of truth for this mapping and its per-course asset
inventory is `config/courses/*.yaml`. This follows the organization used by the
Snowboard Kids 2 decompilation while retaining the asset categories that the
first game's loader actually uses. `tools/generate_course_definitions.py`
validates those definitions and generates the shared course ID and asset
declaration fragments under `include/generated`.

For ROM-derived packages in the Snowboard Kids 2 binary layouts, see
[`sk2-course-export.md`](sk2-course-export.md). Generated course bytes remain
outside version control.

The ROM also contains older or internal English labels in the default save-data
template. `BEGISNOW`, `TRAPED`, `SNOW GARDEN`, and `ZIPANGU` correspond to Big
Snowman, Sunset Rock, Dizzy-Land, and Ninja Land respectively. They are aliases,
not additional environments. Asset names use the retail US course names.

## Per-course assets

Each environment is assembled from up to four independently loaded assets:

- `<COURSE>_COURSE_GRAPHICS` is an uncompressed RSP segment 2 graphics bundle.
  It contains the nested display-list graph and a small amount of embedded
  resource data; it is not the entire level.
- `<COURSE>_COURSE_MODEL_RESOURCES` is a compressed RSP segment 3 bundle. It
  contains the course vertices plus texture, palette, and other model data.
- `<COURSE>_COURSE_SURFACE_DATA` is compressed collision and course-path data.
- `<COURSE>_COURSE_SPRITES` is an optional compressed course-specific sprite
  table. Animal Land does not load or have one.

The ranges below are half-open ROM ranges (`start` through, but not including,
`end`). Sizes are compressed sizes for assets loaded through `LOAD_ASSET`.

| Id | Course | Segment 2 graphics | Model resources | Surface data | Sprites |
| ---: | --- | --- | --- | --- | --- |
| 0 | Big Snowman | `0x0E35C0..0x0EC9A0` (`0x93E0`) | `0x163410..0x171480` (`0xE070`) | `0x21D9D0..0x222500` (`0x4B30`) | `0x1EC0F0..0x1EC4A0` (`0x3B0`) |
| 1 | Sunset Rock | `0x0EC9A0..0x0F6160` (`0x97C0`) | `0x171480..0x17D220` (`0xBDA0`) | `0x222500..0x2274A0` (`0x4FA0`) | `0x1EC4A0..0x1EC810` (`0x370`) |
| 2 | Night Highway | `0x0F6160..0x0FEDA0` (`0x8C40`) | `0x17D220..0x186910` (`0x96F0`) | `0x2274A0..0x22AE50` (`0x39B0`) | `0x1EC810..0x1ECD00` (`0x4F0`) |
| 3 | Grass Valley | `0x0FEDA0..0x10AAB0` (`0xBD10`) | `0x186910..0x197490` (`0x10B80`) | `0x22AE50..0x2308E0` (`0x5A90`) | `0x1ECD00..0x1ED910` (`0xC10`) |
| 4 | Dizzy-Land | `0x10AAB0..0x118670` (`0xDBC0`) | `0x197490..0x1A5620` (`0xE190`) | `0x2308E0..0x2349E0` (`0x4100`) | `0x1ED910..0x1EDC80` (`0x370`) |
| 5 | Quicksand Valley | `0x118670..0x125C90` (`0xD620`) | `0x1A5620..0x1B3160` (`0xDB40`) | `0x2349E0..0x23A7D0` (`0x5DF0`) | `0x1EDC80..0x1EE060` (`0x3E0`) |
| 6 | Silver Mountain | `0x125C90..0x131A90` (`0xBE00`) | `0x1B3160..0x1C24B0` (`0xF350`) | `0x23A7D0..0x23E9D0` (`0x4200`) | `0x1EE060..0x1EEEA0` (`0xE40`) |
| 7 | Animal Land | `0x131A90..0x1384B0` (`0x6A20`) | `0x1C24B0..0x1C9630` (`0x7180`) | `0x23E9D0..0x23FCC0` (`0x12F0`) | None |
| 8 | Ninja Land | `0x1384B0..0x13F3B0` (`0x6F00`) | `0x1C9630..0x1D3070` (`0x9A40`) | `0x23FCC0..0x241160` (`0x14A0`) | `0x1EEEA0..0x1EF1D0` (`0x330`) |
| 9 | Rookie Mountain | `0x13F3B0..0x145380` (`0x5FD0`) | `0x1D3070..0x1D82B0` (`0x5240`) | `0x241160..0x2427D0` (`0x1670`) | `0x1EF1D0..0x1EF530` (`0x360`) |

`loadRaceCourseAssets` loads these assets into handles 8, 9, `0x1B`, and
`0x1D`. Animal Land omits handle `0x1D`. Other race assets following these
ranges are shared race, character, UI, or effect resources and should not be
treated as additional course environments merely because race code loads them.

## Graphics and model resources

The loader uses `<COURSE>_COURSE_GRAPHICS_BUNDLE` ROM-range aliases for the
complete segment 2 transfer. `linker_scripts/race_graphics_bundles.ld` derives
these bounds from the first and last extracted pieces; an individual piece's
`ROM_END` only marks that piece's end. Shared race graphics use the same scheme.

All ten segment 2 graphics bundles are source-backed under
`assets/course_display_lists`. Each course has one bundle-level
`<COURSE>_COURSE_GRAPHICS` asset, plus boundaries for main, backdrop, effect,
and other entry points whose runtime roles are known. Each range is represented
as exact `Gfx` source words with an F3DEX macro decode included as a reference.
The source words remain authoritative because a few ranges contain embedded
resource data, and some otherwise valid commands contain bits that a macro
disassembler normalizes.

Confirmed top-level entry points are:

| Course | Main course display list | Backdrop display list(s) |
| --- | --- | --- |
| Big Snowman | `BIG_SNOWMAN_COURSE_DISPLAY_LIST` | `BIG_SNOWMAN_COURSE_BACKDROP_DISPLAY_LIST`, `BIG_SNOWMAN_COURSE_SECONDARY_BACKDROP_DISPLAY_LIST` |
| Sunset Rock | `SUNSET_ROCK_COURSE_DISPLAY_LIST` | `SUNSET_ROCK_COURSE_BACKDROP_DISPLAY_LIST` |
| Night Highway | `NIGHT_HIGHWAY_COURSE_DISPLAY_LIST` | `NIGHT_HIGHWAY_COURSE_BACKDROP_DISPLAY_LIST` |
| Grass Valley | `GRASS_VALLEY_COURSE_DISPLAY_LIST` | `GRASS_VALLEY_COURSE_BACKDROP_DISPLAY_LIST` |
| Dizzy-Land | `DIZZY_LAND_COURSE_DISPLAY_LIST` | `DIZZY_LAND_COURSE_BACKDROP_DISPLAY_LIST` |
| Quicksand Valley | `QUICKSAND_VALLEY_COURSE_DISPLAY_LIST` | `QUICKSAND_VALLEY_COURSE_BACKDROP_DISPLAY_LIST`, `QUICKSAND_VALLEY_COURSE_SECONDARY_BACKDROP_DISPLAY_LIST` |
| Silver Mountain | `SILVER_MOUNTAIN_COURSE_DISPLAY_LIST` | `SILVER_MOUNTAIN_COURSE_BACKDROP_DISPLAY_LIST` |
| Animal Land | `ANIMAL_LAND_COURSE_DISPLAY_LIST` | `ANIMAL_LAND_COURSE_BACKDROP_DISPLAY_LIST` |
| Ninja Land | `NINJA_LAND_COURSE_DISPLAY_LIST` | `NINJA_LAND_COURSE_BACKDROP_DISPLAY_LIST` |
| Rookie Mountain | `ROOKIE_MOUNTAIN_COURSE_DISPLAY_LIST` | `ROOKIE_MOUNTAIN_COURSE_BACKDROP_DISPLAY_LIST` |

Dizzy-Land's directly referenced course effects are also named: the carousel
(canopy and two horse groups), teacup bumper, Ferris wheel (wheel and support),
and spinning cabin ride (canopy and pole). See the
[geometry identification notes](course-actor-identities.md). The runtime
table `gRaceCourseRankModelDisplayLists` now identifies the two lap-state lists
used by each course's finish-line rank model. Their containing ranges retain the
conservative `COURSE_AUXILIARY_DISPLAY_LISTS` name where they also contain
unrelated effects or entry points.

| Course | Active rank-model display lists |
| --- | --- |
| Big Snowman | `0x02009200` (surface 1), `0x02008E40`, `0x02009020` (finish line) |
| Sunset Rock | `0x020091E0`, `0x020093E8` |
| Night Highway | None; scene setup does not create this model |
| Grass Valley | `0x0200B6F0`, `0x0200B880` |
| Dizzy-Land | `0x0200D448`, `0x0200D5E0` |
| Quicksand Valley | `0x0200C5A0`, `0x0200C760` |
| Silver Mountain | `0x0200BAD8`, `0x0200BC68` |
| Animal Land | None; the Trick Game does not create this model |
| Ninja Land | `0x02006BA0`, `0x02006D50` |
| Rookie Mountain | `0x02005BA8`, `0x02005DB8` |

Each two-list pair is now split into `RANK_MODEL_LAPS_REMAINING` and
`RANK_MODEL_FINAL_LAP` assets, matching the runtime lap-state selection. The
otherwise anonymous animated-surface table is named
`gRaceCourseScrollingTextureInit`; its eight display-list roots are split into
two Sunset Rock assets, one Night Highway asset, two Dizzy-Land assets, two
Quicksand Valley assets, and one Animal Land asset. Runtime code loads a 32x64
CI4 image and palette, advances the render tile's texture coordinate every
frame, and draws the course geometry. These are therefore documented as
scrolling course textures rather than UI sprites. `RaceCourseScrollingTextureId`
also gives every scene-setup index a course-specific name. The two display lists
rendered by course trigger volumes are named for Sunset Rock and Animal Land.

The scrolling-texture wrappers reference 25 nested geometry display lists. Their
owning texture instance and course are documented, but the nested geometry is
kept inside the course graphics bundle unless it has an independently confirmed
runtime role.

Each top-level `COURSE_DISPLAY_LIST` is a fog/render-state wrapper around an
ordered set of internal course-mesh display lists. As in the Snowboard Kids 2
project, these bundle-internal roots use stable offset names in decoded output
(`..._COURSE_GRAPHICS_display_list_<offset>`) rather than becoming hundreds of
top-level YAML assets or receiving speculative landmark names.

Course scenery and prop models use a single 26-entry runtime pointer table,
`gRaceCourseObjectDisplayLists`. It was previously represented in C as two
adjacent arrays even though both renderers indexed across the boundary; it is
now declared at its actual size. Slot 19 is the shared code-resident fog panel.
Every course-backed slot selected by a placement table has a source-backed
entry-point boundary:

| Course | Scenery entry slots | Other object models |
| --- | --- | --- |
| Big Snowman | 0, 1, 4, 8, 10, 17, 25 | Shared fog panel |
| Sunset Rock | 8, 10, 11, 18 | Thrown pickup (slot 12), course prop (slot 20), shared fog panel |
| Night Highway | 8 | Shared fog panel |
| Grass Valley | 8 | Shared fog panel |
| Dizzy-Land | 8, 11, 18 | Shared fog panel |
| Quicksand Valley | 8 | Shared fog panel |
| Silver Mountain | 8 | Shared fog panel |
| Animal Land | 11 | None |
| Ninja Land | 8 | Shared fog panel |
| Rookie Mountain | 8, 10 | Shared fog panel |

The ten formerly anonymous scenery placement arrays are correspondingly named
`g<Course>CourseSceneryEntries`. Names such as `SCENERY_ENTRY_8` deliberately
retain the stable runtime slot until the depicted object's visual identity is
confirmed. These roots are entry points, not necessarily independent models:
several begin with triangle commands that reuse vertices loaded by an earlier
part of the same display-list stream, and several slot roots are suffixes of one
shared command sequence. Calling them `SCENERY_MODEL_<slot>` incorrectly implied
that every root described a self-contained visual object.

Every confirmed top-level entry point was recursively traced through segment 2
`G_DL` commands. The extractor also scans every aligned source word for valid,
in-bounds resource commands, covering packed display lists whose entry points
have not yet been given semantic names. Their `G_VTX`, `G_SETTIMG`,
`G_LOADBLOCK`, and `G_LOADTLUT` commands address the compressed segment 3
model-resource bundle. Resources are extracted as editable N64 `Vtx` records,
CI4 textures, and RGBA16 palettes. Texture storage dimensions come from the
load-block byte count and render-tile stride; `G_SETTILESIZE` is not used as an
allocation size because courses frequently use it to repeat a smaller stored
texture.

All ten model-resource manifests now have complete structured byte coverage and
no anonymous raw parts. One eight-vertex block in Big Snowman and three
16-color palettes (one in Silver Mountain and two in Rookie Mountain) are not
referenced by any source-backed command; they remain editable structured parts
with `referenced: false`. Exact Huffman tables, bit padding, and LZ token choices
are preserved, so unchanged manifests reproduce the original compressed stream.

| Course | Display lists | Root-traced vertex loads | All packed vertex loads | Vertices | CI4 textures | RGBA16 palettes |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Big Snowman | 24 | 175 | 179 | 4,604 | 39 | 21 |
| Sunset Rock | 37 | 166 | 176 | 3,872 | 37 | 16 |
| Night Highway | 40 | 162 | 166 | 3,532 | 44 | 15 |
| Grass Valley | 23 | 228 | 230 | 6,180 | 70 | 19 |
| Dizzy-Land | 66 | 252 | 268 | 5,628 | 63 | 18 |
| Quicksand Valley | 56 | 233 | 262 | 5,616 | 52 | 14 |
| Silver Mountain | 29 | 236 | 238 | 6,115 | 66 | 24 |
| Animal Land | 30 | 131 | 135 | 3,032 | 46 | 12 |
| Ninja Land | 21 | 124 | 126 | 3,037 | 67 | 16 |
| Rookie Mountain | 21 | 85 | 87 | 1,896 | 26 | 11 |

This accounts for 347 recursively traced display lists, 1,867 packed vertex-load
commands covering 43,512 vertex records, 510 textures, and 166 palettes across
all ten environments. The asset is still called model resources, rather than
textures, because the runtime treats it as a complete RSP segment containing
all of those resource classes.

## Course sprite-table layout

The nine optional course sprite assets use the same `AssetTable` format as the
menu and race UI renderers:

```text
u32 unknown_0
u32 entry_count
CourseSpriteEntry entries[entry_count] // image offset, palette index, width, height
u16 rgba16_palettes[][16]
u8 ci4_images[]
```

Every table parses with complete byte coverage. Animal Land has no table because
the Trick Game does not load one.

| Course | Entries | Palettes | CI4 images | Decompressed size |
| --- | ---: | ---: | ---: | ---: |
| Big Snowman | 2 | 1 | 2 | `0x758` |
| Sunset Rock | 2 | 1 | 2 | `0x758` |
| Night Highway | 5 | 2 | 5 | `0xD90` |
| Grass Valley | 8 | 5 | 8 | `0x1288` |
| Dizzy-Land | 2 | 1 | 2 | `0x758` |
| Quicksand Valley | 2 | 1 | 2 | `0x758` |
| Silver Mountain | 8 | 5 | 8 | `0x1808` |
| Ninja Land | 2 | 1 | 2 | `0x758` |
| Rookie Mountain | 2 | 1 | 2 | `0x758` |

## Surface-data layout

After decompression, surface data is stored as consecutive native big-endian
tables:

```text
u16 coordinate_count
Vec3s coordinates[coordinate_count]

u16 face_count
RaceCourseSurfaceFace faces[face_count] // 8 bytes per face

u16 surface_count
RaceCourseSurface surfaces[surface_count] // 0x1C bytes per surface
```

Each face contains three coordinate indices, the gameplay surface type, and a
boolean that skips the first triangle-edge containment test.

Each `RaceCourseSurface` contains four neighboring surface indices, four
boundary coordinate indices, a reference coordinate, the path heading angle,
an inclusive/exclusive range into the face table, one unknown value at offset
`0x18`, and endpoint-clamping flags at offset `0x1A`. This is the predecessor of
Snowboard Kids 2's extracted `track_sector_mesh` format.

All ten assets parse completely, and their declared surface counts agree with
the runtime course metadata:

| Course | Coordinates | Faces | Surfaces |
| --- | ---: | ---: | ---: |
| Big Snowman | 1,283 | 1,349 | 182 |
| Sunset Rock | 1,361 | 1,522 | 160 |
| Night Highway | 1,004 | 841 | 197 |
| Grass Valley | 1,547 | 1,280 | 293 |
| Dizzy-Land | 1,128 | 951 | 212 |
| Quicksand Valley | 1,532 | 1,327 | 328 |
| Silver Mountain | 1,144 | 840 | 253 |
| Animal Land | 372 | 480 | 40 |
| Ninja Land | 381 | 321 | 68 |
| Rookie Mountain | 422 | 388 | 67 |

The editable YAML manifests use these same names: `surface_type`,
`skip_first_edge_check`, `neighbor_indices`, `boundary_coordinate_indices`,
`reference_coordinate_index`, `path_angle`, `face_start_index`,
`face_end_index`, and `edge_clamp_flags`. The word at offset `0x18` is preserved
as `unused_18`: no runtime code reads it, so the name documents the evidence
without assigning an unsupported gameplay meaning.

The remaining fields in `RaceCourseStartEntry` are now named from their runtime
uses:

| Field | Runtime role |
| --- | --- |
| `liftExitSurfaceIndex` | Surface assigned to a player leaving the upper lift-exit object |
| `liftExitOrigin` | Shared world-space origin for that object and its player exit |
| `launchRampTargetX`, `launchRampTargetZ` | Trigger center and alignment target for the launch-ramp sequence |
| `launchRampOrigin` | World-space origin used to spawn the animated launch-ramp object |
| `positiveLookaheadSurfaceStartIndex`, `positiveLookaheadSurfaceEndIndex` | Inclusive surface range using positive rather than negative path lookahead |
| `startSurfaceTargetX`, `startSurfaceTargetZ` | Steering and progress target used while on the start surface |

## Remaining documentation work

- Replace stable scenery-entry numbers with visual object names only where a
  depicted identity can be established from render or gameplay evidence.

## Runtime ownership and render prerequisites

The terrain root is one pass of the scene, not the owner of all course rendering.
`src/race/scene/race_scene_setup.c` loads course graphics and resources and
schedules independent actors. Shared scenery uses the existing shared model and
resource tables; slot 19 of `gRaceCourseObjectDisplayLists` remains the
code-resident fog panel described above. An entry-point address alone does not
establish an independently callable model or a new asset boundary.

`initCourseWaterLayer` in `src/race/course/race_course_effects.c` reads vertices
from handle 0x08 and image/palette data from the shared race-effect sprite bank
at handle 0x1C. Each `RaceCourseWaterLayerEntry` supplies separate setup and
geometry roots. `renderCourseWaterLayer` binds segment 2 to handle 0x08, loads
its identity matrix, calls the setup root, loads the texture/palette and scrolled
vertices, then calls the geometry root. Its update chooses the race-object queue
or model queue 7 from the entry flag. Calling only the terrain root omits this
scheduled pass; calling only the geometry root omits its prerequisites.

Silver Mountain snow also borrows image/palette data from handle 0x1C (entry
0x42). Handle 0x25 owns its allocated particle array; the image and palette are
borrowed pointers, not separate allocations. `initRaceGhostReplayFlow` in
`src/race/flow/race_flow.c` releases handle 0x25 along with other effect storage
when entering replay.
Scene exit calls `releaseMenuAssetHandles` through `finalizeRaceExitFlow`.
Moving billboards read their sprites from the course sprite bank at handle
0x1D. These pointers must remain valid for deferred render callbacks.

`src/engine/system_runtime.c` establishes projection and model render state,
then traverses the model callback queues in order. `gModelRenderSetupDisplayList`
sets one-cycle rendering, perspective/bilinear textures, RGBA16 palette lookup
and depth/geometry state. The effect queue also receives its viewport modelview
matrix before callbacks run. Individual roots can inherit or modify that state;
a root is not a promise to reset every cycle, fog, texture or geometry setting.
For example, `renderSilverMountainSnowParticles` loads its image/palette and
`gAlphaSpriteRenderModeDl` within that caller-established pass. Preserve the
original setup, callback order and cleanup commands together.

Spawn predicates are authored scene behavior. In Silver Mountain setup, snow
and all three moving billboards are scheduled outside the player-count gate;
only the flyover is gated by `gPlayerCount == 1`. Snow's own initializer chooses
15 particles when `gPlayerCount != 0`, otherwise 60. Sunset Rock's thrown
obstacle is inside `gRaceSplitscreenMode == 0 && gMainMenuModeSelection == 0`.
Absence under another mode does not imply a missing actor.

## Coordinate and movement contracts

World positions in scene placement entries and lift/scenery actors are already
fixed16. Packed collision `Vec3s` coordinates instead become world positions by
shifting left 17 (two world units per stored unit); retained graphics `Vtx`
coordinates follow their graphics transform. Do not apply a single scale to
all three representations. `Transform3D` uses a 0x1000 unit rotation basis and
fixed16 world translation; `allocFixedTransformMatrix` converts the basis to
packed N64 s15.16 while preserving translation's fixed16 units.

Angles use 0x1000 per turn. Forward sector traversal uses
`RaceCourseSurface.neighborIndices[1]`. Surface types 17 through 24 move a rider
by a rotated fixed16 vector `(0, 0, -0x2000)` before velocity is calculated from
current minus previous position. Their yaw is
`pathAngle - (surfaceType - 17) * 0x200`:

| Surface type | Yaw relative to pathAngle |
| --- | --- |
| 17 | 0 |
| 18 | -0x200 |
| 19 | -0x400 |
| 20 | -0x600 |
| 21 | -0x800 |
| 22 | -0xA00 |
| 23 | -0xC00 |
| 24 | -0xE00 |

`stateFlags & 0x200` suppresses this displacement. Jump/airborne modes set this
bit, but other movement modes also maintain it; this observation does not name
the bit globally as a jump flag. The original update order and signed division
in the matrix helpers are part of the movement contract.
