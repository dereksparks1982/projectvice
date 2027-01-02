# World Builder field guide

[Race and Chase 9](../README.md) · [Roadmap](../ROADMAP.md) · [Engine notes](ENGINE.md)

Press **Enter** or click on the title screen to open the builder. The default map approximates the reference layout with original generated terrain, editable road paths, many town building cells and vegetation props. Land, water and object placement use layout classifications derived from the reference, not its visible artwork. Ground details and overview labels are not individual objects. Reconstructed roads and building cells have normal editor and collision behavior. The classic base retains the original terrain-only geography, scaled 7.125 times in both directions. Walking speed and 32-unit cells are unchanged. **F8** toggles music; **F9** cycles automatic, city, country, swamp and island tracks. Automatic selection follows the selected base, not custom town placements; wiped maps default to the city track. Choose a track with F9 for a custom region. The choice lasts for the session, not in the map. **M** shows the full 7,410 by 16,416 cell canvas. At that zoom its tall rectangular outline fits inside the workspace: dark areas outside the gold border are beyond the map, not ocean. Use **+ / -** or the wheel to zoom; right-drag to pan. Click **SET START**, then click open land or road to place the playtest character. A gold marker shows the start. Click **PLAYTEST** and use **F12** to return. You can also point at land and press **T**. The chosen start is reused during the current session, not saved in the map.

## The workspace

The category bar stays visible. **Terrain** opens first: blue Water, tan Land, green Grass, yellow Sand, brown Dirt, gray Rock and olive Swamp. These colors change playable ground. **Nature** contains trees and individual rocks; **Roads** contains streets, tarmac and paving. Use **Transport** for bus routes and stops, **Vehicles** for cars and parked rides, and **People** for pedestrians and riders.

The default base is the reference-based test map. Press **G** to switch to the classic county base. Save the current draft before switching; the bases use separate `terrain.large.world` and `terrain.classic.world` files, so edits do not cross between them. Earlier `terrain.editable.world`, `terrain.image.world` and `terrain.reference.world` files are left untouched. The terrain inks include deep sea, shallows, bog water, mud, marsh, forest and concrete. On first launch, an existing `terrain.world` is copied into the classic slot if that slot is empty. Choose a road type and **Select** to reshape a reconstructed road; select a building cell or vegetation prop and press **X** to remove it. **U** undoes the change.

To draw an island, choose **Terrain → Wipe Map**, then confirm. Zoom in and trace a closed shore with **Land** and **Pencil / 1 Cell**. Choose **Grass**, click **Bucket Fill**, then click inside. The bucket follows matching ground up, down, left and right, not through diagonal corners. If the fill reaches the map edge, check for gaps before applying. **Esc** cancels a running or pending fill. Choose **Paint** to return to brushing.

## Road networks

Choose **Roads → 2 Lane, 4 Lane, 6 Lane or Dirt Road**. Left-drag from the start to the end and release to build a road. You can also click points for a curved preview, then click **Finish** or press **Enter** to build it. Right-drag pans. **U** removes the last point before building, and **Cancel** or **Esc** abandons the preview. Endpoints snap to nearby existing road points, and crossing roads connect. Roads over water are driveable bridges. The existing **Road** paint brush remains available for free-form surfaces.

Choose **Select** and drag a road's points to reshape it. To remove a drawn road, select a road type, choose **Bulldoze**, and click the road. This removes the whole path drawn in one operation; **U** restores it. **X** also deletes a selected road. Asphalt roads get automatic center and lane markings; dirt roads are unmarked. **Yellow Line**, **White Line** and **Erase Lines** let you paint over or hide markings. Press **O** to rotate manual markings, or use **Line** for a straight run. Removing a manual marking with **Bulldoze** while a marking tool is selected restores the automatic marking underneath.

Road surfaces keep a consistent visual width on bends and diagonals at every editor zoom and in playtest. Driving and the traffic preview still use the existing cell-based road surface, which can extend slightly beyond the visible edge. Lane markings and widths do not yet give traffic lane-changing, intersection priority, or collision avoidance.

In playtest, the camera follows the road's direction as it bends, not the vehicle's steering. Press **[ / ]** for a fixed manual quarter-turn, or **C** on a road to restore automatic road alignment. Walking and aiming follow the rotated view.

Place a **Cyclist**, **Bicycle Cop**, **Motorcyclist** or **Motor Cop** on open land or a painted road using the Props layer. In **V** playtest they follow connected road cells, turning back at dead ends, or ride across open ground. Each playtest starts at the saved or draft placements. Officers ride without pursuing the player.

The top tabs switch departments. Click a thumbnail on the left to paint, or its **+** to pin it to **Favorites** for the current session. **-** unpins it. Scroll the catalogue or use **Prev / Next**. Click the search field or press **/** to search all departments. Click a result or press Enter to use the first match. The lower toolbar provides undo, redo, brush size, zoom, overview, planning views, save and playtest.

### Vehicles and airports

In **Vehicles**, select **CITY VEHICLE**, then click **BROWSE MODELS** to see all 118 sprites. Click a sprite to choose it; use the page buttons or arrow keys to browse, and **Esc** to close. The **- / + MODEL** buttons also step through sprites. At full zoom the pointer previews the chosen sprite before placement. **Rotate** or **O** changes its facing. Click the card again before changing the next placement; selecting an existing vehicle instead changes that placement, and **U** undoes that change. Models already classified as pickups or vans in traffic also behave as pickups or vans in playtest. Other sprites use ordinary car handling, including unclassified specialty vehicles.

Use **HELICOPTER** or **SMALL PLANE** in Vehicles, **HELIPAD** in Transport, and **RUNWAY MARK** in Roads. Runway marks need a road beneath them; use **6 LANE** or another road to draw the runway. Aircraft must be placed on clear land. In playtest, approach and press **F** to board; **W/S** changes speed and **A/D** turns. Stop over clear ground and press **F** to exit. Both use simplified flight: planes do not yet require a runway or simulate altitude, fuel or takeoff.

Newly generated reference maps include Pen City International, the Mangrove airstrip and a Keys airfield sharing the drag strip. Each has a helipad and parked aircraft. Existing saved maps are never replaced or regenerated, so use these tools to add airports to a saved map. Place and save your work with **S**, set a nearby start, then **PLAYTEST**; **F12** returns to the editor.

The centre shows the world; at zoomed-out scales it uses a simplified overview. The right side contains tools, layer visibility and the inspector. WASD pans; hold Shift to pan quickly. The pointer snaps to a 32-unit grid.

| Input | Result |
| --- | --- |
| **1** | Paint with a left-click or drag |
| **2** | Select an existing visible object |
| **3** | Draw a straight snapped line between two clicks |
| **4** | Fill the snapped rectangle between two clicks |
| **5** | Polygon: click three or more corners, then Enter to fill |
| Left-click | Use the active tool |
| **6** or **Bulldoze** | With a road type selected, click a drawn road to remove its whole path. Otherwise, click or drag to remove the top visible placement in each cell. |
| **7** Curve | Click the start, a bend control point, then the end |
| **8** Ring | Click the centre, then a point on the circumference |
| **9** Block copy | Click two opposite corners. **Y** rotates the copy, **I** mirrors it. Click to paste, **Esc** cancels the selection |
| Right-drag | Pan the map without editing, even with Bulldoze selected |
| **[ / ]** or **Brush - / +** | Resize the brush from 1 to 1,025 cells across. Sizes increase in larger steps above 25 cells. Paint and ordinary bulldozing outline the actual footprint on the map. The outline stays at the last map position while you use the size buttons, so you can see it grow or shrink before painting. |
| Mouse wheel | Zoom; over the catalogue, scroll its entries |
| **- / +** or **, / .** | Zoom out / in |
| **SET START** | Click open land or road to set the playtest character's start; **Esc** cancels |
| **G** | Switch between the default reference map and the classic county; requires a saved or clean draft |
| **K** | Centre the editor on Cayo Vista and show its outline |
| **C** | Toggle the stylised Cayo Vista outline guide |
| **F** | Load and centre your reference image at the camera |
| **N** | Show / hide the loaded reference image |
| **; / '** | Shrink / enlarge the reference image |
| **J** | Jump between the first and last catalogue pages |
| **/** | Type a catalogue search; Enter accepts it and Esc clears it |
| **P** | Sample the object beneath the pointer |
| **U / R** | Undo / redo, up to 64 complete operations |
| **Z** | Cycle through four city and town layouts |
| **Q** | Preview the selected layout at the pointer; **Y** places it, **N** cancels |
| **0** | Wipe the entire map, or restore the built-in map (asks **Y / N**) |

A drag, bucket fill, line, box or polygon is one undo operation. Large maps retain fewer undo steps to limit memory use. Boxes are limited to 4,096 cells and polygon bounding boxes to 20,000 cells. Use Bucket Fill for large areas. All 121,642,560 terrain cells can be painted independently of object placement. The shared million-record ceiling is gone.
Polygon cell membership uses Clipper2 integer geometry; boundary cells retain the editor's existing half-open fill rule.

Choose **LAND** or **WATER** to change the playable shoreline, or **ROAD** to paint a road or bridge. Terrain, roads, surface paint and decoration occupy separate slots, so painting land or grass does not delete a tree. If water reaches a road or object, or a road reaches a building or prop, the stroke stops and a warning appears. Click **Apply** (**Y**) or **Cancel** (**N** or **Esc**). Cancelling skips only the pending segment. **U** undoes the completed stroke, including any confirmed segment. The edit does not move or delete the object.

Select **Bulldoze** and left-click to remove a placement. Dragging back over a cell in the same stroke leaves underlying placements intact. Hidden layers are protected. With a road-network type selected, a click instead removes the whole drawn road. Select a catalogue item or press **1** to return to painting. To remove original land, paint **WATER**.

## Wipe the entire map

Press **0**, read the warning, then **Y** to confirm or **N** to cancel. Nothing changes until you confirm, and nothing is written until you save. The wipe is one undo step: it clears every placed object and painted cell, and removes all built-in terrain, roads, vegetation, buildings, scenery and services. Press **0** again to restore the built-in map; anything painted or placed since the wipe stays on top of it.

The wiped world is open water. Paint land, point at it and press **T** to move there, then **V** to walk. Restoring the terrain does not bring back any cities or activities. Playtest positions are temporary. Save edits with **S** before quitting.

Saving a wipe over an existing world layer first copies that file to the matching `.bak` file, or the first free numbered backup. If the copy fails, the wipe is not saved. Press **0** to restore terrain or replace the active `terrain.reference.world` / `terrain.classic.world` with a backup to recover previous edits.

**Wipe Map** always starts over, even on a custom ocean map. **Restore Original** restores the built-in geography beneath your edits. A wiped map uses reserved record type 1000.

## Place a city or town

Press **Z** to choose City 1, City 2, Crossroads or Village. Point at the centre of a large open area and press **Q**; the proposed roads and buildings appear as an overlay. Press **Y** to place or **N** to cancel. The layouts are four fixed citygen-generated templates, not an unlimited random generator. The game itself needs no Node.js or network access.

The whole road layout must fit on land and avoid existing structures and placed objects, or placement is cancelled. Individual buildings that overlap existing roads, structures, objects or people are skipped. The preview shows the full template before those checks. Ground, Nature and Props layers must be shown. One **U** undoes the entire placement. Roads and solid building tiles can also be edited individually; buildings block movement but do not yet have interiors. Place traffic manually to use these roads.

## Trace a reference image

Save your own reference as an uncompressed 24-bit or 32-bit BMP at `~/Documents/ProjectVice/Key-West-reference.bmp`. Images can be up to 4096 by 4096 pixels. Press **K** to go to Cayo Vista, then **F** to load the image centred on the camera. Press **C** to hide the built-in outline if it gets in the way. Use **; / '** to change the image scale; pan with WASD and press **F** again to centre the image at the new camera position. Press **N** to hide or show it while painting.

The reference is a translucent editor guide only. It does not change the terrain, appear in playtest, or travel with a `.pvmap` export. Reload it after restarting the game; send the image separately if you want to share it.

## Rooms and decoration

1. In **Buildings**, choose Wood Floor, Tile Floor or Carpet, then use **Box** on clear land. Build on the map itself, not inside a solid preset building.
2. Draw walls with **Line**. A Wall, Window or Fence blocks one full cell in playtest. Replace a segment with a Doorway or Gate to make a passage. Use **T** to move the player out of the construction area first.
3. In **Interiors**, choose a thumbnail. Use **Rotate** or **O** for quarter turns and pick one of nine swatches. At full zoom the pointer previews the finished item. A floor and a furnishing can share a cell. Furniture and outdoor decorations are visual props, not interactive appliances.
4. Use **Select** on a placed item to change its properties. Arrow keys nudge furniture and decorations, **D** duplicates at the pointer, and **P** samples the item, rotation and finish. **Block Copy** can repeat an entire furnished room. **Save** and **Export** preserve finishes and orientation.

**Automatic roofs.** Fill the interior with floor tiles and enclose all four sides with walls, windows and at least one exterior doorway. Leave clear land on both sides of each door. In playtest, stand one cell beside the doorway and press **F** to cross it. The roof lifts for that building only, including rooms joined by internal doors. Leave through an exterior doorway to restore the roof. Gates stay open and do not enclose roofs. The editor always shows the layout.

**Blue phones.** Place **Services → Phone Booth**. On foot, **E** talks to a nearby pedestrian or officer, or uses a nearby phone. Dial **1** to summon a driveable cab to a clear road within eight cells, **2** for directions to the nearest civic facility, or **3** to relay a message to another booth for $5. With two booths, a nearby phone may ring: **E** accepts a relay job, or ignore the call. Calls, jobs and cabs are playtest-only.

## City tools

Pick a brush first, then a construction tool. Lines, curves and rings connect road and path cells edge to edge. Block copy takes all visible placements in the rectangle. The first corner is the paste anchor; paste into empty space to avoid overwriting work. Rotate and mirror also transform direction arrows. Each paste is independently undoable.

**Streets.** Draw Road first. Add One Way, No Left, No Right, Speed Limit, Signal and Stop Sign to road cells. Separate parallel one-way roads can form opposing lanes. Use **O** to rotate an arrow or starting direction and the inspector's **- / +** buttons to adjust a selected speed limit (10 to 90 displayed units). Traffic obeys the limits, alternates east-west and north-south signal phases every four simulation seconds and pauses at stop signs. These controls guide simulated traffic, not the player.

**Traffic.** Place traffic cars and patrol cars on roads. Pedestrians and foot cops follow connected sidewalks and crosswalks; cyclists can follow bike lanes. Route a bus by painting Bus Route over a road, marking Bus Stops and placing a City Bus on the route. It waits two simulation seconds at each stop. Vehicles prefer straight ahead, then right, left and finally a U-turn. This is a route preview, not collision-aware traffic, passenger demand or police pursuit.

**Zoning.** Paint residential, commercial, industrial, farm, mixed-use or park areas. Select a zone or building and use the inspector's **- / +** buttons for one to nine floors. **Y** outside Block Copy and confirmation prompts develops vacant roadside zone cells across the draft, including those separated from the road by one sidewalk cell. Farms develop one floor; parks remain open. **U** reverses development. Tab shows planned housing and job capacity based on building cells and floors, not simulated residents.

**Utilities and overlays.** Connect Power Line, Water Pipe or Sewer Pipe from a cell next to the matching Power Plant, Water Tower or Sewer Works to the building cell itself. Lines can overlap without connecting to other utility types. **Tab** cycles zoning, power, water, sewer, fire, police, hospital, waste, last playtest traffic and normal view. Pink marks disconnected lines and buildings. Fire stations, police HQs, hospitals and waste depots show planning radii adjustable with the inspector's **- / +** buttons. These views measure connectivity or distance, not resource flow or dispatch. Traffic colours count departures by non-pedestrian map actors; restarting playtest clears the counts.

**Street playtest.** Parking paints a bay. Place a Parked Car, Parked Moto or Parked Bike separately. Press **T** nearby, then **V**. Use **F** to enter or exit at low speed, **W/S** to accelerate or reverse, **A/D** to steer and **Shift** to brake or pedal faster. **Space** freezes or resumes map actors while you explore. **1 / 2 / 3** set normal, double or quadruple simulation speed. **Esc** pauses everything. **F12** returns to the editor. Driving never changes the saved vehicle locations.

## Selection and properties

Choose Select with **2**, then click an object. Arrow keys move ordinary props by one cell. **D** duplicates them at the pointer, or one cell to the right when the pointer is still on the source. **X** deletes the selection. Use Block Copy or repaint for terrain, roads, building tiles, vegetation masks and grid-based city tools.

For working fuel pumps and other services, **O** cycles the operator and the inspector's **- / +** buttons decrease or increase the fuel delivered per dollar. Sampling with **P** copies the object's brush, operator and price into the placement settings. Existing service behaviour is live during a playtest.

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

The active working layer is stored in `$XDG_DATA_HOME/projectvice/terrain.reference.world` or `terrain.classic.world` (normally under `~/.local/share/projectvice/`). Earlier campaign files are not loaded or overwritten. The export is written to:

```text
~/Documents/ProjectVice/Peninsula-City.pvmap
```

The `.pvmap` file is plain text. Maps with road networks or manual markings use PEN8, preserving editable road points and types; other terrain maps use PEN7. Previous-size maps load centered in the larger canvas, with terrain, objects and roads moved together and ocean on every side. The first save backs up the old working layer beside the map file. Older builds cannot read maps saved at the larger dimensions. Export does not replace the active layer. To import a shared map, place it at the path above, open F12, press **B**, and confirm with **Y**. Import replaces the draft, not the saved layer; undo it with **U** or discard it with **Esc**. Invalid maps leave the draft unchanged.

To share the whole local project, run `sh tools/export-project.sh` from the project directory. It creates `~/Documents/ProjectVice/ProjectVice-local.tgz`; give a different output path as an argument to keep multiple exports. It includes tracked files and non-ignored untracked files, including uncommitted changes. Review untracked files first with `git ls-files --others --exclude-standard`: they may be included. Ignored game saves, editor drafts and Git history are excluded; export the map separately with **E**. Existing archives are not overwritten.

## A safe building routine

1. Press **F12**, then **S** to establish a saved baseline.
2. Hide any layers you do not want to touch.
3. Lay broad ground with Box, then roads or borders with Line.
4. Switch to Paint for details and Select for corrections.
5. Press **V**, walk or drive through the area and try every functional service.
6. Press **F12** to return. Use **U** to revise or **S** to keep the pass.
7. Press **E** after a substantial session to make a shareable copy in Documents.

Shoreline overrides affect walking, driving and the map. Painted roads are driveable hard surfaces. Roads over water act as bridges. Manually placed traffic follows connected road cells. Painting water does not relocate objects; actors on blocked or submerged cells do not start in playtest.

## Building artwork

Connected building tiles with the same type and floor count share an overhead roof. Tiles remain individually editable and keep their existing collision. New reference maps set buildings back from roads, add sidewalks along some town streets and may generate larger Pen City buildings; saved maps retain their current layouts.
