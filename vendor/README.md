# Driving sources

- `box2d`: collision distance implementation and headers from Box2D v3.2.0 (MIT), https://github.com/erincatto/box2d. Only the segment-distance routine is linked; the rigid-body solver is not included.
- `carphysics2d`: `Car.js` from commit `1266b154fb79320db19d14874d6bdf0825687d44` (MIT), https://github.com/spacejack/carphysics2d. `src/driving.hpp` adapts its axle-load and slip-angle approach to this game.

The original license for each project is included in its directory.
