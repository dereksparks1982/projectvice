# projectvice
A spiritual successor

**Project Vice** is an original, straight-down crime sandbox set in **Peninsula City**, or **Pen City** to the locals. Both names are provisional. The current native Linux playtest is available directly on `main`.

## Project Vice v0.0.3 • The Road South

Ray and Kit can drive from Cypress County to Port Lucero through Spoonbill Key, or take the eastern route across Grand Palm and Nettle Key. The region has 10 road spans, 12 docks and 15 gas stations. Radio Cay and Shell Bank can only be reached by water. This release includes the earlier mouse-aim playtest and 43-slot loadout.

### First trip south

* **Try the nearest pump.** From Ray's starting spot, press **E** for the turquoise car and **H** for a gas waypoint. Drive east a block to Gulf Star on the right. Stop next to the pumps and press **F** for gas or **B** for repairs. Every car has a separate tank. Each $1 buys up to five points of fuel. An empty tank cuts the throttle. **H** then delivers a reserve for up to $12, even if you're broke.
* **Hold up a station.** Walk up to the clerk with a gun equipped and press **F**. Stay close for three seconds while the alarm sounds. Press **F** again or move away to cancel. Some clerks shoot back. A successful robbery pays $65–$210 and the register stays empty for three minutes. Pumps keep working.
* **Watch the street.** Most people scatter when shots start. Some fight back with their fists or a handgun. A few will warn you off their turf and start shooting if you stay. Cars and walls can shield you. Press **F** near a green cash bundle to collect it. If the person was armed, you also get the gun and a magazine. Drops last 45 seconds.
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

Keep `lib/` alongside the executable. The game runs offline after cloning. Target: x86-64 desktop Linux with glibc 2.38 or later and standard desktop audio, window and input libraries. The executable includes the C++ runtime. SDL2 and libsamplerate ship alongside it. The game can run silently if an audio device is unavailable.

### First night

Ray starts at Bayfront by a turquoise car. Press **E** to enter. Press **F** to offer a lift while the man in blue is still there, then hold **W** east and follow the yellow truck. Or just watch. If you miss it, use Esc, N, Enter to start over. An unattended encounter resolves on its own.

**Tab** switches to Kit at East Quay. Both people have separate wallets, locations, jobs, friendships and heat in one city. The inactive character can walk a short shift and earn money on a neighborhood sidewalk. Someone left parked stays in the car. Use the brick phone's fourth key to check on them.

**Try a trip** from Bayfront to East Quay. P then 1 accepts a delivery. Follow the main east-west road across both bridges. The yellow readout is a compass and approximate straight-line distance. A curb-side fare appears at a random stop. Check the map for the location, then approach in an available car and press F. Listen for a different kind of call on Pearl Key.

**Bowling** is on foot near the north curb at the Last Frame sign opposite Bait & Ice. F opens the lane when the bowling prompt appears. G is a shortcut if a pedestrian is in the way. Press Space to time the throw and Space to leave. Three completed visits, including losses, unlock Jo's free ride on that character's phone. Outings are optional. No friendship penalties for staying away.

### Try combat

Both characters have all 43 slots unlocked for testing. The count includes fists, eight melee weapons, pistols, automatics, shotguns, rifles, heavy weapons, throwables, charges and four tools. Each character keeps their own selection, ammunition, health and armour. The two bars under the name show health in red and armour in blue.

Aim at a parked car and move sideways. The character keeps facing your cursor. Scroll to cycle or press **Q**, click a group, then click an item. The centre of the wheel tells you what right-click does. Try a tap to kick or hold to block with fists, a heavy swing with the bat, a pistol bash, both barrels with the double-barrel, steady aim with automatics that support it, scope toggle with a sniper rifle, a short toss with a grenade or detonation with a remote charge. Left-click fires once with a pistol. Hold it for automatic fire. Reload with R. You can shoot from a car with most firearms.

Gunfire can send people running, draw a patrol or damage a vehicle. Use **F** on foot at a gold dollar sign for ammunition and armour, or at a red cross for treatment. A knockout returns you to a clinic and costs up to $40.

### Controls

| Key | Action |
| --- | --- |
| WASD or arrows | Walk. In a vehicle use W/S for throttle and reverse, A/D to turn. |
| Mouse | Aim independently of walking or steering |
| Wheel / Q | Cycle slots / open loadout. Select a group and item, or scroll then Q to equip. Esc cancels. |
| Left / right click | Punch, shoot or use / secondary action shown in loadout |
| R | Reload equipped weapon |
| Shift / Space | Run / dodge on foot. Space brakes in a vehicle. |
| E | Enter a nearby car or exit when slow. Taking a stranger's car starts a police pursuit. |
| F | Talk, pick up ammunition, shop, get treatment, accept a fare, bowl or interact with an encounter |
| G | Original shortcut for encounters, bowling or phone |
| Tab | Switch protagonists |
| P, then 1–5 | Delivery, Jo, map, other character, missing freight |
| H / B / T | Nearest gas or emergency reserve / repair at a pump for $35 / County Run |\n| M / Esc | Map / pause, close panel or resume |
| F5 / F9 | Save / reload the single slot |
| F11 / V | Fullscreen / sound toggle |
| Esc, R | Return the active character home on foot if stuck |
| Esc, N, Enter | Start a fresh game. The next save replaces the slot. |
| Esc, Q | Save and quit. Closing the window also saves. |

### Save and rollback

The game stores one local playtest slot at `$XDG_DATA_HOME/projectvice/slot01.pv` or `~/.local/share/projectvice/slot01.pv`. It resumes at startup. The game reads v0.0.1 and v0.0.2 slots. When it first loads an older slot at startup it keeps a copy named `slot01.pv.pre003` alongside it. The next save uses VICE003. Older programs cannot read it. Keep the backup if you want to return to the previous GitHub build at `7e3ffe9`. An unreadable slot stops startup so it won't be silently overwritten.

### Playtest limits

Traffic follows a lane network and may queue behind an obstruction. The tow truck, Jo and other named characters are still scripted. Street pedestrians and clerks use the combat and loot systems. All weapons are unlocked for testing. Police use a short pursuit and fine model. Ferries transfer you between docks immediately. Boats have simple handling and no damage or fuel model yet. The air station is scenery with passing aircraft. Missing Freight is a short investigation with two endings. Full interiors, a campaign, flyable aircraft, a radio soundtrack and multiplayer are still future work.

### Developer checks

The prebuilt program does not require a compiler. To rebuild, use a Linux x86-64 C++20 development environment with GCC, standard headers and static libstdc++/libgcc available. Run `sh build.sh`, then `./ProjectVice --test` and `./ProjectVice --smoke`. Smoke mode selects dummy video and audio, simulates 120 frames and does not touch the playtest save. To render sample PPM frames, run `--screens` from a disposable working directory. The software graphics and sound are procedural. SDL2 is the platform interface only. See licenses for bundled notices.

## Design and roadmap

| Document | What it covers |
| --- | --- |
| [Development roadmap](ROADMAP.md) | Priorities, first playable district, milestones and acceptance tests |
| [Pen City and the island chain](docs/PEN-CITY.md) | Crime, vehicles, city life, the long drive south and the sea beyond it |
| [Encounters and relationships](docs/ENCOUNTERS.md) | A complete example, branching outcomes, friendships, dates and earned favors |
| [Custom native engine](docs/ENGINE.md) | Proposed C++20 architecture, code-drawn art, simulation, persistence and research references |

### The long-term idea

A car gets towed from the bowling alley. A man in rental shoes gives chase. The clerk wants the shoes back. You can help, follow the truck, steal it, or finish your game. By the time you come outside, something has happened either way.

That's the test for Pen City. Can you spend a whole evening wandering around, ignore the story missions and still come away with a story?
