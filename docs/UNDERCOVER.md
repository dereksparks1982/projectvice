# Plain Clothes • Field guide

This guide covers v0.0.4. For the current save format, apartment, car purchases and editor, see [Spare Keys](SPARE-KEYS.md).

[Controls](../README.md#controls) · [Development roadmap](../ROADMAP.md)

## Pick a start

A clean install starts in Undercover. Ray's handler tells him to keep the badge in his pocket. He's standing at the back of a blue Marlin in Bayfront. He has fists selected. Scroll one step down for his pistol, again for the baton. Kit starts at East Quay. **Tab** switches partners. Wanted status, equipment, cash, bank balance and adrenaline belong to each separately.

An old playtest resumes with its weapons unlocked. **Esc → N → Enter** starts Undercover from scratch. **Esc → N → S** starts Sandbox. Either new game will replace your one slot when you save or quit. To keep the previous run, close the game and use this command first.

```bash
cp -i "${XDG_DATA_HOME:-$HOME/.local/share}/projectvice/slot01.pv" "${XDG_DATA_HOME:-$HOME/.local/share}/projectvice/slot01.before-new-game.pv"
```

The first time an older slot loads at startup the game also preserves it as `slot01.pv.pre004`. Keep that file for rollback. **F5** saves. **F9** reloads. Closing the window saves the current game.

## Money and weapons

| On the pavement | What to do |
| --- | --- |
| Green cash bundle | Walk within 34 world units. Your wallet increases automatically, even if you leave the gun. |
| Gold weapon | Get within 48 units on foot. Read the name and press **F** once to take that weapon, equip it and add a magazine. |
| Several weapons | The nearest reachable one is offered first. Press **F** again for the next one. |
| Car, motorcycle or boat | No automatic money. **F** stays available for vehicle interactions. Get off or out to take the loot. |

Drops last 45 seconds. A wall or closed door blocks collection. Loose cash and a weapon at the same spot survive independently across save and reload. Robbery proceeds, jobs and salvage pay directly.

**Q** opens the wheel. Scroll through carried weapons or click a category and item. At a **$** counter choose **F → 4** to buy permanent access to another weapon. Stand behind your personal car and press **L**. Click a weapon to move it between the boot and the gear you carry. Press **Esc** to close. **C** cycles four outfits at the same spot. **P → 6** brings an unoccupied personal car to a clear spot nearby when you have no stars. It also recovers wrecks.

**P → 7** banks up to $100. **P → 8** withdraws up to $100. Death sends you to a clinic and costs $20–$80 from your pocket, limited by what you carry. Arrest returns your property and cash at the precinct after a brief booking. Either outcome forfeits an undelivered jewel bag. Savings and weapon ownership survive both.

## The radio goes quiet

If an officer sees a crime, that officer can respond straight away. Otherwise watch for **CALL**. A witness has to reach a phone and finish dialling. A clerk can call at the till. An unfinished call times out after 13 seconds. A silent alarm at a service station or Mercer Jewels reports the incident directly.

Once a report is in, dispatch normally takes 12, 19, 27, 36 or 42 seconds depending on the area. Patrols still have to travel. A passing officer who spots you close to the reported scene can cut that wait short. An isolated shot can go entirely unreported.

| Stars | What to expect | Time out of sight |
| --- | --- | --- |
| 0 | Blocking a patrol's lane can bring a warning, then a conversation. Move on before it escalates. | — |
| 1 | One unit requested. Stop and talk, surrender or escape. | 35 seconds |
| 2 | Two units. Surrender or escape. | 1 min 15 sec |
| 3 | Officers open fire. Surrender disabled. | 2 min 30 sec |
| 4 | Four units requested and faster pursuit. | 4 min 30 sec |
| 5 | Five units requested. Long search. | 8 min |
| 6 | Six units requested. Highest road response. | 13 min |

These are simulation times after dispatch or the last sighting. Focus slows the clock and menus pause it. A fresh sighting updates the search point and restarts the clock. Units are shared between both cases. Rain reduces their sight range.

At a roadside conversation use **1** to cooperate, **2** to try talking once, **3** to offer $50, **4** to flash Ray's badge or **5** to insult the officer. Temperament matters. A refused bribe raises the case to two stars. Showing the badge in public can increase Ray's exposure. This is recorded for future story consequences.

At one or two stars stop in view of a patrol on land and press **X**. Move to resist. Officers have to get close and stay there to finish the arrest. Watch the bar under the stars. Voluntary surrender takes about two seconds in reach. Otherwise the officer needs ten seconds at one star or 3.4 seconds at two.

## Try Mercer Jewels

1. From Last Frame, go west one block on the same street. Look for **J** on **M**. Cross the north pavement and walk through the south entrance.
2. Press **F** at the left display. Your bag and a two-star alarm appear. Run, stay or duck into the tiled room in the north-east corner.
3. Step just inside, clear of the threshold, and press **F** to close the door. The red cross inside is a medicine cabinet. **F** restores up to 25 health. It takes three minutes to restock.
4. Listen to dispatch. If officers saw you enter the room they can follow the last sighting. If you slipped away unseen they search the shop around the case. Wait for them to leave before opening up.
5. With the bag, **M** marks **A** at the precinct south of Last Frame and **B** at the tow yard across the bridges. Get out and use **F**. Logging evidence pays $300 and lowers exposure. The fence pays $750. Handing over the bag does not erase a pursuit.

Try the job again with the door open. The difference is in what the officers can actually see.

## Other things to try

- **Z** toggles slow motion while aiming or driving. **J** toggles rage for stronger melee and reduced incoming damage. Each partner has one recovering adrenaline bar shared by both abilities.
- Ride a civilian motorcycle outside Mercer or look for a police model south of Last Frame. Steer with WASD or hold right mouse to drive toward the pointer. Left mouse brakes; mouse side button 1 fires. Heavy weapons and throwables require getting off the bike.
- A ripe coconut near a junction palm restores up to ten health with **F**. A clinic can restore full health. There is no hunger clock.
- Listen near a group on the pavement, then walk away. Nearby English lines pan and fade. Walls muffle them. Dispatch stays centred. **Y** mutes voices while keeping captions and effects. **V** toggles all sound. The speech bank covers selected dialogue. Some prompts are text-only.
