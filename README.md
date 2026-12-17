# projectvice
A spiritual successor

**Project Vice** is an original, straight-down crime sandbox set in **Peninsula City**, or **Pen City** to the locals. Both names are provisional. The first native Linux playtest is available directly on `main`.

## Project Vice v0.0.1 • Pen City, 1976

First native Linux playtest candidate. This build includes a custom C++20 simulation and software renderer, two switchable people, local saves, traffic, the Last Frame incident, deliveries, taxi fares, a phone mystery and bowling with Jo. The names Ray and Kit and the year 1976 are provisional.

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

Ray starts at Bayfront by a turquoise car. Press **E** to enter. Press **G** to offer a lift while the man in blue is still there, then hold **W** east and follow the yellow truck. Or just watch. If you miss it, use Esc, N, Enter to start over. An unattended encounter resolves on its own.

**Tab** switches to Kit at East Quay. Both people have separate wallets, locations, jobs, friendships and heat in one city. The inactive character can walk a short shift and earn money on a neighborhood sidewalk. Someone left parked stays in the car. Use the brick phone's fourth key to check on them.

**Try a trip** from Bayfront to East Quay. P then 1 accepts a delivery. Follow the main east-west road across both bridges. The yellow readout is a compass and approximate straight-line distance. A curb-side fare appears at a random stop. Check the map for the location, then approach in an available car and press G. Listen for a different kind of call on Pearl Key.

**Bowling** is on foot near the north curb at the Last Frame sign opposite Bait & Ice. G opens the lane. Press Space to time the throw and Space to leave. Three completed visits, including losses, unlock Jo's free ride on that character's phone. Outings are optional. No friendship penalties for staying away.

### Controls

| Key | Action |
| --- | --- |
| WASD or arrows | Walk. In a vehicle use W/S for throttle and reverse, A/D to turn. |
| Shift / Space | Run on foot / brake in a vehicle |
| E | Enter a nearby car or exit when slow. Taking a stranger's car starts a police pursuit. |
| G | Nearby interaction or phone when nothing is in reach |
| Tab | Switch protagonists |
| P, then 1–4 | Brick phone. Take or cancel delivery, call Jo, view map or check on your counterpart |
| M / Esc | Map / pause, close panel or resume |
| F5 / F9 | Save / reload the single slot |
| F11 / V | Fullscreen / sound toggle |
| Esc, R | Return the active character home on foot if stuck |
| Esc, N, Enter | Start a fresh game. The next save replaces the slot. |
| Esc, Q | Save and quit. Closing the window also saves. |

### Save and rollback

The game stores one local playtest slot at `$XDG_DATA_HOME/projectvice/slot01.pv` or `~/.local/share/projectvice/slot01.pv`. It resumes at startup. Keep a copy before restarting if you want to preserve a run. Saves are specific to this prototype. To remove the candidate, close it and remove only the extracted directory. The save remains outside it.

### Limits

This is a small three-region slice. Traffic follows simple horizontal lanes. The tow vehicle and pedestrians are scripted scenery with limited physical interaction. Police use a short pursuit and fine model. Background life consists of short local routines. A ride from Jo is an instant transfer. Bowling uses one timed throw. No full campaign, combat system, building exploration, boat controls, radio soundtrack or multiplayer yet.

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
