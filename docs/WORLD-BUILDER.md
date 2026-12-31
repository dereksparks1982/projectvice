# World Builder field guide

[Project Vice](../README.md) · [Roadmap](../ROADMAP.md) · [Engine notes](ENGINE.md)

The F12 world builder edits a separate, persistent layer over the built-in county. It is part of the native game, works offline and uses the same renderer, collision checks and service logic as normal play. Open it from ordinary gameplay with **F12**.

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
| **K** | Centre the editor on Key West and show its outline |
| **C** | Toggle the stylised Key West outline guide |
| **F** | Load and centre your reference image at the camera |
| **N** | Show / hide the loaded reference image |
| **; / '** | Shrink / enlarge the reference image |
| **J** | Jump between catalogue pages |
| **/** | Type a catalogue search; Enter accepts it and Esc clears it |
| **P** | Sample the object beneath the pointer |
| **U / R** | Undo / redo, up to 64 complete operations |

A drag, line, box or polygon is one undo operation. Boxes are limited to 4,096 cells and polygon bounding boxes to 20,000 cells. The complete layer is limited to 20,000 objects.
Polygon cell membership uses Clipper2 integer geometry; boundary cells retain the editor's existing half-open fill rule.

Choose **LAND** or **WATER** to change the playable shoreline, or **ROAD** to paint a drivable road or bridge. Terrain, roads, surface paint and decoration occupy separate slots, so painting land or grass does not delete a tree. Use the same brush with right-click to erase its layer. Water that would cover a road, building or placed object, or a road under a building or prop, asks for **Y** to confirm or **N** to cancel; the edit does not move or delete the object. **K** displays the game's approximate, stylised outline, not a surveyed or imported real-world tracing.

Right-click with **LAND** to turn built-in land into water. Right-click with **PALM**, **PINE**, **BUSH** or **FLOWERS** to clear generated vegetation in the cell after removing any placed object. Alternatively, paint with **CLEAR TREES** to suppress generated vegetation without removing placed plants; right-click with that tool to restore it. Trees are cleared by their centre, so a larger brush can help when clicking their edges. These changes do not remove built-in buildings or roads.

## Trace a reference image

Save your own reference as an uncompressed 24-bit or 32-bit BMP at `~/Documents/ProjectVice/Key-West-reference.bmp`. Images can be up to 4096 by 4096 pixels. Press **K** to go to Key West, then **F** to load the image centred on the camera. Press **C** to hide the built-in outline if it gets in the way. Use **; / '** to change the image scale; pan with WASD and press **F** again to centre the image at the new camera position. Press **N** to hide or show it while painting.

The reference is a translucent editor guide only. It does not change the terrain, appear in playtest, or travel with a `.pvmap` export. Reload it after restarting the game; send the image separately if you want to share it.

## Selection and properties

Choose Select with **2**, then click an object. Arrow keys move it by one cell. **D** duplicates it at the pointer, or one cell to the right when the pointer is still on the source. **X** deletes it. Terrain and roads can be selected and deleted, but must be repainted rather than moved or duplicated.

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

The working layer is stored beside the game save as `sunshine13.world`. It persists across new games because it describes the world rather than Ray or Kit's progress. The export is written to:

```text
~/Documents/ProjectVice/Peninsula-City.pvmap
```

The `.pvmap` file is plain text in the validated PEN5 format. It records terrain, road and vegetation overrides as well as placed objects, world positions, operators and prices. PEN1 through PEN4 layers still load. Older versions of the game cannot read PEN5 files; export a backup before updating. You can attach the exported file to a conversation; export does not replace the active layer. To import a shared map, place it at the path above, open F12, press **B**, and confirm with **Y**. Import replaces the draft, not the saved layer; undo it with **U** or discard it with **Esc**. Invalid maps leave the draft unchanged.

To share the whole local project, run `sh tools/export-project.sh` from the project directory. It creates `~/Documents/ProjectVice/ProjectVice-local.tgz`; give a different output path as an argument to keep multiple exports. It includes tracked files and non-ignored untracked files, including uncommitted changes. Review untracked files first with `git ls-files --others --exclude-standard`: they may be included. Ignored game saves, editor drafts and Git history are excluded; export the map separately with **E**. Existing archives are not overwritten.

## A safe building routine

1. Press **F12**, then **S** to establish a saved baseline.
2. Hide any layers you do not want to touch.
3. Lay broad ground with Box, then roads or borders with Line.
4. Switch to Paint for details and Select for corrections.
5. Press **V**, walk or drive through the area and try every functional service.
6. Press **F12** to return. Use **U** to revise or **S** to keep the pass.
7. Press **E** after a substantial session to make a shareable copy in Documents.

Shoreline overrides affect walking, driving, boats and the map. Painted roads are driveable hard surfaces and police can route along connected roads; use a brush at least 160 units wide for the 64-unit navigation grid and check connections in playtest. Roads over water are bridges that boats can travel under. Painted roads do not yet create new civilian traffic routes. Existing generated roads, building footprints and spawns still come from county data and code; water does not automatically relocate them.
