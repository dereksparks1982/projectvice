# Project Vice • Development roadmap

[Play v0.0.4](README.md) · [Field guide](docs/UNDERCOVER.md) · [County design book](docs/COUNTY.md) · [World](docs/PEN-CITY.md) · [Relationships](docs/ENCOUNTERS.md) · [Engine](docs/ENGINE.md)

**Peninsula County, 1976.** Two men with different reasons to lie. A fishing town with a municipal budget that could buy a navy. A southbound highway where every bridge gives you time to reconsider your last decision.

Give the player control immediately. Keep the direct overhead camera, original pixel art, mouse aim and short routes back into play. Let a quiet afternoon of driving, fishing or bowling be as deliberate a choice as a robbery. Write tough, funny men who occasionally make spectacularly bad decisions. Put most of the county's swagger in its advertising, corruption and competing versions of the same event. Most locals should be decent company.

## What runs today

| Area | Playable on main | Remaining work |
| --- | --- | --- |
| Land and sea | Mainland section, ten other land areas, ten road spans, 12 docks, boats, ferries, salvage, storms and a timed run | Longer islands, irregular coast, swimming, working naval station and flight |
| Street life | Traffic takes turns and U-turns. 160 street characters include clerks, witnesses, armed locals and a few territorial aggressors. | Factions, ownership changes, schedules, police reacting to civilian offences |
| Crime | 15 petrol stations with fuel, repair and robbery. Mercer Jewels has an interior, alarm, hiding place and two ways to dispose of the bag. | More interiors, witnesses who remember descriptions, crew jobs, businesses |
| Law | 14 road patrols, reports, dispatch, stops, surrender, six stars, searches, booking and release | Wider routing tests, distinct agencies, marine and air response |
| Protagonists | Ray starts undercover. Kit has his own money, car and gear. Switch with Tab. Focus, rage, four outfits, badge exposure, savings, boot storage and 44 equipment slots are available. | Cover identities, a shared ride, companion orders, betrayal and consequences |
| Social life | Last Frame, bowling, Jo's favour, fares, deliveries, a payphone mystery and Missing Freight | First six adult dates, nightlife, expanded games and a campaign |
| Sound | Local English speech bank, captions, nearby conversations, stereo attenuation and dispatch | More voices, conditional dialogue, CB, scanner and original broadcasts |
| Platform | Native C++20 and SDL2 on Linux x86-64. VICE004 reads the three previous slot versions. | Profiles, rebinding, scalable text, long-session performance and wider hardware tests |

The [field guide](docs/UNDERCOVER.md) describes actual controls. The sections below are work in order of priority. They are proposals without release dates.

## 1. Extend the Keys and make the pursuit survive the drive

Build the longer southern road first. Target **15–25 minutes at normal traffic speed** from the mainland to the far port, with frequent places to pull off. Keep the existing district centres as anchors for old saves. Measure an ordinary drive, a clean fast run and a bridge closure before settling the scale. Avoid making the existing cars slower to hit the target.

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

## 3. Make Ray's cover and Kit's friendship playable

Give Ray a handler, a used-car cover, a choice of civilian arms and separate exposure with each crew. A badge used in front of a future informant matters later. Kit has his own work, loyalties and terrible ideas. Build a two-man outing before building a long mission. Add follow, wait, cover, drive, meet up, split and call for help. Either man can drive while the other aims. Give each an independent life when the camera changes.

Retain free roaming from the opening. Add an optional story route and an unrestricted free-roam start alongside the existing all-gear sandbox. Use focus for precision and evasive steering, rage for close fights and later add driving practice and marksmanship bonuses without mandatory training.

**Pass when** a failed two-man job can end in separation, recovery or a new lead. Neither protagonist duplicates, loses his weapons nor forgets the unfinished job after switching.

## 4. Make islands worth fighting over

Start with two organisations contesting two neighbouring docks and one bridge. Use the [eight proposed groups](docs/COUNTY.md#who-owns-a-block) as separate economic rivals. Move influence through freight, protection, cash, leadership, territory and alliances. Allow informants, divided loyalty and double agents. Keep quiet residential areas. The current street warning is an isolated encounter.

Add lock-ups, chop shops, garages, safehouses, a bank job, hireable crew, business ownership, passive income and an evidence trail. Track cash, bags and cargo in individual boots. Tie a stolen car to its contents through towing, impound, recovery and an optional insurance claim. Preserve permanent weapon ownership. Keep station cash separate from quest goods.

**Pass when** cutting off a supplier changes control without the player clearing a district. A crew can take an island, lose its leader, splinter and lose the island. Leave $10,000 in a boot, tow it, save, reload, retrieve the car and verify the exact contents once.

## 5. Open the water, the air and emergency services

Start with swimming, a way back aboard, boat fuel, damage, marinas, diving, salvage, fishing and a working ferry. Then add a flyable utility helicopter, fuel, landings and rescue. Place pads at hospitals, Kestrel, patrol headquarters, a resort, a yacht and one outlying industrial platform. Test rotor clearance, marked roofs and off-screen aircraft storage. Kestrel currently has passing aircraft and scenery.

Deepen combat with injury locations, an optional stylised dismemberment setting, close-range shotgun effects, chainsaw reactions, cover, glass, tyres, engines, vehicle fires, destructible street fixtures and secondary collisions. Dispatch ambulance, fire, tow and coroner crews. Add animal encounters and different reactions to storms. Keep healing available through clinics, cabinets and fallen fruit.

**Pass when** an incident on a bridge can trigger a rescue from the water, a detour and a later news item. Confirm that emergency vehicles can clear the scene.

## 6. Give the county a social life and a voice

Build six recurring adult contacts before expanding to dozens. Support overlapping relationships, optional flowers and chocolates, dinners, real bowling, pool, darts, dancing, drive-ins, concerts, comedy, gambling, bars and an adult club. Let friends initiate an outing or go on their own. Keep invitations optional and handle mutual intimacy with a private fade-out. See [the first six](docs/COUNTY.md#six-people-to-meet).

Expand local speech with occupation, mood, history and regional delivery. Add original talk radio, local music, mock adverts, weather, a police scanner, newspapers and CB chatter. A rumour can become a job. A report can be wrong. Let a player hear the correction next morning. Keep captions and independent controls for speech, effects and music.

**Pass when** one player spends a week ignoring calls without penalty and another completes a good evening after losing at bowling. Conversations remain intelligible at a crowded curb and distant talk disappears. At least 25 distinct encounters should support observation or intervention.

## Release checks for each substantial build

- Keep one authoritative branch, `main`. Include the Linux executable, source, runtime files, manifest, changes and controls in the same revision.
- Run the gameplay suite and SDL smoke test from a clean package. Verify the real previous slot formats, a damaged slot, autosave protection and a save made mid-pursuit.
- Replay each fixed incident. Check map labels, mouse aim at different window sizes, captions, colour contrast, remapping and an offline start. Track time spent driving between decisions as well as frame time.
- Keep new menus optional. Avoid compulsory errands, hunger, relationship penalties, morality scores and long waits after death or booking. A player who ignores the next mission should still have a good night.
