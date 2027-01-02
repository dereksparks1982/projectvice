# Businesses, public phones, weapons and refuge

- The city-vehicle inspector has a visual, paged browser for all 118 sprites, including selection and undo for placed vehicles.
- City vehicles placed in the editor retain the traffic catalogue's pickup or van classification and color when playtested.
- The driving camera realigns as the road bends; manual quarter-turns remain fixed until C restores road alignment. Vehicle selection now previews the chosen sprite.
- The editor draws simplified road geometry at overview zoom and avoids rebuilding roads for ordinary decoration edits. Four backwards pickup sprites now face their direction of travel.
- New reference maps include Pen City International, the Mangrove airstrip and a Keys airfield sharing the drag strip, with editable helipads, helicopters, planes and runway markings. Existing saved maps remain unchanged.
- The Vehicles catalogue exposes all 118 existing city sprites as placeable cars, plus helicopters and small planes. Plane handling is currently simplified and does not simulate takeoff or altitude.
- Town buildings and businesses use varied CC0 overhead art; new maps set buildings back from roads, add some sidewalks and include larger Pen City buildings. Saved layouts and building collisions stay unchanged.
- The opening chase uses one shared pistol magazine, with slower shots from Kit. Bail early for an easier escape; spikes stop the Camaro and a late escape brings faster pursuing officers.
- The swamp hideout has new procedural marsh details and trees; Ray and Kit leave the money behind.
- The standard and heavy pistols and opening-chase handgun use the selected 9mm recording.
- Opening-chase police cars accelerate and steer smoothly instead of snapping toward Ray.
- Changed the police siren to the selected Whelen wail and yelp recordings.
- Added varied civilian cars, pickups and vans from the Seveneves.ai vehicle pack to traffic and chop-shop jobs, while preserving older saved cars.
- Press F to bail out of a moving car or bike. Bailing at high speed hurts Ray a little, and the driverless vehicle rolls to a stop.
- Replaced the synthetic police siren with real wail and yelp recordings.
- Hold Space while steering a car to drift, with tire smoke and grip returning after release.
- Traffic can hit Ray on foot. Serious impacts can knock him out or kill him; recovery at the nearest hospital costs up to $100 or $500 respectively, without debt.
- The prologue now ends inside the safe house with Ray's old friend offering shelter; free roam begins afterward. Prologue failure rewinds without hospital fees, and no police are waiting at the safe house.
- The friend repaints and replates the buggy, and offers repeatable chop-shop vehicle theft jobs. Five CC0 car models come in five colors.
- Stolen cars usually tune a random radio station; the Camaro remembers its own station.
- Added engine sounds for nearby traffic and the player's car, plus distance-based sirens for active police cars.
- Traffic no longer guarantees braking for Ray: some drivers yield, others keep going. Vehicle impacts knock Kit down briefly before she resumes following.
- Town buildings are now several tiles across, much bigger than cars.
- Knocked down or killed people drop cash (walk over it) and any weapon they carried.
- Some traffic drivers stop for pedestrians instead of running them over.
- The radio only plays in a vehicle and cuts out when you get out.
- Carjacking drags the driver out, and Kit drags out a passenger; they get up and run.
- Cars no longer drive through each other to clear jams; a hopelessly stuck driver leaves the road.
- Radio stations broadcast from game launch, so tuning in joins them mid-song. The station banner fades after a few seconds.
- The "M MAP" hint is no longer cut off.
- The camera no longer turns at corners or zooms; it only levels the road when you start driving.
- Ray and Kit's heads no longer show through car roofs; only open-topped vehicles show them.
- Far fewer pay phones: they are now spread well apart.
- Three friends with favours, perks and permanent betrayal.
- One stock market, traded at the Pen City exchange or by phone (bought, gifted, or stolen and later cut off).
- Four mud racing events (**B** to pick).
- Fixed **T** not starting races in street play.
- Purchasable houses, safehouses and two-space garages in all three towns, with deed confirmation, rest/save, individual weapon lockers and persistent vehicle/cargo storage.
- GPS map zoom and drag/WASD panning, with cached terrain and markers so it no longer stutters.
- Terrain/coastline full GPS map with category filters, case-insensitive icon search, keyboard/click result selection and decluttered markers; the mud run is no longer labeled as an oval.
- Taxi-company associate contracts in Mangrove Cove, Pen City and Cayo Vista: keep every fare, borrow street cars, and dispatch recovers them with cargo after the shift.
- Police helicopters in the opening and high-wanted response, plus two flyable parked helicopters. Swamp canopy still allows escape.

- Opening chase: Kit drives until Ray's missed shots make her swap seats; spike strip, road-only driving and an arrow to the swamp buggy.
- Taxi, vigilante and fire jobs (**Y**), with vehicles parked at Mangrove Cove.
- New driving feel: gears, momentum, sliding and separate grip for pavement, gravel, dirt, grass and mud, with bogging and ruts.
- A fourth race, the Glades Mud Run, against AI in the swamp.
- Three playable race tracks, marked on the GPS map: a dirt figure-8 near Mangrove Cove, a paved oval near Pen City and a drag strip at a closed military base past Cayo Vista. Press **T** at a start line with a car to pay the entry fee and race; T again forfeits.
- Ground beneath map names now has buildings, every road connects to the network, and jammed drivers eventually squeeze through.
- The default music now plays only occasionally; the radio still replaces it.
- H toggles headlights/flashlight, G throws carried grenades, F accepts police surrender requests at 1–3 stars, and high-wanted/SWAT response can arrest unarmed suspects rather than automatically using lethal force.

- Local custom radio from nested station folders in `~/Music/Radio Stations`: WAV/MP3/FLAC playback, station-folder-name-only display, Left/Right tuning, Up/Down volume, R on/off and persistent preferences.

- Red/blue BUSTED arrest and flashback, solid roadblock with two-way civilian queues, and parked cruisers after officers dismount.
- Bodies remain until morgue recovery; injured pedestrians get ambulances. Recovery state survives saving and loading.
- Bottom-left north-up minimap with objective, bearing, distance, route and police markers; click it for the full GPS map.

- Multi-cell businesses suited to each region, with gun stores and gunsmiths.
- Town pedestrians instead of interstate crowds; rare wealthy mobile callers and public-phone routes for other witnesses.
- Named weapon drops, F pickup, J drop, limited carried loadouts and clickable Tab/middle-mouse weapon wheels.
- Persistent vehicle cargo, safe-house and shop lockers, and paid custom gun finishes and parts without edition or chapter locks.
- Camaro cargo survives impound; saves retain ammunition, custom weapons, lockers and in-progress phone calls.
- Ray's safe house, an opening swamp buggy and a boardable southern airboat.

# Tidy towns and the Mangrove Cove fishing village

- Buildings line both sides of town streets and dirt back roads.
- Mangrove Cove reaches the cove with village streets, fishing piers, moored boats and fishermen.
- Streets stop at the shore, and the highway now ends at Mangrove Cove.

# 1980s look, towing and saved games

- Flashing **INSERT COIN** title screen and a new tagline.
- Neon HUD, 80s car colours, pink sunsets, purple nights and a round red arcade crosshair.
- Day and night last six real hours each.
- Wrecked or abandoned cars are towed to yards in Mangrove Cove, Pen City and Cayo Vista; unclaimed cars are crushed after 24 game hours.
- Autosave, three save slots and a pause menu.

# Chase gunplay and driving feel

- The camera follows the road so it stays level while driving.
- Cars collide with traffic, parked cars, cruisers and the roadblock.
- A visible crosshair; left-click shoots at that spot, even while driving.
- Kit shoots back at chasing cops; cruisers can be wrecked and backup arrives.
- Flashing arrows at the start and roadblock; driving the wrong way rewinds the chase.

# Opening chase, living city and bigger map

- Playtest opens with Kit in the blue Camaro: roadblock, swamp hideout, Mangrove Cove and police impound.
- Added road traffic, driving autopilot and witnesses who remember only the clothes or vehicle they saw.
- Enlarged the reference map sixfold per side, trimmed the ocean and added seven water/terrain types.
- Renamed Cypress Creek to Mangrove Cove on the reference map.
- The reference base now saves to `terrain.large.world`; previous edits are not migrated.

# Reference peninsula map

- Generate original terrain from the reference layout and reconstruct the main roads, many town roofs and vegetation as editable elements.
- Preserve the earlier image-only editor layer separately from the editable reconstruction.
- Made the editable reference-inspired peninsula the default, with Cypress Creek, Pen City, the Everglades, Cayo Vista, inland lakes, I-75 and I-95.
- Preserved the previous county as an editor-selectable classic base; each base has an independent working layer.
- Fitted the reference map to the full atlas overview and retained the classic county’s existing overview behavior.

# Town layouts

- Retain the original coast and highway. Add distinct street networks for Pen City, Cypress Crossing and Parrot Cove, including farm tracks, freight access and an island loop.
- Use the new streets for navigation, traffic, terrain, the atlas and the driving minimap.

# Visual effects

- Add a subtle day/night film color grade and grain, with F10 to toggle it for the current session.

# Vehicle controls

- Restore keyboard driving and the original left/right mouse vehicle actions, including machinery controls.

# Plain Clothes opening

- New story start: Ray, just out of prison, helps Kit escape a store guard; their first gas-station job turns into a shootout and a run to the Everglades.
- Kit follows, shoots (**I** toggles) and can drive while Ray shoots (**Tab**).
- GPS road routes on the minimap and full map; drag the map with the left mouse.
- Passive, street and psycho play earn perks with no penalty. Ray no longer carries a badge.
- The Pen Daily newspaper (phone **9**) reports your actions.
- Saves from before this build still load.

# Editor and driving playtest

- Add pointer-directed driving: hold right mouse in a vehicle, with speed controlled by pointer distance; left mouse brakes and the side buttons use primary and secondary actions.
- Add four pre-generated city and town layouts based on citygen, with editable roads, solid building footprints, collision and reversible editor placement.
- Add a confirmed, undoable whole-map wipe (**0**) that removes all built-in content, with a blank-world playtest and numbered backups of the previous world layer. World layers now save as PEN6; PEN1–PEN5 still load.
- Allow built-in vegetation and land to be erased in the editor; persist vegetation masks in PEN5 while retaining PEN1–PEN4 compatibility. Individual built-in roads and buildings cannot be erased.
- Use Clipper2 integer geometry for editor polygon fills, preserving the existing boundary rule.
- Add an optional localhost-only Tracy profiling build for frame, simulation, voice, drawing and presentation timing.
- Reduce high-speed steering bite and bias tire grip toward the rear for more predictable cornering; handbrake still loosens rear grip.
- Add a translucent, user-supplied BMP reference for tracing terrain without changing the playable world.
- Add editable, driveable roads and bridges with police pathfinding and map persistence; civilian traffic route authoring remains planned.
- Add shoreline land/water brushes, polygon fill, zoom, Key West guide, stroke undo and collision warnings. Save and export terrain alongside decoration using PEN3 while retaining older map support.
- Use Box2D segment distance for vehicle overlap and a tire slip and axle-load model adapted from carphysics2d. Permit movement out of overlap without allowing deeper penetration.
- Add map import and a local source and executable export script.
- Remove the partner trust score and meter; contact benefits remain separate.

# v0.0.13 — Cypress Crossing

- Built a distinct rural town into the peninsula's inland route, with 20 named local businesses, gathering places and trailer courts.
- Added a small resident population with rural clothing colors and a reliable mix of pickups, 4x4s, wagons and vans.
- Added the optional Cypress Derby, a second five-checkpoint road event with its own start, navigation and completion.
- Expanded marker-free traffic stories to three cargo runs: cocaine, stolen farm goods and bootleg liquor.
- Expanded the southbound road to Key West, adding an inhabited island district, fuel, dock and a third Missing Freight ending through the local union.
- Made the city-to-town trip deliberate and kept the town at under half the urban core's mapped footprint.
- Recorded the original-art, morally gray tone and open-relationship rules without a relationship meter or forced family arc.
- Added rural-region and vehicle-spawn regression checks; kept the earlier save and world-builder files by moving this build to `sunshine13`.
- Filled Pen City's empty block interiors without covering roads, and fitted the county map to the taller world.
- Fixed officers snagging on shop corners while leaving Mercer Jewels.

# v0.0.12 — One Island

- Joined the northern districts into one large, continuous island and connected it to the southern gateway while retaining the offshore Keys.
- Reshaped the coast and preserved narrow waterways beneath the existing causeway network.
- Added distinct South Florida ground palettes and pine, cypress, mangrove, palmetto and sawgrass vegetation.
- Relocated the northern docks to navigable shores and kept the ferry links working.
- Kept the existing starting neighbourhoods, service locations, story destinations, save format and editor layers compatible.
- Added regression coverage for island continuity, open-water boundaries, docks, ferries and route continuity.

# v0.0.11 — Builder's Yard

- Rebuilt F12 as a three-panel world-building workspace while keeping the game visible underneath it.
- Added paint, select, straight-line and filled-box tools. A complete line or box is a single undo step.
- Added object selection with grid nudging, duplication, deletion and direct editing of functional owner and fuel-price properties.
- Added Ground, Nature, Props and Services layers. Layers can be hidden and locked independently while editing.
- Added save-without-closing, save-and-exit, discard, and a reversible playtest loop. Press V to test the draft and F12 to return to the same editor session.
- Added human-readable export to `~/Documents/ProjectVice/Peninsula-City.pvmap` for sharing or later import work.
- Preserved the v0.0.10 `sunshine10.pv` game save and PEN2 world-layer format.
- Added deterministic coverage for line strokes, atomic undo/redo, selection, movement, duplication, deletion, layer locking, draft saves and playtest return.
- Verified **1,415 / 1,415 gameplay checks** and a **120-frame SDL smoke test** on Ubuntu 24.04.

# v0.0.10 — Street Stories

- Added the first marker-free ambient opportunity: a Manta lowrider carrier mixed into ordinary traffic.
- Carrier occupants react to a hijack attempt by fleeing; an armed passenger can fire from the moving vehicle.
- Vehicle gunfire can injure the carrier occupants. Killing the driver leaves the vehicle rolling until it stops or collides.
- Added persistent hidden boot cargo. The first carrier holds 3–6 cocaine packs that remain with the exact vehicle until taken or delivered.
- Search a stopped carrier from behind with F. Stolen packs are carried separately from cash and can be fenced later at the chop yard.
- The yard pays $85 per pack, or $105 after earning Kit's Blue Room contact.
- Street Stories now owns an independent random stream so ambient-event selection cannot perturb normal traffic routing.
- Added save validation and deterministic gameplay coverage for spawning, pursuit, return fire, driver loss, boot recovery and fencing.
- Added the fresh `sunshine10.pv` save format.
- Verified **1,404 / 1,404 gameplay checks** and a **120-frame SDL smoke test** on Ubuntu 24.04.

# v0.0.9 — Mud & Steel

- Added persistent sparse terrain deformation with surface type, rut depth, loose earth, compaction and height changes.
- Soft ground now changes vehicle traction. Rain worsens unpaved surfaces and repeated passes can dig deeper ruts.
- Added a working Terrapin dozer and Gator excavator in the Everglades.
- The dozer can lower its blade, cut a dirt path, collect spoil and dump it elsewhere.
- The excavator can dig toward the mouse cursor, carry a limited bucket and place the material elsewhere.
- Deep cuts and large spoil piles affect vehicle passage. Tracked machinery tolerates rougher ground than ordinary cars.
- Terrain changes are stored in the new `sunshine9.pv` save slot. Previous prototype saves remain untouched.

# v0.0.8 — Gone by Morning

**K → L** opens the Gazette. Page with A/D, press 1–7 to pin a real listing and buy at the vehicle with K → 1. Prices reflect mileage. Take a registered non-starter vehicle to a dealer and press **K → S** to sell. The collector request changes every three minutes. Sold plates retire. Nine new variants and two-way highway traffic join the fleet. This preview revises the fresh map slot layout.

# v0.0.7 — Sunshine State

Fresh map and save format. **M → E** pins the Everglades boat ramp. **M → S** pins Lands End. Travel south from Port Lucero on the road at x 8640. Turn east into Peninsula City, then take the coastal highway through the Upper Keys and Marathon Sound. Follow the cream roads on the atlas. The gold pin shows a bearing. Four additional docks, five service stops and four more helipads cover the south. The northern neighbourhoods remain playable. Old saves and world layers are ignored.

# v0.0.6 — The Architect

Keep `county.map` next to the executable. This editable file defines land areas, headlands and bridge bounds. In **F12**, press **/** to filter the catalogue, Enter to finish typing and **P** to sample a placed item. **O** cycles the fuel operator and **− / =** set fuel units per dollar. Repaint to apply. Place working fuel pumps or $10 first-aid points, then Enter to save. The PEN2 layer imports PEN1. Street grids, traffic and building generation still use code.

# v0.0.5 — Spare Keys

- Start with two furnished apartment panels and eight free garage spaces per protagonist. Retrieve the exact stored vehicle, including its ownership, fuel, damage, tyres and outstanding police interest.
- Added a 15-entry road catalogue with five bike types, regional weighting, classified listings, purchases, a tow-yard front, illicit registrations, chop sales and an earned key press.
- Added pressure and leaks per tyre, an on-road pressure display, steering pull, repairs and slower traffic on damaged tyres.
- Added timed plate alerts and police recognition when changing cars or getting out of sight.
- Added two local off-duty routines, optional lookout invitations, persistent trust and two optional nightlife contacts. Unattended activities never charge a wallet.
- Added three arcade aircraft, four built-in pads and an F12 world overlay editor with 13 brushes and GM toggles.
- VICE005 imports VICE001–004. See [the guide](docs/SPARE-KEYS.md) for exact controls and limits.

# v0.0.4 — Plain Clothes

- Walk over dropped cash to pocket it. Press F on foot to take a weapon and a spare magazine. Money and weapons can be collected separately. Vehicles collect neither.
- Start undercover with a pistol, a baton and a blue Marlin. Kit gets a bat and a revolver. Added a dealer, permanent weapon ownership, separate car boot loadouts, four outfits, car recovery, banking and an all-weapons sandbox.
- Added civilian and police motorcycles, mounted mouse aim, focus while shooting or driving, rage and separate adrenaline reserves.
- Replaced instant pursuit with street witnesses, payphones, alarms, 14 patrolling units, individual stops, timed arrests and six levels of pursuit. Officers search around the last confirmed position and can abandon a search. Added surrender, persuasion, bribery and Ray's badge.
- Opened Mercer Jewels. The door, counters and walls affect movement and line of sight. Take the bag to the fence or hand it in as evidence. Added medicine and fallen coconuts.
- Added 41 pre-rendered English lines with captions, distance, stereo positioning and a separate voice toggle. The voice bank ships with the Linux executable.
- VICE004 reads the previous three slot versions, backs up the old slot on first startup and retains its unlocked playtest inventory. See [the guide](docs/UNDERCOVER.md) before starting a new game.

# v0.0.3 — The Road South

- Expanded Cypress County and Grand Palm. Added Tank Farm, Coral Key, Kestrel Naval Air Station, Nettle Key, Spoonbill Key, Port Lucero, Radio Cay and Shell Bank. Two southern routes and ten spans connect the road network.
- Replaced edge wrapping with lane navigation, junction turns and U-turns. Added a zoomable atlas, pins, driving minimap, regional dispatch stops and a timed County Run.
- Added 15 gas stations, a tank per car, distance and speed-based consumption, refuelling, emergency reserve, repairs, hold-ups, alarms, armed clerks and register cooldowns.
- Expanded the cast to 160 street characters including clerks. Armed locals return fire and some initiate fights. Defeated pedestrians drop cash and any handgun they carried.
- Added 12 docks with boats, ferry transfers, storms, five salvage sites, a hidden fort reward and the two endings of Missing Freight.
- Reads VICE001 and VICE002, backs up an older slot on startup and writes VICE003. Verified prior saves, driving routes, station interactions, combat, pickups, navigation, story branches, traffic continuity and SDL input.
- Includes the v0.0.2 workspace playtest described below. This release follows v0.0.1 on GitHub.

# v0.0.2 — Mouse aim and combat
- Aim while walking or driving. Scroll through 43 slots or pick a group and item with Q. Left-click attacks. Right-click actions depend on the equipped item.
- Added separate ammunition, reloading, armour, health, dodges, clinic returns and loadouts for Ray and Kit.
- Added 50 street pedestrians, conversations, reactions, pickups, police return fire, supply counters, vehicle damage, fire and explosions.
- E handles vehicles. F handles conversations and nearby interactions. G retains its original shortcuts.
- Added combat checks and SDL mouse input coverage. Loads the previous save format and writes VICE002 on the next save or exit.

# v0.0.1 — Pen City, 1976
First review candidate. Adds a native custom C++20 renderer, game clock and local simulation. Adds Ray, Kit, switching, private wallets, side work, two towns and a middle island, two narrow road crossings, vehicles, simple police pursuit, delivery and taxi work, Last Frame, bowling, a brick phone, a payphone mystery, day/night color, sounds, a map, pause menu and local saves. The repository's historical roadmap remains a future plan. This candidate targets Linux x86-64 and uses SDL2 only as a platform layer.
