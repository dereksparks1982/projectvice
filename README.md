# Race and Chase 9

**Race and Chase 9** is an original, straight-down crime sandbox moving to a **1980s** setting in fictional Peninsula County, inspired by the Florida Keys. Existing world and story content has not yet been converted to the new era; older release notes describe earlier settings.

## License

This project is proprietary. See the [LICENSE](LICENSE) file for full terms.

**Personal non-commercial use only** (playing and testing the game).  
Commercial use, resale, redistribution for profit, and repackaging are **not allowed**.  
The author retains all rights and may sell or commercially distribute the software in the future.

Third-party assets and libraries have their own licenses; see the `licenses/` directory.

---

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

Press **F12** during ordinary play to open the expanded world builder. The game r
