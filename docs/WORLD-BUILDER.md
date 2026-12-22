# World Builder field guide

[Project Vice](../README.md) · [Roadmap](../ROADMAP.md) · [Engine notes](ENGINE.md)

The F12 world builder edits a separate, persistent layer over the built-in county. It is part of the native game, works offline and uses the same renderer, collision checks and service logic as normal play. Open it from ordinary gameplay with **F12**.

## The workspace

The left catalogue contains the 15 current placeable objects. The centre remains the live game world. The right side contains the active tool, layer visibility and selected-object inspector. WASD pans the camera; hold Shift to pan quickly. The pointer snaps to a 32-unit grid.

| Input | Result |
| --- | --- |
| **1** | Paint one cell per left-click |
| **2** | Select an existing visible object |
| **3** | Draw a straight snapped line between two clicks |
| **4** | Fill the snapped rectangle between two clicks |
| Left-click | Use the active tool |
| Right-click | Erase the visible object in that cell |
| Mouse wheel | Cycle the catalogue |
| **/** | Type a catalogue search; Enter accepts it and Esc clears it |
| **P** | Sample the object beneath the pointer |
| **U / R** | Undo / redo, up to 64 complete operations |

A line or box is one operation, so a single **U** removes the entire stroke. Filled boxes are limited to 4,096 cells per operation and the complete layer is limited to 20,000 objects.

## Selection and properties

Choose Select with **2**, then click an object. Arrow keys move it by one cell. **D** duplicates it at the pointer, or one cell to the right when the pointer is still on the source. **X** deletes it.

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

The working layer is stored beside the game save as `sunshine10.pv.world`. It persists across new games because it describes the world rather than Ray or Kit's progress. The export is written to:

```text
~/Documents/ProjectVice/Peninsula-City.pvmap
```

The `.pvmap` file is plain text in the validated PEN2 format. It records the type, world position, operator and price of every placed object. You can keep versions of it, attach it to a future conversation or compare it with another export. Export does not replace the active layer.

## A safe building routine

1. Press **F12**, then **S** to establish a saved baseline.
2. Hide any layers you do not want to touch.
3. Lay broad ground with Box, then roads or borders with Line.
4. Switch to Paint for details and Select for corrections.
5. Press **V**, walk or drive through the area and try every functional service.
6. Press **F12** to return. Use **U** to revise or **S** to keep the pass.
7. Press **E** after a substantial session to make a shareable copy in Documents.

The current builder edits the overlay layer. Base shorelines, generated streets, building footprints, traffic lanes and spawns still come from the county data and code. Those are the next authoring systems to move into this workspace.
