# Third-party sources

- `box2d`: collision distance implementation and headers from Box2D v3.2.0 (MIT), https://github.com/erincatto/box2d. Only the segment-distance routine is linked; the rigid-body solver is not included.
- `carphysics2d`: `Car.js` from commit `1266b154fb79320db19d14874d6bdf0825687d44` (MIT), https://github.com/spacejack/carphysics2d. `src/driving.hpp` adapts its axle-load and slip-angle approach to this game.
- `tracy`: client from Tracy v0.15.1, commit `460c346d4ffae20469ce628e102ba13aace947e7` (BSD-3-Clause), https://github.com/wolfpld/tracy. An optional development build profiles the frame loop; normal builds do not enable the client.
- `clipper2`: geometry core from Clipper2 2.0.1, commit `21ebba05db8894f0c7217ad35ea518080f324946` (Boost Software License 1.0), https://github.com/AngusJohnson/Clipper2. The world builder uses its integer point-in-polygon operation.
- `citygen`: generator core from commit `4a3391de7ff913b75f506447eef221a54e24ac49` (MIT), https://github.com/hxtnv/citygen. Four city and town layouts are pre-generated for the native editor; the game does not require JavaScript.
- `dr_libs`: WAV, MP3 and FLAC streaming decoders from commit `48837c8902700d847f791c08c3c865006380dba9` (MIT No Attribution alternative), https://github.com/mackron/dr_libs. Custom radio tracks are decoded locally on the main thread into short PCM buffers; no external player or service is required.

The original license for each project is included in its directory.

The vendored Tracy client omits the user and hostname from its host-information string to avoid exposing them and to avoid unbounded formatting of those fields.
Tracy includes libbacktrace and LZ4; their license notices are in `tracy/public/libbacktrace/LICENSE` and `tracy/public/common/tracy_lz4.cpp`.

To reproduce the checked-in city templates, use Node.js 24 or newer and run `node tools/generate-city-presets.mjs`. It uses the vendored TypeScript core and requires no npm installation.
