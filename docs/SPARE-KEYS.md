# Spare Keys • v0.0.9

[Linux install and controls](../README.md) · [Roadmap](../ROADMAP.md)

## Save the first good car you find

**U → G** sends the vehicle you are sitting in to your own apartment. The service is free across the county. Stop first, clear any active pursuit or witness report and finish your race or passenger run. Burning cars, wrecks and your partner's registered vehicles cannot be sent away. Both men can store stolen vehicles before paying for papers. You still have to be able to drive the car.

**F5** writes your run to disk. Normal exit saves too. **U → H** pins the active man's home. The map marks it with a gold **P**. Ray lives one block south of Last Frame in Bayfront. Kit lives in East Quay near the marina.

On foot by the marked parking space, press **U**. Pick a numbered slot to bring a vehicle outside and take the wheel. If the bay is blocked, the vehicle stays inside. With all eight spaces full, a new deposit is refused. Each man has his own eight slots. To put a car back, store it again.

The garage preserves the exact vehicle. A puncture pauses in storage, then resumes on the road. Police alerts expire with the county clock. A stolen car still needs papers to count as registered. The starter car's boot remains your equipment locker. Retrieve a stored starter car at home before using phone recovery again.

The furnished apartment is an interaction screen. **C** changes clothes. **R** restores health and adrenaline. **B** banks up to $100 and **W** withdraws up to $100. No rent or maintenance.

## Motor Exchange

Press **K**. The panel shows a nearby vehicle or the one you are driving. If a transaction is unavailable, check your location, ownership and heat.

| In the panel | Result |
| --- | --- |
| D / M / H | Pin the nearest dealer, tow yard or helipad |
| 4 at a dealer on foot | Find an affordable used car. Follow the pin. |
| 1 beside an unowned parked vehicle | Pay the displayed price and become its registered owner. Enter with E. |
| 2 at the yard | Stop in a stolen vehicle. Buy papers for about one third of its list price. |
| 3 at the yard | Sell a stolen vehicle for a condition-based payout. It leaves the fleet. |
| 8 on foot | Cycle through the locations of your registered vehicles. Stored cars point home. |
| 9 after meeting Vera | Pin a high-value unowned parked car. |
| G | Open the home and garage panel. |

Ray and Kit each earn a fictional **key press** on their third completed chop sale. It's for cars priced at $800 or more. A legitimate purchase always includes keys. The Sandbox and GM key switches bypass the gate.

The first catalogue contains ten car and truck entries and five motorcycle entries. They share a set of original shapes with trim and performance differences. Location influences the starting mix. Some districts favour pricier cars and southern industrial areas favour pickups. Traffic can take them elsewhere. The playtest still has a fixed fleet and simplified neighbourhood weights.

**Punctures** affect individual wheels. An ordinary single hit begins at 32 PSI and empties a parked tyre in about 49 simulation seconds. Speed and repeat hits accelerate leakage. The display reads front left, front right, rear left, rear right, or front and rear on a bike. Damaged cars pull towards the softer side. Brake at a petrol pump and press **B** for a $35 repair.

**Police** remember the vehicle from a sighting or the moment a witness saw the incident. A confirmed vehicle stays hot for four simulation minutes from the last sighting. Its driver can attract renewed attention even after a search ends. Switch outside an officer's view to reduce recognition range. A close inspection, a witnessed change or a fresh crime can expose you. Watch the HOT and SWITCHED readouts. The current system uses vehicle identities and proximity, with fuller descriptions planned.

## When the other man is off duty

Press **P → 4** for the other man's activity. **Tab** puts you where he is. When free on foot in his home area, each man works through five local stops. Ray works the car lot, bowls, visits Bait & Ice and sees an adult escort at Palm Court. Kit works freight, checks the yard and marina, visits the inn and goes to the Blue Room strip club. These are simulated stops. They pay small wages for work and never spend the inactive man's money. Away from his district, parked, handling an existing job or under pursuit, he can stay put.

**J** accepts a lookout invitation while the offer is on screen. **N** declines or cancels. Walk to the gold ring on the map and stay together for four seconds to finish. Each man gets $45 and two trust points. Passing, missing the invitation or switching away costs nothing. There is no solo completion. A later offer can return. Outside the invitation prompt J still toggles rage.

Trust survives saving and has no timer. A partner who witnesses you hurting a contact you've unlocked loses three points of trust in you. The contact benefit is also lost. The current score is on **K**. The score records history for future choices.

**O** near either venue on foot shows the price. **1** confirms. **Esc** leaves for free. Walking past, switching men or declining a visit costs nothing. Visits use a private fade-out and refresh adrenaline. Both men can choose either venue.

| Venue | Cost | Contact |
| --- | ---: | --- |
| Palm Court, west of Bait & Ice | $40 | Vera can tip you off to a premium parked car. |
| Blue Room, west of East Quay marina | $15 | Len adds $25 to each subsequent chop sale. |

The contacts use the normal street simulation. If frightened, hurt or absent they may be unavailable. Each man unlocks his own benefits. No repeat payments are required to maintain them.

## Mud and heavy equipment

Two tracked machines are parked in the Everglades work area. **E** enters them. The **Terrapin dozer** uses **F** or left-click to lower or raise the blade. Drive with the blade down to scrape soft ground into a dirt path and collect spoil. Right-click dumps carried spoil in front of the machine. The **Gator excavator** must be nearly stopped. Aim with the mouse, press **F** or left-click to dig, and right-click to dump the bucket.

Soft ground is no longer just paint. Grass, dirt, gravel, sand and mud have different grip. Rain makes unpaved surfaces worse. Repeated tyre passes leave persistent ruts and compaction. Deep excavations and large piles can stop ordinary vehicles; tracked machinery tolerates rougher cuts. Terrain deformation is sparse and only stored where the world has actually been disturbed.

## Air travel

Use **K → H** to locate a pad. Stand near it on foot with no active case. Press **K** and choose **5** for a scout helicopter, **6** for a faster utility helicopter or **7** for a twin prop. Four pads are built in. The editor can add more.

**W/S** controls speed, **A/D** turns, **Space** brakes, **M** toggles the map and **E** lands at low speed. Helicopters need clear ground. The twin prop needs a pad and keeps moving. This early flight mode pauses street simulation. Manual saves are disabled in flight. Closing in the air returns you to the departure point before saving.

## World builder

Press **F12** during normal play. This pauses the world and opens a separate editable layer. Select a brush by clicking its name or scrolling. Pan with WASD, hold Shift for speed, left-click to place and right-click to erase. The grid is 32 units. **1–4** select Paint, Select, Line and Box. A complete line or box is one operation. **U** undoes and **R** redoes up to 64 operations.

Select an object to nudge it with the arrow keys, duplicate it with **D** or delete it with **X**. Use **L/H** to choose and hide a layer; hidden layers are locked. **S** saves without closing. **V** playtests the draft and **F12** returns to the same editor session. **Enter** saves and leaves; **Esc** discards changes since the last save. **E** exports a plain-text copy to `~/Documents/ProjectVice/Peninsula-City.pvmap`.

The working layer is `sunshine10.pv.world` beside the game save. World edits persist across new games. Back up or export substantial passes. The editor holds up to 20,000 objects. See the [complete builder guide](WORLD-BUILDER.md).

Grass, sand, tarmac, paving, palms, bushes, flowers, crates, benches and lamps are visual props. The dealer, chop shop and helipad brushes create real service points. Terrain brushes currently paint over the existing map. They do not change shorelines, building collision or traffic lanes.

GM switches act immediately, independently of the draft. **G** toggles invincibility and **I** toggles master keys. **T** teleports the active man to a clear cursor position on foot. The switches reset on restart. Teleportation changes your actual position and follows normal game saves. Switch GM powers off before playtesting progression.

## Saves

Mud & Steel uses sunshine9.pv. Earlier prototype saves remain separate.
