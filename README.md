# Race and Chase 9

**Race and Chase 9** is an original, straight-down crime sandbox moving to a **1980s** setting in fictional Peninsula County, inspired by the Florida Keys. Existing world and story content has not yet been converted to the new era; older release notes describe earlier settings.

**Playtest** starts with a mandatory prologue: Ray and Kit head for Mangrove Cove in the old blue Camaro, ditch it at a roadblock, hide in the swamp, and take a buggy to the safe house. Get out and press **F** to enter; after Ray's old friend offers them a place to stay, free roam begins. The Camaro can optionally be bought back from police impound. Failure during the prologue rewinds it without hospital fees. Flashing arrows show the way, and driving the wrong way rewinds to the start. **Left-click** shoots at the spot you pick, from the car or on foot; Kit fires at chasing cops. When you start driving, the view turns once to lay the road level; it never turns or zooms on its own after that (**[ ]** rotates by hand, **C** realigns), and cars collide. **M** picks a driving autopilot destination (**X** off; steering cancels), **Q** attacks, **O** changes clothes by a parked car and **E** interacts or claims the impound. Traffic drives the roads. Nobody retaliates at once: witnesses remember only the clothes or vehicle they actually saw, including you arriving or leaving. Set a start in the builder to skip the story.

Nearby cars have engine sounds that rise with speed; active police cars sound sirens that fade with distance. Sound effects are independent of the radio. The CC0 engine loop was generated from the `engine_v8_idle` preset of [Pimoroni FX Sounds](https://github.com/pimoroni/fx-sounds), revision `166b1438458f8cd82ed0cda30f19e72d8d015a27`; see `licenses/fx-sounds-cc0.txt`. The siren is a CC0 recording of a real Whelen wail and yelp; see `licenses/police-siren-cc0.txt`.

The pistol sound uses a CC0 9mm recording by michorvath; see `licenses/pistol-9mm-cc0.txt`.

Wrecked cars, and cars left in the road, are towed to a yard in Mangrove Cove, Pen City or Cayo Vista; dying tows yours too. Press **E** at the yard to claim one for $150 before it is crushed, 24 game hours later. Day (6 AM to 6 PM) and night each last six real hours. **Esc** opens the pause menu: three save slots, load, new game and an autosave switch. The game autosaves every minute and at story checkpoints, and cannot be saved during the chase.

Traffic is not guaranteed to brake when you run into the street: some drivers yield, others keep going. A car can injure Ray; a fast impact can knock him out or kill him, with low health increasing the danger. Outside the prologue, he recovers at the nearest hospital for up to $100 after a knockout or $500 after death, never going into debt. Cars can also knock Kit down while she follows on foot; she gets up and resumes following after two seconds.

After the safe-house conversation, the friend repaints and replates the swamp buggy. Press **Y** on foot at the safe house for a repeatable chop-shop request: steal the marked vehicle and bring it back undamaged enough to drive. **Y** cancels an active job; like other side jobs, it does not resume after loading a save. Traffic and chop-shop cars use civilian designs from the [Seveneves.ai vehicle pack](https://sevenevesai.itch.io/100-cars-vehicles-pixel-art-pack). Existing saves retain their Kenney Racing Pack designs. See `licenses/seveneves-vehicles.txt` and `licenses/kenney-racing-pack.txt`.

**Weapons:** hold **Tab** on foot, or click **middle-mouse**, to open the weapon wheel. Every carried weapon has its own named, clickable slot. Point or scroll to select; release Tab or left-click to equip. **Esc** cancels. While driving, Tab cycles sidearms/SMGs; middle-mouse still opens the wheel. Carry at most two firearms and one melee weapon, with fists always available. Armed people drop their weapons when killed. Nearby drops show their names; **F** picks one up and **J** drops the equipped weapon, preserving its ammunition.

**Storage and gunsmiths:** **E** beside a vehicle opens its cargo; at Ray's safe house, choose **Weapon Locker** from the rest/save menu. Gun stores have individual lockers and sell firearms. Gunsmiths offer blued, nickel and parkerized finishes, a match barrel (20% more range, 10% slower fire) and a tuned trigger (15% shorter fire delay). Click a menu item or use **W/S + Enter**. Work costs ordinary game cash, with no edition or chapter restrictions. Stored weapons, ammunition and custom parts survive saves and impound; the Camaro's opening impound does not confiscate cargo. Crushed vehicles still lose their contents.

**Street life:** buildings front streets or back roads, and businesses can occupy multi-row footprints. Cove waterfront businesses include fish houses, bait shops and boat repair; town shops include diners, general stores and a gunsmith. Pen City adds banks, warehouses and gun stores; the Keys emphasize motels, diners and marine businesses. Pedestrians spawn in towns, not along the interstate. Most Cove villagers are fishermen. Public phone boxes are blue and plentiful: witnesses without mobiles must physically reach one and finish a call. Mobile ownership is restricted to wealthy pedestrians, absent in Mangrove Cove and rarer in the Keys than Pen City.

After hiding in the opening swamp escape, find the nearby **swamp buggy** and drive to Ray's **safe house in Mangrove Cove**. An **airboat** waits at a usable shore farther south.

Fail to drive away in the opening and officers pull Ray out of the Camaro: red/blue **BUSTED** lights precede a flashback and another escape attempt. The solid police barricade causes civilian traffic to queue in both directions. Cruisers remain parked when their officers pursue on foot. Bodies remain recognizable until a morgue crew collects them; injured pedestrians receive an ambulance. Collection vehicles take their occupants to a hospital/morgue, independently of vehicle towing. Uncollected bodies and active recovery jobs are saved.

The bottom-left **GPS minimap** shows nearby terrain, streets, police, the selected route and the current objective. Bearing and distance live inside its footer, not across the top of the screen. It stays north-up while the driving camera turns; its player arrow shows your heading. Distance is in 32-world-unit grid units. Click the minimap or press **M** for the full destination map.

The map is slightly larger in area than Ultima Online's. Terrain now includes deep sea, shallows, bog water, mud, marsh, forest and concrete. The reference base saves to `terrain.large.world`; older `terrain.editable.world` edits are left untouched.

The default test map is original pixel art based on the supplied reference layout: Mangrove Cove, an old fishing village reaching down to the cove, west of Pen City, the Everglades inland, and Cayo Vista across the southern Keys. Its main roads, many town building cells and vegetation are editable editor elements. The world builder keeps the previous county available as an alternate; press **G** there to switch bases. Each base has its own saved editor layer.

The creative direction is original top-down pixel art and a grounded, morally gray crime story. Ray and Kit are committed partners in an open relationship; intimacy, casino trips and other social activities are optional, with no relationship meter or forced family arc. See [the encounter design](docs/ENCOUNTERS.md) for the tone and relationship rules.

## Terrain-only build

The retro title screen flashes **INSERT COIN**; press **Enter** or click to start. The title plays **80's Synth Wave** by Alex McCulloch (Pro Sensory). The city plays **Funked Up**, Mangrove Cove **Jazzy blues**, the Everglades **Plomo** and the islands **Reggae**; all are [CC0](https://creativecommons.org/publicdomain/zero/1.0/) recordings, credited in `licenses/`. Music plays offline. **F8** toggles music without muting sound effects; **F9** cycles automatic, city, country, swamp and island music. Automatic music follows the selected map’s geography; a wiped map defaults to city music. Custom towns do not automatically create music boundaries, so use F9 to choose a track for them.

**Custom radio:** put your own WAV, MP3 or FLAC tracks in station folders beneath `~/Music/Radio Stations`, then start the game. Collection folders work too: `Radio Stations/GTA Vice City/Emotion 98.3/*.mp3` becomes the station **Emotion 98.3**, not a station named after a track or “GTA Vice City.” Each folder containing supported audio becomes a separate station; tracks play alphabetically and loop. Stations are on air from the moment the game starts, so tuning in joins them wherever they have got to. Stolen vehicles usually have a random station playing; the Camaro remembers its last station. The station folder name and volume show for a few seconds after tuning. The radio plays only while you are in a vehicle. In playtest, **R** turns radio on/off, **Left/Right** tunes the previous/next station and **Up/Down** changes radio volume by 10%; use **WASD** to drive. Selection, volume and on/off are saved, and radio plays locally without an external player. Restart after changing your folders. Set `RC9_RADIO_DIR` to use a different root folder. Custom audio is not bundled or uploaded.

**Race tracks:** the GPS map marks a dirt figure-8 near Mangrove Cove, a paved oval near Pen City, a drag strip at the closed military base past Cayo Vista and a mud run in the swamp. Drive to a start line and press **T** to pay the entry fee and race; **T** again forfeits. Lose any police first. On the drags, don't move before the lights.

**Opening chase:** Kit drives while you click to shoot; Ray can't hit anything, so she takes the gun and hands you the wheel. Stay on the road, survive the spike strip, bail at the roadblock, hide in the swamp, then follow the arrow to the swamp buggy.

**Side jobs:** a taxi, police cruiser and fire truck are parked at Mangrove Cove. Get in one (any cruiser or dispatched cab also works) and press **Y** for fares, vigilante or fire calls; **Y** again quits.

**Taxi companies:** Mangrove Cove, Pen City and Cayo Vista each have a company marked on the map. Press **E** at its depot to become an associate. Borrow a parked street car or take one from traffic, then **Y** starts your shift. You keep **100%** of fares. After the shift ends, dispatch recovers the borrowed car to that company's depot once you've left it and moved away; its cargo stays aboard. Your contract survives saving; an unfinished shift does not.

**Properties:** each town offers a house, safehouse and two-space garage. Find them on the map, press **E**, then **Enter/Y** to confirm the listed price or **Esc/N** to cancel. Owned homes provide rest/save and a weapon locker (**K**, or the pause menu). At an owned garage, **E** stores your stopped road vehicle; on foot it retrieves the last stored vehicle. Garages protect vehicles from towing and preserve their cargo, condition and custom weapons. Deeds and stored vehicles survive saving.

**Map:** **M** opens a terrain-and-coastline GPS map. Zoom with the mouse wheel or **+/-**, pan by dragging or with **WASD**, and press **0** for the whole island. Shop, phone and fuel markers appear when zoomed in, searching or viewing Services. **Tab** cycles icon categories; **/** or the search field starts a case-insensitive name search. **Enter** finishes typing, **Up/Down** selects a result, and **Enter** again sets its waypoint without engaging autopilot. Click a result or icon to select it; **C** clears the search. Click an unmarked road to use the existing driving autopilot. Nearby markers are decluttered; all matching locations remain in the results list.

**Friends:** each town has one, marked under **Friends** on the map; **E** talks. Bring Duke (Mangrove Cove) a car and he then buys your cars. Take Rosa's (Pen City) envelope to Lou (Cayo Vista) for a paid-for phone. Win any mud event to earn Lou's half-price race entries. Friendships only end if someone betrays the other: hurt a friend and it is over for good, and Rosa cuts your phone.

**Stock market:** one market. Trade at the Pen City exchange with **E**, or press **P** anywhere with a phone. In the market, **Up/Down** picks a company, **B**/**V** buys/sells 10 shares. A phone can be bought there with **O** ($3,000), gifted, or found in a stolen car, in which case it is eventually cut off.

**Mud racing:** at the mud track, **B** picks Mud Run, Bog Sprint, Swamp Enduro or Mud Duel and **T** starts (or forfeits).

**Helicopters:** police aircraft pursue during the opening and at high wanted levels, using sight and a searchlight rather than automatic gunfire. The swamp hiding place's canopy conceals you from the air. Flyable helicopters are marked near Pen City and the southern military base: **F** boards, **W/S** accelerates/reverses, **A/D** turns. Stop over clear dry ground and **F** lands/exits. Flight currently has no altitude or fuel simulation.

**Airports and editor vehicles:** newly generated reference maps have Pen City International, a small Mangrove airstrip and a Keys airfield sharing the drag strip. Each has a helipad, a helicopter and a small plane. Aircraft use the same simplified flight controls above; planes do not yet simulate takeoff, altitude or runway requirements. The builder's Vehicles tab includes placeable aircraft and 118 existing city vehicle sprites; use the **CITY VEHICLE** inspector to choose a model and rotate it. Saved maps are not regenerated: add runways, helipads and aircraft yourself on those maps. See the [World Builder guide](docs/WORLD-BUILDER.md).

**Driving and mud:** vehicles build speed through gears and grip differently on pavement, gravel, dirt, grass and mud. Hold **Space** while steering a car to drift, and release it to regain grip; **S** brakes or reverses. **F** bails out even while moving; at high speed it costs a little health and the vehicle rolls on by itself. In mud you can bog down and leave ruts: rock between forward and reverse to get out.

**Buildings:** town buildings and businesses use varied overhead art from Millennium Bug Studios' CC0 Top Down City pack. Adjoining building tiles form one roof, while each tile remains editable and solid. Newly generated maps set buildings back from roads, add sidewalks along some town streets and include some larger Pen City buildings; existing saved maps keep their layouts and receive the new artwork without moving anything. See `licenses/top-down-city-cc0.txt`.

The reference-based map opens centered on the peninsula. Select and reshape its reconstructed road paths, remove individual building cells and vegetation, paint terrain, or add new objects. Terrain colors and details are generated rather than copied from the supplied image; ground details and overview labels are not individual objects. The classic base retains the original terrain at 7.125 times the original distances. Both use a 237,120 by 525,312 world-unit canvas (7,410 by 16,416 editor cells). Vehicles, traffic and the opening chapter appear only in playtest.

Use **+ / -** or the wheel to zoom, **WASD** to pan, **M** for the overview and **K** for Cayo Vista. Click **SET START**, then click open land or road and choose **PLAYTEST**. **F12** returns to editing. **G** switches map bases; **S** saves the active base’s independent editor layer. Earlier release notes and campaign controls below describe older builds.

Choose a department across the top or search with **/**. **Buildings** has floors, walls and openings; **Interiors** has furniture. Click a thumbnail, choose a finish and rotation on the right, then place it. Click **+** on a card to keep it in **Favorites** for this session. See [Rooms and decoration](docs/WORLD-BUILDER.md#rooms-and-decoration).

**7** draws curves, **8** draws rings and **9** copies whole blocks. Use **Tab** for planning overlays. **Y** develops eligible painted zones only when requested. Press **T** to set a start position, then **V** to playtest. **F** crosses doors or enters and exits vehicles. **E** talks to pedestrians or uses a blue phone booth. See the [city tools guide](docs/WORLD-BUILDER.md#city-tools) for roads, bus routes, connected utilities and simulation speed.

## Editor and driving playtest

To draw your own islands, open **Terrain → Wipe Map** and confirm. Outline a shore with the **Land** pencil, choose **Grass → Bucket Fill**, then click inside. **U** undoes the fill or wipe. Roads and trees have separate **Roads** and **Nature** tabs. Terrain colors save as a compact image alongside placed objects, so painting the whole map no longer uses up space for buildings. See the [builder guide](docs/WORLD-BUILDER.md) for controls and sharing a local project.

Driving uses tire slip and axle load inspired by the MIT-licensed `spacejack/carphysics2d` project, tuned for steadier rear grip at speed; car spacing uses Box2D's segment-distance code. These are not a complete rigid-body collision simulation. Source versions and licenses are in `vendor/`.

The editor uses Clipper2 for polygon geometry. An optional Tracy build helps profile performance; see [engine notes](docs/ENGINE.md).

## v0.0.12 • One Island

Peninsula County now begins on one connected north-south island. Cypress, Grand Palm, the port, Pen City and the Everglades gateway share a continuous landmass; remote Keys remain off-coast. The shoreline has a changing profile, bridge routes retain their waterways, and docks sit on usable shores. Pine flatwoods, sawgrass marsh, mangrove coast, Keys scrub and pale beaches now have distinct ground palettes and vegetation. Existing starting locations and story destinations remain in place.

The map change keeps the `sunshine10.pv` save format. Existing saves and editor layers remain usable.

## v0.0.13 • Cypress Crossing

Pen City now has an expanded urban core with a broad, dense block grid, civic buildings, casino, paper, hotels, markets, theatre and port services. Cypress Crossing is a lower-density rural town about 45% of the core's land footprint, with feed and tire shops, a flea market, bar, fish camp, livestock exchange, trailer courts, church, motel and swamp-buggy club. Its residents, working pickups, 4x4s, wagons and van give the inland route a different pace from the city and Keys.

The Keys route now reaches a larger, inhabited **Key West** district with its own street grid, businesses, residents, fuel and dock. The freight story can end there: take the ledger to the Key West union instead of selling it to Casa Luna or exposing the county boss to the Gazette. Key West is a destination and story choice, not just the last label on the map.

Bring a car to Cypress Crossing and press **T** at the marked start for the optional Cypress Derby. It uses the town roads, checkpoints and payout system without replacing the original County Run. Marker-free traffic events now include lowrider cocaine runs, stolen farm goods and bootleg liquor; each load stays tied to its vehicle through the pursuit and must be fenced before taking a different load. This build uses a fresh `sunshine13.pv` save so the earlier save is left untouched. The world-builder layer is likewise kept in its new matching slot.

## v0.0.11 • Builder's Yard

Press **F12** during ordinary play to open the expanded world builder. The game remains visible beneath a three-panel workspace: catalogue on the left, live world in the centre and tools, layers and selection details on the right.

Use **1–6** for Paint, Select, Line, Box, Polygon and Eraser. Right-drag pans the map. Select **Eraser** and left-click or drag to remove placements. A drag, line, box or polygon is one undoable stroke. With Select active, click an object and use the arrow keys to nudge it by one 32-unit cell, **D** to duplicate it and **X** to delete it. **U/R** undo and redo. **/** searches the catalogue and **P** samples an existing object.

Ground, Nature, Props and Services can be hidden independently with **L** to choose a layer and **H** to show or hide it. Hidden layers are locked against selection and erasing. **A** restores all layers. Functional services retain editable operator and fuel-price properties through **O** and **−/=**.

Press **S** to save without closing. **V** drops straight into the draft for a live playtest; press **F12** to return to the same selection and undo history. **Enter** saves and leaves, while **Esc** discards changes made since the last save. **E** exports a human-readable copy to `~/Documents/ProjectVice/Peninsula-City.pvmap`; **B** imports a map from that path.

See the [world-builder field guide](docs/WORLD-BUILDER.md) for the complete controls and safe workflow.

## v0.0.10 • Street Stories

The first **ambient opportunity** is now live. There is no mission marker and no call telling you to participate. A distinctive Manta lowrider can enter ordinary traffic carrying a hidden load of cocaine. Leave it alone and its errand continues without you.

Try to jack the carrier and the occupants can bolt. The passenger fires from the moving car while the driver tries to escape. Gunfire can reach the occupants as well as damage the vehicle; killing the driver leaves the car rolling until it loses momentum or hits something. Once the carrier is stopped, get behind it on foot and press **F** when **SEARCH BOOT** appears. The cocaine stays with that exact vehicle through the confrontation and save state.

Taking the packs does **not** immediately turn them into cash. Carry them to the chop yard on foot and press **F** to fence them. The ordinary rate is **$85 per pack**; Kit's Blue Room contact raises that to **$105 per pack**. Street Stories uses its own random stream so spawning an ambient event does not change unrelated traffic decisions.

This build starts a fresh `sunshine10.pv` save. The system is deliberately small for its first playable family: one carrier type now, with more smugglers, burglars, couriers, suspicious meetings and contextual vehicle cargo planned on the same foundation.

## v0.0.9 • Mud & Steel

The Everglades now has **persistent deformable ground**. Soft surfaces have their own grip, rain makes them nastier, repeated passes cut ruts, and dug or piled earth changes what vehicles can cross. Two working machines are parked in the Glades: a **Terrapin dozer** and **Gator excavator**. Enter with E. In the dozer, F or left-click lowers the blade; drive to cut and collect spoil, then right-click to dump it. In the excavator, stop and use F or left-click to dig toward the mouse, then right-click to dump the bucket. The altered ground is stored in the save.

This is the first terrain pass, not a claim of SnowRunner-level soil simulation yet. It gives us the important bones: surface type, rain, compaction, loose material, rut depth, excavation, fill and persistent consequences.

## v0.0.8 • Gone by Morning

**K → L** opens the Gazette. Page with A/D, press 1–7 to pin a real listing and buy at the vehicle with K → 1. Prices reflect mileage. Take a registered non-starter vehicle to a dealer and press **K → S** to sell. The collector request changes every three minutes. Sold plates retire. Nine new variants and two-way highway traffic join the fleet. This preview revises the fresh map slot layout.

## v0.0.7 • Sunshine State

Fresh map and save format. **M → E** pins the Everglades boat ramp. **M → S** pins Lands End. Travel south from Port Lucero on the road at x 8640. Turn east into Peninsula City, then take the coastal highway through the Upper Keys and Marathon Sound. Follow the cream roads on the atlas. The gold pin shows a bearing. Four additional docks, five service stops and four more helipads cover the south. The northern neighbourhoods remain playable. Old saves and world layers are ignored.

## v0.0.6 • The Architect

Keep `county.map`, `county-classic.map` and `assets/reference-layout.bmp` alongside the executable. In the builder, press **G** to switch between the reference map and the classic county; editor changes are stored separately as `terrain.editable.world` and `terrain.classic.world`. Earlier `terrain.image.world` and `terrain.reference.world` files are left untouched. The first run copies a legacy `terrain.world` to the classic slot when no classic layer exists. **/** filters the catalogue, Enter finishes typing and **P** samples a placed item. **O** cycles the fuel operator and **− / =** set fuel units per dollar. Repaint to apply. Place working fuel pumps or $10 first-aid points, then Enter to save.

## v0.0.5 • Spare Keys

**Got a car you want to keep?** Slow to a stop, lose any heat and press **U → G**. Both partners have a free apartment and eight garage spaces each from the first minute. Stolen vehicles can be stored before registration. **U → H** pins home. Walk up to the marked parking bay, press **U**, then **1–8** to bring out the exact vehicle. Use **F5** to save your run.

- **K** opens the Motor Exchange for purchases, sales, registration, contacts and flights.
- **P → 4** checks on your partner. **J** joins a lookout invitation while it is on screen. **N** passes. No relationship upkeep.
- **O** previews a nightlife visit at Palm Court or the Blue Room. Spending is opt-in.
- **F12** opens the world builder. Edit a separate layer with 15 brushes, selection, line and box tools, layers, export and live playtesting.

See [Spare Keys](docs/SPARE-KEYS.md) for the garage rules, three aircraft, pressure loss, police recognition, partner activities, map tools and current limitations.

### Plain Clothes

It's 1976. Ray just got out of prison. A new game opens outside a department store where a guard has hold of Kit, a shoplifter. Talk him down or make him let go (**F**, or your weapon), then drive with her to Lucero Gas for your first job together. A passing cop turns it into a shootout: grab any car (or the empty cruiser), follow the pink GPS route to the Everglades, ditch it and lie low.

* Kit follows and shoots. **I** toggles her fire. In a car, **Tab** swaps seats so she drives and Ray shoots, or back.
* Play passive, street or psycho. Nothing is penalised; each path earns perks, and mixing them earns a bonus.
* Cops and clerks can die. Phone **9** opens *The Pen Daily*, which reports what you did.
* Drag the full map with the left mouse; click drops a pin with a road route.

**Walk over money to collect it. Press F to take the named weapon.** Taking cash leaves the weapon where it fell. Cars, bikes and boats collect neither.

For a first outing, walk one block west of Last Frame to **Mercer Jewels**, marked **J**. Enter from the south. The left case triggers a silent alarm. Try the back-room door, watch the search and decide who gets the bag. The [field guide](docs/UNDERCOVER.md) covers the police, hiding, the car boot, health and the two buyers.

**Esc, N, Enter** starts the story (existing saves keep playing where they were). **Esc, N, S** starts Sandbox with all equipment. The game uses one save slot and saves on exit. Back up a run you want to keep before starting another.

### The Road South

Ray and Kit can drive from Cypress County to Port Lucero through Spoonbill Key, or take the eastern route across Grand Palm and Nettle Key. The region has 10 road spans, 12 docks and 15 gas stations. Radio Cay and Shell Bank can only be reached by water. This release includes the earlier mouse-aim playtest and an expanded 44-slot equipment list.

### First trip south

* **Try the nearest pump.** From Ray's starting spot, press **E** for the blue Marlin and **H** for a gas waypoint. Drive east a block to Gulf Star on the right. Stop next to the pumps and press **F** for gas or **B** for repairs. Every car has a separate tank. Each $1 buys up to five points of fuel. An empty tank cuts the throttle. **H** then delivers a reserve for up to $12, even if you're broke.
* **Hold up a station.** Walk up to the clerk with a gun equipped and press **F**. Stay close for three seconds while the alarm sounds. Press **F** again or move away to cancel. Some clerks shoot back. A successful robbery pays $65–$210 and the register stays empty for three minutes. Pumps keep working.
* **Watch the street.** Most people scatter when shots start. Some fight back with their fists or a handgun. A few will warn you off their turf and start shooting if you stay. Cars and walls can shield you. On foot, walk over a green bundle for cash. Use **F** to take the nearest dropped weapon and a spare magazine. Drops last 45 seconds.
* **Explore.** Press **M**, use the mouse wheel to zoom around your position, click to drop a pin or right-click to clear it. Gold G marks gas, blue D a dock, T the start of the County Run. Your driving minimap shows the direction of the active target. Bearings point straight to the target. Check the bridges on the full map before setting off.
* **Take to the water.** Walk to a blue dock. Press **E** to board a moored boat. Use WASD and brake with Space. Press **E** by another dock to go ashore. Press **F** at a wreck for salvage or at a dock on foot for the ferry. Storms temporarily delay ferries, slow boats and increase stopping distance on the road.
* **Find the missing freight.** Press **P**, then **5**. Investigate on foot with **F**. Follow the manifest from Tank Farm to Nettle Key, take a boat east to Radio Cay and choose what to do with the evidence in Port Lucero. The two protagonists share this case. Use the phone again to repeat the clue.
* **Race the clock.** Press **T** in a car to mark the start in Cypress County. Press **T** there to start a five-checkpoint run to Port Lucero. Beat 105 seconds for $350. Press **T** during the run to cancel.

### Get the game on Linux

For the first checkout, use an empty project folder and an SSH key registered with GitHub.

```bash
git clone --branch main --single-branch git@github.com:dereksparks1982/projectvice.git "$HOME/DKLab/Projects/Project Vice"
```

To get later updates from the same checkout, use `git -C "$HOME/DKLab/Projects/Project Vice" pull --ff-only origin main`. If you have local changes, review them before updating.

To play, run this separately.

```bash
cd "$HOME/DKLab/Projects/Project Vice" && ./ProjectVice
```

Keep `lib/`, `county.map`, `county-classic.map`, `voices.pvs`, `title.wav`, `city.wav`, `country.wav`, `swamp.wav` and `island.wav` alongside the executable. The game runs offline after cloning. Target: x86-64 desktop Linux with glibc 2.38 or later and standard desktop audio, window and input libraries. The executable includes the C++ runtime. SDL2 and libsamplerate ship alongside it. The game can run silently if an audio device is unavailable.

### First night

Ray starts at Bayfront by a blue Marlin. Press **E** to enter. Press **F** to offer a lift while the man in blue is still there, then hold **W** east and follow the yellow truck. Or just watch. If you miss it, use Esc, N, Enter to start over. An unattended encounter resolves on its own.

**Tab** switches to Kit at East Quay. Both people have separate wallets, locations, jobs, friendships and heat in one city. The inactive character can walk a five-stop local routine, earn wages and invite you to scout a location. Someone left parked stays in the car. Use the brick phone's fourth key to check on them.

**Try a trip** from Bayfront to East Quay. P then 1 accepts a delivery. Follow the main east-west road across both bridges. The yellow readout is a compass and approximate straight-line distance. A curb-side fare appears at a random stop. Check the map for the location, then approach in an available car and press F. Listen for a different kind of call on Pearl Key.

**Bowling** is on foot near the north curb at the Last Frame sign opposite Bait & Ice. F opens the lane when the bowling prompt appears. G is a shortcut if a pedestrian is in the way. Press Space to time the throw and Space to leave. Three completed visits, including losses, unlock Jo's free ride on that character's phone. Outings are optional. No friendship penalties for staying away.

### Try combat

Sandbox unlocks all 44 slots for testing. The count includes fists, nine melee weapons, pistols, automatics, shotguns, rifles, heavy weapons, throwables, charges and four tools. Each character keeps their own selection, ammunition, health and armour. The two bars under the name show health in red and armour in blue.

Aim at a parked car and move sideways. The character keeps facing your cursor. Scroll to cycle or press **Q**, click a group, then click an item. The centre of the wheel tells you what right-click does. Try a tap to kick or hold to block with fists, a heavy swing with the bat, a pistol bash, both barrels with the double-barrel, steady aim with automatics that support it, scope toggle with a sniper rifle, a short toss with a grenade or detonation with a remote charge. Left-click fires once with a pistol. Hold it for automatic fire. Reload with R. You can shoot from a car with most firearms.

A civilian who sees a crime can report it by phone. A passing officer can act immediately. At **1–3 stars**, stop when police request surrender and press **F** to accept; the prompt takes priority over pickups and vehicle interaction. Surrender is unavailable above three stars. High-wanted/SWAT response does not automatically mean lethal fire: unarmed suspects can be arrested, while armed threats can provoke gunfire. Officers can lose you behind buildings and doors. Arrest returns your money and weapons. A clinic revival costs $20–$80, capped at the cash in your pocket. Either outcome forfeits the jewel bag.

**H** toggles headlights while driving and a flashlight on foot. **G** throws a carried grenade without changing the selected weapon; grenades must be bought or picked up, and throws are on foot. Gun stores sell grenades, which use throwable storage rather than one of the two firearm slots. Grenades have a fuse and an area blast; people killed by them remain for medical recovery.

In the classic campaign, ordinary interactions remain on **F**; roadside help is **P**, then **0**, now that H controls lights.

Use **F** at a gold dollar sign for supplies, then **4** to buy weapons. At the back of your own car, press **L** to stow or retrieve them. Use **F** at a red cross for treatment.

### Controls

| Key | Action |
| --- | --- |
| WASD or arrows | Walk. In a vehicle use W/S for throttle and reverse, A/D to turn. |
| Mouse | Aim independently of walking or steering |
| Wheel / Q | Cycle slots / open loadout. Select a group and item, or scroll then Q to equip. Esc cancels. |
| Left / right click | Punch, shoot or use / secondary action shown in loadout |
| R | Reload equipped weapon |
| Shift / Space | Run / dodge on foot. Space brakes in a vehicle. |
| E | Enter a car, ride a motorbike or board a boat. Slow down before getting out. Witnesses may report theft. |
| F | Take the nearest dropped weapon on foot, talk, shop, get treatment, open a door or perform the displayed action |
| L / C | Manage weapons / change clothes behind your own car |
| X / 1–5 | Surrender at one or two stars / face-to-face stop options when shown |
| Z / J | Toggle focus for driving or shooting / toggle rage |
| G | Original shortcut for encounters, bowling or phone |
| Tab | Switch protagonists; in a car with Kit, swap seats |
| I | Kit holds or opens fire |
| P, then 1–5 | Delivery, Jo, map, other character, missing freight |
| P, then 9 | The Pen Daily newspaper and your reputation |
| Left drag / click on the full map | Move the map / drop a GPS pin |
| P, then 6 / 7 / 8 | Recover personal car / deposit / withdraw up to $100 |
| H / B / T | Nearest gas or emergency reserve / repair at a pump for $35 / County Run |
| M / Esc | Map / pause, close panel or resume |
| U / K / O | Apartment and garage / vehicle desk / optional visit |
| F12 | Open the world builder; during a builder playtest, return to the same draft |
| F / left-click / right-click in machinery | Operate blade or bucket / dump spoil |
| F5 / F9 | Save / reload the single slot |
| F10 | Toggle the film color grade and grain for this session |
| F11 / V / Y | Fullscreen / all sound / voices. Captions remain available. |
| Esc, R | Return the active character home on foot if stuck |
| Esc, N, Enter or S | Start a fresh story or Sandbox game. The next save replaces the slot. |
| Esc, Q | Save and quit. Closing the window also saves. |

### Saving

This build uses `$XDG_DATA_HOME/projectvice/sunshine13.pv` or `~/.local/share/projectvice/sunshine13.pv`. The editor uses a sibling file with the extension `.world`. Earlier slots stay untouched and are never imported. F5 saves and F9 reloads. Closing the game saves. A new game replaces the current run on the next save.

### Playtest limits

Traffic follows a lane network and may queue behind an obstruction. The tow truck, Jo and other named characters are still scripted. Street pedestrians and clerks use the combat and loot systems. Police use simplified routes and can overlap other traffic. All six levels currently use road units. Outfits change appearance. Badge exposure is recorded for later story use. Speech covers selected lines. Ferries transfer you between docks immediately. Boats have simple handling and no damage or fuel model yet. The air station is scenery with passing aircraft. Missing Freight is a short investigation with two endings. More interiors, a campaign, full air traffic, expanded radio stations and multiplayer are still future work.

### Developer checks

The prebuilt program does not require a compiler. To rebuild, use a Linux x86-64 C++20 development environment with GCC, standard headers and static libstdc++/libgcc available. Run `sh build.sh`, then `./ProjectVice --test` and `./ProjectVice --smoke`. Smoke mode selects dummy video and audio, simulates 120 frames and does not touch the playtest save. To render sample PPM frames, run `--screens` from a disposable working directory. Graphics and effects are procedural. English speech is pre-rendered. To regenerate the bank after changing `src/lines.inc`, use `node tools/voices.mjs` with FFmpeg built with Flite support, then rebuild. Neither tool is needed to play. SDL2 is the platform interface only. See licenses for bundled notices.

## Design and roadmap

| Document | What it covers |
| --- | --- |
| [Plain Clothes field guide](docs/UNDERCOVER.md) | Controls, pickups, police and the Mercer job |
| [County design book](docs/COUNTY.md) | Future turf, the two leads, dates and 25 encounter ideas |
| [Development roadmap](ROADMAP.md) | Priorities, first playable district, milestones and acceptance tests |
| [Pen City and the island chain](docs/PEN-CITY.md) | Crime, vehicles, city life, the long drive south and the sea beyond it |
| [Encounters and relationships](docs/ENCOUNTERS.md) | A complete example, branching outcomes, friendships, dates and earned favors |
| [Custom native engine](docs/ENGINE.md) | Proposed C++20 architecture, code-drawn art, simulation, persistence and research references |

### The long-term idea

A car gets towed from the bowling alley. A man in rental shoes gives chase. The clerk wants the shoes back. You can help, follow the truck, steal it, or finish your game. By the time you come outside, something has happened either way.

That's the test for Pen City. Can you spend a whole evening wandering around, ignore the story missions and still come away with a story?
