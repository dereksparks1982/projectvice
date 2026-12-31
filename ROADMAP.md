# Project Vice • Development roadmap

[Play v0.0.13](README.md) · [Builder guide](docs/WORLD-BUILDER.md) · [Field guide](docs/UNDERCOVER.md) · [County design book](docs/COUNTY.md) · [World](docs/PEN-CITY.md) · [Relationships](docs/ENCOUNTERS.md) · [Engine](docs/ENGINE.md)

**Peninsula County, 1976.** Two partners with different reasons to lie. A fishing town with a municipal budget that could buy a navy. A southbound highway where every bridge gives you time to reconsider your last decision.

Give the player control immediately. Keep the direct overhead camera and original, readable pixel art: compact cars, dense blocks and streets that stay legible at speed. Aim for a grounded, bleak crime drama with dry humor and morally gray people. Let a quiet afternoon of driving, fishing or bowling be as deliberate a choice as a robbery. Violence is a player choice, not a morality score; police response is based on evidence and witnesses rather than an arbitrary punishment meter. Ray and Kit are ride-or-die partners in an open relationship, with no relationship meter, jealousy timer or required family arc. Keep every character, vehicle, map, sound and interface original.

## What runs today

[Builder's Yard](docs/WORLD-BUILDER.md) is the newest playable system. The next priority is moving geography, roads, reusable buildings and population rules into that workspace while Street Stories expands the persistent simulation. The campaign can wait.

| Area | Playable on main | Remaining work |
| --- | --- | --- |
| Land and sea | Connected north-south peninsula, dense multi-neighborhood Pen City core, lower-density Cypress Crossing at about half the city's footprint, southern Everglades gateway, southwest Keys highway, 16 shoreline docks, boats, ferries, salvage, storms and two road events | Grow the whole county to the larger concept scale, lengthen outer Keys, swimming, working naval station and full aviation |
| Street life | Traffic takes turns and U-turns. Cypress Crossing has rural residents and work vehicles; a marker-free carrier event can appear in ordinary traffic. | More independent event families, factions, ownership changes, schedules, police reacting to civilian offences |
| Crime | 15 petrol stations with fuel, repair and robbery. Mercer Jewels has an interior, alarm, hiding place and two ways to dispose of the bag. Traffic stories carry cocaine, stolen farm goods or bootleg liquor. | More independent criminal activity, more interiors, witnesses who remember descriptions, crew jobs and businesses |
| Law | 14 patrols, calls, stops, six stars, searches, release, police plate alerts and unseen vehicle swaps | Wider routing tests, distinct agencies, marine and air response |
| Protagonists | Ray starts undercover. Kit has her own money, car and gear. Switch with Tab. Focus, rage, four outfits, badge exposure, savings, boot storage and 44 equipment slots are available. | Cover identities, a shared ride, companion orders, betrayal and consequences |
| Social life | Five-stop off-duty routines, lookout invitations, Len and Vera, Last Frame, bowling, fares, deliveries and Missing Freight | Optional adult dates and hookups, casino visits, sex workers, nightlife, expanded games and a campaign; no relationship meter or upkeep |
| Sound | Local English speech bank, captions, nearby conversations, stereo attenuation and dispatch | More voices, conditional dialogue, CB, scanner and original broadcasts |
| Garage | Free apartment panel and eight spaces each, 15 road models, tyre leaks, legal sales, registration, key press, tow-yard front | Larger streamed fleet, auction houses, detailed garages and impound |
| Editing and flight | F12 workspace, terrain and decoration brushes, polygon, zoom, four hideable layers, undo/redo, `.pvmap` import/export, reversible playtesting, three aircraft and eight pads | Road and building authoring, tracing image import, traffic links, vehicle and population spawners, continuous flight and air traffic |
| Platform | Native C++20 and SDL2 on Linux x86-64. Fresh Sunshine State save and editor layer. | Profiles, rebinding, scalable text, long-session performance and wider hardware tests |

The [field guide](docs/UNDERCOVER.md) describes actual controls. The sections below are work in order of priority. They are proposals without release dates.

### 0.0.13 • Cypress Crossing

The map now distinguishes a large urban core from Cypress Crossing, a substantial but lower-density rural town at about half the core's footprint. Civic landmarks, dense city blocks, rural businesses, trailer courts, working vehicles and residents give the two places different identities. The Cypress Derby adds a second optional five-checkpoint road event. The whole county still needs the larger concept scale and more independent event families.

### 0.0.12 • One Island

The northern districts now form one continuous island with a changing coastline. Existing causeways cross waterways, southern terrain remains distinct, and the offshore Keys remain reachable by boat and highway.

### 0.0.6 • The Architect

Keep `county.map` next to the executable. This editable file defines land areas, headlands and bridge bounds. In **F12**, press **/** to filter the catalogue, Enter to finish typing and **P** to sample a placed item. **O** cycles the fuel operator and **− / =** set fuel units per dollar. Repaint to apply. Place working fuel pumps or $10 first-aid points, then Enter to save. The PEN2 layer imports PEN1. Street grids, traffic and building generation still use code.

### 0.0.7 • Sunshine State

Fresh map and save format. **M → E** pins the Everglades boat ramp. **M → S** pins Lands End. Travel south from Port Lucero on the road at x 8640. Turn east into Peninsula City, then take the coastal highway through the Upper Keys and Marathon Sound. Follow the cream roads on the atlas. The gold pin shows a bearing. Four additional docks, five service stops and four more helipads cover the south. The northern neighbourhoods remain playable. Old saves and world layers are ignored.

### 0.0.8 • Gone by Morning

**K → L** opens the Gazette. Page with A/D, press 1–7 to pin a real listing and buy at the vehicle with K → 1. Prices reflect mileage. Take a registered non-starter vehicle to a dealer and press **K → S** to sell. The collector request changes every three minutes. Sold plates retire. Nine new variants and two-way highway traffic join the fleet. This preview revises the fresh map slot layout.

### 0.0.9 • Mud & Steel

The first deformable-ground pass is playable in the Everglades. Soft surfaces now carry persistent rut, compaction, loose-material and height data. The Terrapin dozer cuts and carries spoil while the Gator excavator digs and fills toward the mouse. Large cuts and piles alter passability. Next terrain work is water saturation, suspension load, wheel-by-wheel sinkage, recovery gear and broader construction equipment.

### 0.0.10 • Street Stories

The first marker-free ambient opportunity is live: a Manta carrier moves with ordinary traffic and keeps hidden cargo across pursuit, collision and save reload. Interruption, return fire and delivery feed the same persistent crime state. More independent offenders and callbacks remain the next Street Stories work.

### 0.0.11 • Builder's Yard

The F12 workspace now combines catalogue, live world and edit tools. Paint, select, line and box strokes have undo history; layers can be hidden and locked; functional objects retain editable properties; drafts can be saved, discarded or playtested reversibly. Road and building authorisation remains the next editor priority.

## Next build sequence

| Working title | Scope | Demonstration |
| --- | --- | --- |
| The Architect | Continue extracting hard-coded geography, spawns and roads from C++. Add reusable structures and traffic links to the new F12 workspace. | Trace a district, reopen it, move a petrol station, change its owner and test it immediately. |
| Peninsula Rebuild | Retire the current geography as a design target and build from the approved large-peninsula concept. Budget longer highway legs and settlements before decorating; keep distinct city, rural, wetland, beach and Keys districts densely populated. | Drive from inland rural roads to Pen City and the far Keys, with recognizable places and optional events along the entire route. |
| Gone by Morning | Expand the persistent fleet, original model years, options, used lots, private sellers, auctions, papers, garage extensions and a collector market. | Spot the same rare convertible with the same driver days later. No duplicate spawn after taking it. |
| Rubber and Steel | Add traction by axle, suspension, cooling, wheel damage, towable loads and custom parts. Develop rider lean, passengers, helmets and falls. | Follow a damaged NPC to the shoulder, tow the vehicle and recover its contents after repair. |
| Street Stories | Add persistent ambient opportunities: suspicious vehicles, contextual boot cargo, independent criminal errands, optional player intervention and callbacks generated from the actual outcome. No mission marker is required. | Follow a suspicious lowrider, interrupt it, survive the reaction, open the wrecked car's boot and discover cargo that existed before the player got involved. |
| Air and Sea | Continuous flight, weather, altitude, ownership, air traffic, rescue and coast patrol. | Fly between the mainland and Kestrel while traffic and both men continue to live in the world. |
| Organised Crime | Front businesses, crew territory and police agencies. | A crew loses an island after losing its boats, trade and local allies. |
| After Dark | Golf, optional outings, richer contact preferences, dates, clubs and walkable apartments. | A declined job returns later. Time away leaves earned relationships unchanged. |

### Editor contract

Keep placement separate from temporary GM actions. A draft can be previewed, discarded, promoted or rolled back. Add an object inspector, rotation, duplication, rectangles, terrain brushes, reusable building templates, floors, doors, linked tills, population spawners, patrol zones, traffic arrows and conditional events. A placed functional object supplies its own defaults. Generate lanes and test routes when a road changes. Offer independent switches for editing, powers, collision overlays, command console and NPC control. Keep them removable from public packages.

### Vehicle contract

Use a persistent identity beyond the current 160-slot active fleet. Store model, year, trim, motor, mileage, paint, driver, papers, tyre state, contents and ownership history. Add dated newspaper ads, factory options, salvaged wrecks, estate sales and one-off vehicles. A player can find a favourite before unlocking a business. Retain the free starter apartments and car storage.

The long-term catalogue target is **328 original vehicles**, including 258 cars, trucks, emergency and military models, 25 motorcycles, 25 boats and 20 aircraft. Test weighted distribution across wealthy streets, working neighbourhoods, the ports, beach, farm belt and airfield. Allow visitors and unexpected finds. Never bias traffic towards the active player's model. Provide GM tools to inspect the weighting and count repeats by district.

A closed garage protects a vehicle, never duplicates it and never silently overwrites a full slot. Active and inactive protagonists each retain their own fleet. An unattended character can earn money but must never spend it. Explicit spending requires the player to be present. Declining, ignoring or missing an outing carries no penalty. Good and bad impressions persist until an action changes them.

There is no universal relationship score. Named characters can remember concrete actions only when they witness or learn about them; missed calls and optional intimacy never trigger automatic jealousy, punishment or decay. The partners' loyalty to one another does not require exclusivity, and their private lives are not forced into a story reveal.

### Engineering candidates

The current build uses the existing C++20 renderer and SDL2, plus Box2D's segment-distance code and a tire model adapted from carphysics2d. Evaluate [Dear ImGui](https://github.com/ocornut/imgui) for editor panels, [Clipper2](https://github.com/AngusJohnson/Clipper2) and [Earcut](https://github.com/mapbox/earcut.hpp) for coast and road geometry, the rest of [Box2D](https://github.com/erincatto/box2d) for rigid-body collision and trailers, [EnTT](https://github.com/skypjack/entt) for regional entity storage and [BehaviorTree.CPP](https://github.com/BehaviorTree/BehaviorTree.CPP) for authored routines. Benchmark each against the native version before deciding. Compare traffic scenarios with [SUMO](https://github.com/eclipse-sumo/sumo) and flight handling with [JSBSim](https://github.com/JSBSim-Team/jsbsim) as external references.

## 1. Extend the Keys and make the pursuit survive the drive

Build the longer southern road first. Target **40–60 minutes at normal traffic speed** from the northern mainland to the far port, with frequent places to pull off. Prioritise geography over old slot compatibility. Measure an ordinary drive, a clean fast run and a bridge closure before settling the scale. Avoid making the existing cars slower to hit the target.

| Segment | Initial length budget in world units | Reason to stop |
| --- | ---: | --- |
| Cypress mainland | 60,000 | Pen City grid, a genuine inland highway, low wetlands, levees and a scrapyard |
| Grand Palm | 30,000 | Canals, shopping strips, marina, hospital and nightlife |
| Upper chain | 25,000 | Bait shops, roadside motels, a dive school and a shuttered aquarium |
| Fishing communities | 18,000 | Lobster docks, boatyards, fish auctions and tidal cuts |
| Middle Keys | 35,000 | Long low neighbourhoods, working waterfront, a short airstrip and an old rail alignment |
| Kestrel | 14,000 | Naval gate, hangars, barracks, radar and restricted water |
| Lower chain | 30,000 | Scrub islands, beaches, ferries, wildlife and storm washouts |
| Port Lucero | 20,000 | Courthouse, old streets, naval bar and newspaper |
| Water crossings | 45,000 total | Narrow old bridges, a drawbridge, tolls, fishing pull-offs and abandoned spans |

These budgets include branches. Decide the travelled length from timed playtests. Stream detailed districts around the player. Keep vehicles, boats, unresolved calls, pursuers and named people as persistent records outside that radius. Give each island a distinct outline, road rhythm and night silhouette. Add service points before each long span.

**Pass when** both men can leave different cars on opposite shores, swap, reload and recover them. Run traffic through every dead end and bridge for a game day. A road closure must lead to a detour, a ferry or a visible queue. Verify return travel by boat, including the two offshore secrets. Measure frame times and memory on the Surface Pro 8.

## 2. Give the law a memory

Build on the current [response rules](docs/UNDERCOVER.md#the-radio-goes-quiet). Officers should remember the description the caller could actually give. Store separate records for face, clothes, vehicle colour, damage, plate, direction and last confirmed location. A discarded car can still be wanted. A wardrobe change helps when nobody watched the change. Drive civilian and police traffic through the same collision and junction rules.

Extend roadside stops to collisions, reckless driving and stolen vehicles. Let officers investigate a civilian who started a fight. Add citations and warnings, a dispatcher who can correct a bad report, witnesses who give conflicting accounts, interior sweeps and local search boundaries. Keep release brief, keep legally owned gear and keep the loose-cash risk on death.

| Future escalation | Additional response |
| --- | --- |
| 1–2 | Town patrols, deputies and motorcycle units. Preserve the talking and surrender options. |
| 3 | Armed pursuit, highway units and requests for backup |
| 4 | Coordinated roadblocks, marine patrol in waterways and air observation when available |
| 5 | Tactical teams, federal involvement and district coordination |
| 6 | Exceptional state mobilisation. Kestrel and the Guard respond to major incidents. |

**Pass when** two observers can make different reports of one incident. A quiet escape, a witnessed vehicle swap and an unwitnessed one should produce different searches. Officers can enter, lose sight, move on and return to duty. Nobody teleports to a hidden player.

## 3. Make Ray's cover and Kit's partnership playable

Give Ray a handler, a used-car cover, a choice of civilian arms and separate exposure with each crew. A badge used in front of a future informant matters later. Kit has her own work, loyalties and terrible ideas. Build an outing with both partners before building a long mission. Add follow, wait, cover, drive, meet up, split and call for help. Either partner can drive while the other aims. Give each an independent life when the camera changes.

Retain free roaming from the opening. Add an optional story route and an unrestricted free-roam start alongside the existing all-gear sandbox. Use focus for precision and evasive steering, rage for close fights and later add driving practice and marksmanship bonuses without mandatory training.

**Pass when** a failed joint job can end in separation, recovery or a new lead. Neither protagonist duplicates, loses their weapons nor forgets the unfinished job after switching.

## 4. Make islands worth fighting over

Street Stories feeds directly into this layer: ambient smugglers, burglars, couriers and fences should already be moving goods before territory systems begin changing who controls them. Start with two organisations contesting two neighbouring docks and one bridge. Use the [eight proposed groups](docs/COUNTY.md#who-owns-a-block) as separate economic rivals. Move influence through freight, protection, cash, leadership, territory and alliances. Allow informants, divided loyalty and double agents. Keep quiet residential areas. The current street warning is an isolated encounter.

Add lock-ups, chop shops, garages, safehouses, a bank job, hireable crew, business ownership, passive income and an evidence trail. Track cash, bags and cargo in individual boots. Tie a stolen car to its contents through towing, impound, recovery and an optional insurance claim. Preserve permanent weapon ownership. Keep station cash separate from quest goods.

**Pass when** cutting off a supplier changes control without the player clearing a district. A crew can take an island, lose its leader, splinter and lose the island. Leave $10,000 in a boot, tow it, save, reload, retrieve the car and verify the exact contents once.

## 5. Open the water, the air and emergency services

Expand the three-aircraft travel prototype. Start with swimming, a way back aboard, boat fuel, damage, marinas, diving, salvage, fishing and a working ferry. Then add a flyable utility helicopter, fuel, landings and rescue. Place pads at hospitals, Kestrel, patrol headquarters, a resort, a yacht and one outlying industrial platform. Test rotor clearance, marked roofs and off-screen aircraft storage. Kestrel currently has a pad, passing aircraft and scenery.

Deepen combat with injury locations, an optional stylised dismemberment setting, close-range shotgun effects, chainsaw reactions, cover, glass, tyres, engines, vehicle fires, destructible street fixtures and secondary collisions. Dispatch ambulance, fire, tow and coroner crews. Add animal encounters and different reactions to storms. Keep healing available through clinics, cabinets and fallen fruit.

**Pass when** an incident on a bridge can trigger a rescue from the water, a detour and a later news item. Confirm that emergency vehicles can clear the scene.

## 6. Give the county a social life and a voice

Build six recurring adult contacts before expanding to dozens. Support overlapping relationships, optional flowers and chocolates, dinners, real bowling, pool, darts, dancing, drive-ins, concerts, comedy, gambling, bars and an adult club. Let friends initiate an outing or go on their own. Keep invitations optional and handle mutual intimacy with a private fade-out. See [the first six](docs/COUNTY.md#six-people-to-meet).

Expand local speech with occupation, mood, history and regional delivery. Add original talk radio, local music, mock adverts, weather, a police scanner, newspapers and CB chatter. A rumour can become a job. A report can be wrong. Let a player hear the correction next morning. Keep captions and independent controls for speech, effects and music.

**Pass when** one player spends a week ignoring calls without penalty and another completes a good evening after losing at bowling. Conversations remain intelligible at a crowded curb and distant talk disappears. At least 25 distinct encounters should support observation or intervention.

## Release checks for each substantial build

- Keep one authoritative branch, `main`. Include the Linux executable, source, runtime files, manifest, changes and controls in the same revision.
- Run the gameplay suite and SDL smoke test from a clean package. Verify the current slot, a damaged slot, autosave protection and a save made mid-pursuit.
- Replay each fixed incident. Check map labels, mouse aim at different window sizes, captions, colour contrast, remapping and an offline start. Track time spent driving between decisions as well as frame time.
- Keep new menus optional. Avoid compulsory errands, hunger, relationship penalties, morality scores and long waits after death or booking. A player who ignores the next mission should still have a good night.
