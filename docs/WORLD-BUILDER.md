# World Builder field guide

[Project Vice](../README.md) · [Roadmap](../ROADMAP.md) · [Engine notes](ENGINE.md)

The game opens in the builder on terrain and water only. The original geography is scaled 7.125 times in both directions, with unchanged walking speed and 32-unit cells. **M** fits the full 3,705 by 8,208 cell canvas; scroll over land to zoom toward the pointer. **T** sets your walking position, **V** playtests and **F12** returns to the draft.

## The workspace

The left catalogue contains terrain, surfaces, plants, props and services. The centre shows the world; at zoomed-out scales it uses a simplified overview. The right side contains tools, layer visibility and selection. WASD pans; hold Shift to pan quickly. The pointer snaps to a 32-unit grid.

| Input | Result |
| --- | --- |
| **1** | Paint with a left-click or drag; right-drag erases |
| **2** | Select an existing visible object |
| **3** | Draw a straight snapped line between two clicks |
| **4** | Fill the snapped rectangle between two clicks |
| **5** | Polygon: click three or more corners, then Enter to fill |
| Left-click | Use the active tool |
| Right-click | Erase the visible object in that cell |
| **[ / ]** | Decrease / increase brush radius |
| Mouse wheel | Zoom; over the catalogue, scroll its entries |
| **, / .** | Zoom out / in |
| **K** | Centre the editor on Parrot Cove and show its outline |
| **C** | Toggle the stylised Parrot Cove outline guide |
| **F** | Load and centre your reference image at the camera |
| **N** | Show / hide the loaded reference image |
| **; / '** | Shrink / enlarge the reference image |
| **J** | Jump between catalogue pages |
| **/** | Type a catalogue search; Enter accepts it and Esc clears it |
| **P** | Sample the object beneath the pointer |
| **U / R** | Undo / redo, up to 64 complete operations |
| **Z** | Cycle through four city and town layouts |
| **Q** | Preview the selected layout at the pointer; **Y** places it, **N** cancels |
| **0** | Wipe the entire map, or restore the built-in map (asks **Y / N**) |

A drag, line, box or polygon is one undo operation. Boxes are limited to 4,096 cells and polygon bounding boxes to 20,000 cells. The complete layer is limited to 20,000 objects.
Polygon cell membership uses Clipper2 integer geometry; boundary cells retain the editor's existing half-open fill rule.

Choose **LAND** or **WATER** to change the playable shoreline, or **ROAD** to paint a drivable road or bridge. Terrain, roads, surface paint and decoration occupy separate slots, so painting land or grass does not delete a tree. Use the same brush with right-click to erase its layer. Water that would cover a road, building or placed object, or a road under a building or prop, asks for **Y** to confirm or **N** to cancel; the edit does not move or delete the object. **K** displays the game's approximate, stylised outline, not a surveyed or imported real-world tracing.

Right-click with **LAND** to turn built-in land into water. Right-click with **PALM**, **PINE**, **BUSH** or **FLOWERS** to clear generated vegetation in the cell after removing any placed object. Alternatively, paint with **CLEAR TREES** to suppress generated vegetation without removing placed plants; right-click with that tool to restore it. Trees are cleared by their centre, so a larger brush can help when clicking their edges. These tools do not remove built-in buildings or roads; use the whole-map wipe for that.

## Wipe the entire map

Press **0**, read the warning, then **Y** to confirm or **N** to cancel. Nothing changes until you confirm, and nothing is written until you save. The wipe is one undo step: it clears every placed object and painted cell, and removes all built-in terrain, roads, vegetation, buildings, scenery and services. Press **0** again to restore the built-in map; anything painted or placed since the wipe stays on top of it.

The wiped world is open water. Paint land, point at it and press **T** to move there, then **V** to walk. Restoring the terrain does not bring back any cities or activities. Playtest positions are temporary. Save edits with **S** before quitting.

Saving a wipe over an existing world layer first copies that file to `terrain.world.bak`, or the first free numbered backup. If the copy fails, the wipe is not saved. Press **0** to restore terrain or replace `terrain.world` with a backup to recover previous edits.

A wiped map is stored as a reserved PEN6 record (type 1000). Builds without this feature reject such files.

## Place a city or town

Press **Z** to choose City 1, City 2, Crossroads or Village. Point at the centre of a large open area and press **Q**; the proposed roads and buildings appear as an overlay. Press **Y** to place or **N** to cancel. The layouts are four fixed citygen-generated templates, not an unlimited random generator. The game itself needs no Node.js or network access.

The whole road layout must fit on land and avoid existing structures and placed objects, or placement is cancelled. Individual buildings that overlap existing roads, structures, objects or people are skipped. The preview shows the full template before those checks. Ground, Nature and Props layers must be shown. One **U** undoes the entire placement. Roads and solid building tiles can also be edited individually; buildings block movement and projectiles but do not yet have interiors or services. Police can use connected road cells; civilian traffic does not yet follow these roads.

## Trace a reference image

Save your own reference as an uncompressed 24-bit or 32-bit BMP at `~/Documents/ProjectVice/Key-West-reference.bmp`. Images can be up to 4096 by 4096 pixels. Press **K** to go to Parrot Cove, then **F** to load the image centred on the camera. Press **C** to hide the built-in outline if it gets in the way. Use **; / '** to change the image scale; pan with WASD and press **F** again to centre the image at the new camera position. Press **N** to hide or show it while painting.

The reference is a translucent editor guide only. It does not change the terrain, appear in playtest, or travel with a `.pvmap` export. Reload it after restarting the game; send the image separately if you want to share it.

## Selection and properties

Choose Select with **2**, then click an object. Arrow keys move it by one cell. **D** duplicates it at the pointer, or one cell to the right when the pointer is still on the source. **X** deletes it. Terrain, roads, building tiles and vegetation masks can be selected and deleted, but must be repainted rather than moved or duplicated.

For working fuel pumps and other services, **O** cycles the operator and **− / =** decreases or increases the fuel delivered per dollar. Sampling with **P** copies the object's brush, operator and price into the placement settings. Existing service behaviour is live during a playtest.

## Layers

Objects are grouped into Ground, Nature, Props and Services. Press **L** to choose the active layer, **H** to show or hide it and **A** to reveal everything. Clicking a layer row also toggles it.

A hidden layer is locked: it cannot be selected or erased. This lets you repaint ground without knocking out benches or work on services without disturbing scenery. Layer visibility is an editor aid only; all saved layers appear in normal play.

## Save, test, discard and export

| Input | Result |
| --- | --- |
| **S** | Save the working world layer without closing the builder |
| **V** | Playtest the current draft immediately |
| **F12** during playtest | Return to the same draft, selection and undo history |
| **Enter** | Save and leave the builder |
| **Esc** | Discard changes made since the most recent save and leave |
| **E** | Export a human-readable map hand-off |
| **B** | Import that hand-off into the draft after confirmation |

The working layer is stored in `$XDG_DATA_HOME/projectvice/terrain.world` (normally `~/.local/share/projectvice/terrain.world`). Earlier campaign files are not loaded or overwritten. The export is written to:

```text
~/Documents/ProjectVice/Peninsula-City.pvmap
```

The `.pvmap` file is plain text in the validated PEN6 format. It records terrain, road, building and vegetation overrides as well as placed objects, world positions, operators and prices. PEN1 through PEN5 layers still load. Older versions of the game cannot read PEN6 files; export a backup before updating. You can attach the exported file to a conversation; export does not replace the active layer. To import a shared map, place it at the path above, open F12, press **B**, and confirm with **Y**. Import replaces the draft, not the saved layer; undo it with **U** or discard it with **Esc**. Invalid maps leave the draft unchanged.

To share the whole local project, run `sh tools/export-project.sh` from the project directory. It creates `~/Documents/ProjectVice/ProjectVice-local.tgz`; give a different output path as an argument to keep multiple exports. It includes tracked files and non-ignored untracked files, including uncommitted changes. Review untracked files first with `git ls-files --others --exclude-standard`: they may be included. Ignored game saves, editor drafts and Git history are excluded; export the map separately with **E**. Existing archives are not overwritten.

## A safe building routine

1. Press **F12**, then **S** to establish a saved baseline.
2. Hide any layers you do not want to touch.
3. Lay broad ground with Box, then roads or borders with Line.
4. Switch to Paint for details and Select for corrections.
5. Press **V**, walk or drive through the area and try every functional service.
6. Press **F12** to return. Use **U** to revise or **S** to keep the pass.
7. Press **E** after a substantial session to make a shareable copy in Documents.

Shoreline overrides affect walking, driving, boats and the map. Painted roads are driveable hard surfaces and police can route along connected roads; use a brush at least 160 units wide for the 64-unit navigation grid and check connections in playtest. Roads over water are bridges that boats can travel under. Painted roads do not yet create new civilian traffic routes. Existing generated roads, building footprints and spawns still come from county data and code; water does not automatically relocate them. A wiped map has none of them.
