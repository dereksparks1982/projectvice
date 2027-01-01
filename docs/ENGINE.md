# Native engine plan

[Project Vice](../README.md) · [Roadmap](../ROADMAP.md) · [World](PEN-CITY.md)

## Scope and ownership

Project Vice will run as a native desktop application on a custom 2D engine. The project owns its simulation, drawing, physics, behavior, story logic, tools and persistence. No browser, WebView, JavaScript runtime, third-party game engine or original files from another game should be required.

**Proposed starting point.** Use C++20 on Linux, with an offline native build and a small platform interface. [SDL3](https://wiki.libsdl.org/SDL3/FrontPage) is one possible low-level library for a window, input devices, audio output and displaying the finished pixel buffer. Keep all SDL types inside that interface. A direct operating-system implementation could replace it later. The language, first OS and platform library remain proposals.

## What to write ourselves

| System | Responsibility | First proof |
| --- | --- | --- |
| Clock and input | Fixed simulation ticks, pause, controls and replayable commands independent of display rate | The same input on a seeded test street produces the same result at different frame rates on the target system |
| Renderer | Pixel buffer, camera, clipping, layers, simple shape drawing, bitmap text and lighting | Recognize a pedestrian, driver, tow truck and police car at normal zoom, day and night |
| World | Hand-authored streets, connected interiors, land and water, spatial indexing, nearby district loading | Cross a district boundary and return without a visible jump or duplicate car |
| Movement | Walking, vehicle steering, grip, braking, impacts, doors, getting in and out | Leave a car beside a wall without placing the player inside it |
| Traffic and people | Lane connections, intersections, sidewalks, destinations, visibility and reactions | A bystander reacts to what they can see and traffic diverts around a stranded vehicle |
| Law and response | Reports, suspects, vehicle descriptions, search areas and emergency dispatch | An incident outside anyone's view cannot give a patrol perfect knowledge |
| Encounters | Conditions, actor reservations, choices, facts, outcome records and callbacks | One incident resolves exactly once through intervention, absence or save/load |
| Sound | Locally mixed positional sound, engines, traffic, speech, radio and captions | A siren moves past the player and a visual cue conveys the same event |

Custom radio scans `~/Music/Radio Stations` recursively (or `RC9_RADIO_DIR`).
Each directory containing WAV, MP3 or FLAC tracks is a station, even beneath
collection folders. Its relative path is the persistent identity, while only
the folder's basename is displayed. Alphabetical playlists loop; decoding and
sample-rate conversion happen on the main thread in two-second chunks. The
audio callback consumes PCM, with no file access. Radio volume is independent
of effects, and custom radio replaces the built-in regional track while on.
Playtest arrows tune/change volume, leaving WASD for driving.
| Persistence | Versioned local saves, stable identities, recovery from incomplete writes, migration tests | Load during a tow, keep the same cars and characters, then finish normally |

## Block graphics and authoring

Use the approved railway preview as a visual reference. Draw from directly overhead. Keep roads, roof shapes, lane markings, characters and vehicle silhouettes readable at a glance. Use a compact palette, bold outlines, simple highlights and subtle shadows. Avoid perspective tilt. The railway image itself is not a required runtime asset.

Define reusable shapes in local data. A taxi can share its body with a sedan while adding a roof sign, a stripe and a different paint scheme. A tow truck needs a visibly different bed and a working attachment point. A building definition includes its footprint, doors, roof, interior link and collision outline. Hide the relevant roof when entering. Separate physical geometry from decoration.

Keep creation inside the project. Start with editable text records. Add a built-in street and encounter editor with placement, rotation, snapping, undo, traffic connections and a test-from-here command. A new shop or car should not require an external art package.

## Keeping the city alive

Use a stable identity for every persistent person, vehicle and property. Nearby actors run full movement and collision. Distant actors keep a route, destination, commitments and next significant event. Advance those records against game time while the player travels. Rebuild visible actors from the same records when the camera returns.

Keep the world separate from what each character knows. Log the incident, who witnessed it, who heard about it and which consequences have already fired. Never create a second version of a participant to keep an encounter on script. Store random seeds, event choices and cooldowns in the save.

## Research references

Study the design questions below. This plan supersedes the earlier idea of combining existing browser projects. Review the exact license and provenance of anything proposed for inclusion; see `vendor/README.md` for code already imported.

| Reference | Question to investigate |
| --- | --- |
| [Punjab Stories](https://github.com/harmanhanjra/punjab-stories) | How should the map, people and vehicle controls be separated from rendering? |
| [GTA Vibes](https://github.com/Sanjays2402/gta-vibes) | How does pursuit escalation feel in a small overhead game? |
| [Open City](https://github.com/artinbahmani/open-city) | Can the road data also support navigation and the minimap? No reuse license was verified. |
| [Gangster City](https://github.com/Pravman09/Gangster-City/blob/main/LICENSE) | How do districts and interiors support free roaming? The linked terms restrict redistribution. |
| [Carnage3D](https://github.com/codenamecpp/carnage3d) and [OpenGTA2](https://github.com/ikkentim/OpenGta2) | What makes streets and vehicles legible from overhead? Both projects depend on original game resources. |
| [InkJS](https://github.com/y-lohse/inkjs) | How can a writer express choices and persistent knowledge? Implement the necessary behavior in the native engine. |

## Risks and validation

### Native NPC AI options

The current street simulation uses explicit roaming, routing-to-phone, dialing and reporting states. Its pedestrian routes exclude interstate nodes. Incident descriptions belong to the witness, and a dead caller cannot finish a report. This keeps the small SDL/C++ build dependency-free and the behavior deterministic enough to test.

[BrainTree](https://github.com/arvidsson/BrainTree) is the lighter future integration candidate: an MIT-licensed, single-header C++ behavior-tree library with sequences, selectors, stateful composites and decorators. It would fit reusable priorities such as flee, report, work and wander without another build system. [BehaviorTree.CPP](https://github.com/BehaviorTree/BehaviorTree.CPP) is also MIT-licensed and supports reactive/asynchronous actions, runtime XML trees and transition logging, but adds substantially more machinery. Neither library is imported in this change; source and license must be pinned and reviewed before vendoring.

The fishing-village business mix is informed by working Florida villages such as [Cortez](https://www.florida-backroads-travel.com/cortez-florida.html): fish houses, marine repair and modest homes, rather than a dense resort downtown. Mobile ownership rates are gameplay choices, not claims about historical census data.

Build the engine alongside the first street. Profile one dense intersection and a long island drive before choosing final traffic counts or map dimensions. Track frame time, simulation time, memory, loading stalls and save size. Test encounters with fixed seeds and unexpected inputs. Run manual checks for driving feel, readability, sound-off play and whether players can find their own fun.

For frame profiling, run `TRACY=1 sh build.sh`, then launch `./ProjectVice-tracy` and connect a locally installed Tracy v0.15.1 viewer to localhost. The optional build records frame boundaries and simulation, voice mixing, drawing and presentation zones. It listens only on localhost and disables broadcast discovery; captures may contain source and machine information. The ordinary `sh build.sh` produces `ProjectVice` without the profiling client.

Keep test fixtures separate from player saves. Preserve the last readable save during migrations and keep an accepted release available for rollback. Bundle approved runtime dependencies, resources and notices. Verify a clean offline launch and avoid first-run downloads.
