# Project Vice development roadmap

[Project overview](README.md) · [World](docs/PEN-CITY.md) · [Encounters](docs/ENCOUNTERS.md) · [Engine](docs/ENGINE.md)

**Planning only.** These milestones describe future work. No release dates, build numbers or completed features are implied.

## Creative direction

- **Give control immediately.** Start on a street. Let players learn by looking, trying things and seeing consequences. Make a control reference, captions and optional navigation available. Skip forced tutorials and corridors of objective markers.
- **Put crime at the center.** Carjacking, street crime, bank robberies, pursuits, gangs and nightlife share the same world as everyday traffic and bystanders. The player can start trouble or stumble into it.
- **Make exploration pay.** Random encounters are a core system from the first playable district. A mission writer should be able to use a stranger the player already knows.
- **Respect the player's time.** Bowling and other outings are games worth playing. Repeated time with a friend earns useful favors. Ignored calls, missed dates and late nights carry no relationship tax. No grocery runs, drywall repairs, room painting or compulsory household upkeep.
- **Keep the view directly overhead.** Use readable block graphics drawn in code, with distinct shapes for people, vehicles and places. Keep the simulation deeper than the artwork suggests.
- **Let the world have a point of view.** Ask “What would Dan Houser do?” as a creative prompt. Who profits from this mess? What would the local radio host get wrong? What odd detail rewards someone who hangs around? Write original jokes and characters.

## Proposed development order

### 1. One neighborhood, one memorable night

Build the smallest native district that proves driving and unscripted encounters are enjoyable together. Include the custom engine foundation, a few connected blocks, an alley, a bowling alley frontage, a tow yard, one intersection, pedestrians, traffic, a patrol car and a day/night clock. Support walking, entering and leaving cars, carjacking, collision, witness reactions, pursuit, escape and local saves.

Implement [Last Frame](docs/ENCOUNTERS.md) first. Players can interfere without accepting a quest. The bowling minigame comes in milestone 3. For now the player can wait or leave the area.

**Pass when** someone can walk, drive or simply watch, discover the incident without a marker, leave and return to a resolved scene, then reload and find the same outcome. Repeat with an intervention and confirm a different outcome. Check that the controls feel good before adding more districts.

### 2. A city that remembers

Introduce reliable identities, local knowledge, neighborhood differences, indoor spaces, traffic lights, vehicle ownership, damage, emergency response, police search behavior and a local news feed. Add an initial set of varied encounters including a missed opportunity, a mystery and a recurring stranger. Group incidents by family to avoid repetition.

**Pass when** a witness can recognize a car without knowing its current driver, a previous incident can alter a later one, and an absent person never appears in two places. Test a quiet night as well as a busy one.

### 3. Friends, dates and places worth visiting

Open Last Frame Lanes. Build playable bowling with quick and full games, a scorecard, a recurring opponent, fresh dialogue and the first earned favor. Add pool, darts, live music, bars, comedy venues and optional dates in subsequent passes. Give contacts individual tastes, routines and memories.

**Pass when** a player can unlock the first favor through repeated enjoyable outings even after losing each game. A second player can ignore every invitation for weeks of game time without losing progress or access to the main story.

### 4. The criminal economy and story

Connect street jobs, vehicle theft, robberies, gang relationships, businesses, garages, safehouses, cash, police attention and crew recruitment. Build one original bank robbery with multiple possible outcomes. Let a failed job create future trouble rather than automatically reloading. Add original radio programs, news, ads and a story arc that reacts to earlier encounters.

**Pass when** the same job supports multiple approaches, witnesses and crew remember their experiences, and the story remains playable after a setback or without any optional friendships.

### 5. The road south

Expand by playable regions, starting with a working marina, two contrasting islands and a long bridge. Add boat travel, fishing settlements, weather, isolated beaches, a separate fictional military island and a full southern port city. Extend to offshore wrecks, diving and boat-only secrets. Use [the island playtest](docs/PEN-CITY.md#the-island-playtest) before settling map scale.

**Pass when** the islands support a full free-roam session, distant incidents survive travel and a player can cross the region by road and return by water without duplicating people or vehicles.

### 6. Scale, polish and release

Expand the map, encounters, vehicle variety and campaign only as performance and playtests allow. Add a mix of rare discoveries and long-running mysteries. Review the sound mix, input remapping, text size, captions, color readability and saves across upgrades. Package a self-contained desktop release with credits and third-party notices.

**Pass when** a clean supported desktop can start and save offline, a long session survives multiple district changes, old supported saves load and the full automated and manual regression checks pass.

## How to judge progress

After each milestone, capture what the player actually did, what surprised them, where the simulation broke and whether the next proposed expansion still makes sense. Keep a replayable save or scenario for each bug. Use the complete test suite for each candidate. Preserve a rollback point and wait for acceptance before moving to the next build.

## Decisions still open

The final title, city name, time period, protagonist, exact map dimensions, release license and technology below the native engine boundary are open. C++20, Linux first, SDL3 for platform access and the named locations and characters in these notes are proposals. Native execution, a custom engine, the overhead art direction, optional social life and encounter-led exploration are core requirements.
