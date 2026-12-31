# Pen City after dark

[Project Vice](../README.md) · [Roadmap](../ROADMAP.md)

Design proposal for the first neighborhood. All names and numbers here are working choices. The aim is to give two players who start on the same corner different stories to tell.

## Tone and relationship contract

The target is a grounded, bleak crime story with dry humor and morally gray people. The visual language stays original: compact top-down pixel art, readable cars and dense streets, without copying another game's characters, maps, vehicles, logos or interface. Violence is a player choice, not a morality score. Police react to evidence, witnesses and what they could actually know; the game should not add an arbitrary punishment meter for being ruthless.

Ray and Kit are ride-or-die partners with a lasting bond, but their relationship is open. Neither has to be exclusive, and adult encounters with other consenting adults are optional. There is no relationship meter, jealousy timer, fidelity quiz, passive decay or required romantic subplot. A private encounter can stay private; the game does not force a confession or assume either partner would care. Only characters who actually learn something can react, and the player can ignore the whole social layer without losing progress.

Bars, casino visits and adult sex workers are part of the world as voluntary activities, not rewards gated behind a romance track. Keep sexual encounters non-graphic and consensual. Do not force a pregnancy, baby, custody or separation arc onto the partners.

## A night at Last Frame Lanes

At closing time a tow truck pulls out of the bowling alley with a sedan on the hook. A man in rental shoes runs after it, shouting that his brother is still in the back. The desk clerk shouts after him about the shoes.

The truck has a destination. The man has a problem. Nobody is waiting for the player to accept a mission.

| What the player does | What the world does | What might come back later |
| --- | --- | --- |
| Offers a ride | The man climbs in. Catch up and he recognizes the wrong plate. | His own car is still outside the alley. The driver now has a story about him. |
| Follows quietly | The truck reaches an impound yard. The passenger wakes up and walks out under his own steam. | A local call-in show gets two incompatible accounts. |
| Steals the tow truck | Ordinary witnesses and police rules apply. The person in the sedan reacts to the new driver. | The tow operator remembers the theft, even if the police lost sight of it. |
| Keeps bowling | The people outside resolve the incident while the game continues. | The following evening the desk has a handwritten sign about a deposit on rental shoes. |

The first two rows describe different possible versions of the incident. Choose the truth when the event starts. If the player checks the plate, follows, then offers a ride, those actions must all agree with the same facts. Never change the answer to force a joke.

### How to make that work

1. **Pick a situation.** Check the neighborhood, time, weather, recent incidents, available people and vehicles. Reserve real participants by stable ID. If an actor is busy or the route is blocked, choose another event or stay quiet.
2. **Let the player notice.** Use headlights, a chase on foot, a voice line, or a crowd looking the wrong way. Offer captions and visual equivalents for sound cues. No glowing circle or compulsory call.
3. **Run ordinary game rules.** Actors use the same doors, traffic, cars, police and collision rules as everyone else. Track what each person could actually see or hear.
4. **Keep time when the camera leaves.** Store the current stage, destination, next decision time, participants and facts. Resolve low-detail travel on the game clock. Reconstruct the same people on return. Never give a car to two events.
5. **Record consequences once.** Save who knows what, who owes a favor, property changes, injuries and the incident outcome. The radio gets only public facts or clearly attributed rumors. A follow-up reads that record before it can appear.

**First tuning proposal.** Keep one major live incident within earshot at a time. Allow ordinary city activity to continue. Give each event family a cooldown, suppress repeats until eligible alternatives have appeared, and let rare stories stay rare. A unique character cannot introduce themselves twice. Save the selection history so reloading does not immediately reroll the street.

## Street stories: ambient opportunities

The city should create worthwhile distractions while the player is already going somewhere else. These are **not missions waiting to be accepted**. They are ordinary people and vehicles doing things for their own reasons, using the same traffic, combat, police, property and persistence rules as the rest of the world.

A typical street story can begin with nothing more than a suspicious-looking car. The player may follow it, ignore it, try to steal it, call the police, or stumble across the aftermath later. The game does not announce the correct choice because there is no required choice.

**Carrier vehicles.** Some persistent vehicles can be assigned a purpose, destination, occupants and boot contents before the player notices them. A smuggler's lowrider might be carrying cocaine from a dock to a dealer; a burglar's wagon might contain stolen televisions and jewellery; a corrupt official might have cash and documents; most ordinary cars contain ordinary rubbish. Cargo belongs to that exact vehicle until somebody moves, sells, seizes or destroys it.

**Intervention.** If the player interferes, the actors react according to who they are. They may flee, threaten, fight, abandon the vehicle, call allies or surrender. A wreck does not magically delete the cargo. Opening the boot after a chase can reveal whatever was already there. Police, rival crews and bystanders use the same witness and pursuit rules as they would anywhere else.

**No forced escalation.** If the player sees suspicious activity and keeps driving, the event continues without them. The delivery can succeed, another crew can steal it, police can stop it, or nothing dramatic may happen at all. The world should not punish the player for refusing the distraction.

**Follow-on consequences.** Taking valuable cargo can create later opportunities without converting the original event into a formal mission. A fence may offer to buy it, the original crew may search for it, a contact may hear about the incident, or a newspaper may report a version of what happened. These callbacks must come from the recorded outcome, not from a scripted assumption that the player participated.

The important design rule is simple: **the interesting thing existed before the player touched it**.

### Starter encounters

| Situation | How the player notices | A persistent consequence |
| --- | --- | --- |
| Last Frame | A man in bowling shoes chases a tow truck | The alley changes its rental policy |
| The Fare | Two strangers at a taxi stand both claim to have booked the same cab | A missed hearing costs a local business its liquor license |
| Dead Air | A pirate radio host mentions the exact car passing the booth | The host recognizes the car next time, even with a different driver |
| High Water | A stallholder on the flooded causeway is arguing with a man selling boat rides | A new ferry service may survive the flood |
| The Witness | A bank customer follows a fleeing robber while loudly giving a radio interview | A mistaken description can implicate a completely unrelated driver |
| Room 12 | A motel guest is auctioning off the contents of a room that is still occupied | The actual tenant later tries to recover a particular item |
| Loaded Lowrider | Two armed men in a distinctive lowrider are making a nervous cross-town run | The exact car, cargo and surviving crew can reappear later |

Only **Last Frame** is required for the first playable milestone. The others are candidates for expansion.

## Friends you choose to call

A stranger can become a recurring acquaintance through ordinary play. A friend has favorite activities, personal history, a useful favor and a reason to be somewhere when the player is absent.

| Proposed friend | Favorite outing | What changes over repeated outings | Earned favor |
| --- | --- | --- | --- |
| Jo, night-shift cabbie | Bowling | Starts keeping a scorecard, introduces a rival, eventually invites the player into a doubles match | A ride for the player and a stranded companion |
| Vera, garage owner | Pool | Backs the player against a regular, later asks for a rematch | Recovers a previously owned vehicle left across town |
| Cal, radio producer | Darts or live music | Shares increasingly embarrassing unused local advertisements | A tip about an unusual event in a district the player rarely visits |

**Proposed first test.** After three completed bowling outings with Jo, even three losses, unlock the ride. Give each outing new conversation. One completed outing earns credit once. Restarting the lane or reloading the final frame cannot award a second outing. Allow a quick game and a full match.

- Initiate plans from the phone or meet people at their usual venues. Decline, leave, stay out all night or mute social invitations without losing standing. No passive friendship decay.
- Dates and hookups follow the same principle. No curfew, jealousy timer, obligatory errands or relationship meter to maintain.
- People can remember a direct betrayal. A missed call never counts as one.
- Every important story destination remains reachable without a friend. Favors create useful shortcuts, fresh opportunities and different dialogue.
- Keep named characters consistent across encounters, outings and the main story. A contact who is unavailable cannot simultaneously pick up the phone and arrive in a taxi.

## The long tail

Mix ordinary street life, short incidents, returning strangers and mysteries that may last an entire playthrough. Use the same world rules for each. The player may witness a robbery without participating, find their own car being stolen, give a ride to a stranger, find an abandoned car with money in it, or hear a payphone ringing on a deserted pier.

Give the city a few secrets with no checklist. A radio signal only audible near certain islands, a recurring stranger outside unrelated properties and a missing resident living under a new name are possible threads. Place enough independent clues that losing one lead does not require reloading. Leave some questions open.

A writer records the conditions, cast, facts, visible clues, choices, unattended outcome, cooldown, consequences and possible callbacks for each encounter. Count a second encounter only if it changes what the player can discover or do. A new paint color on the tow truck is a variation.

**Example test for the ringing phone.** A caller asks if the ferry has left. The player can answer, hang up, ignore it or check the pier. A delayed ferry changes the honest answer. Whoever waits for the boat must still be in the right place after a save and reload. Later, a local bulletin can reveal why the question mattered.

## Playtest questions

- Can a newcomer discover an incident without a marker, understand it with sound off and walk away freely?
- If the player interrupts an event in an unexpected way, does the city keep running?
- Does a return after saving, leaving the district and advancing time preserve the same facts?
- Can a player who skips every date and outing finish the story? Can another keep bowling with the same friend and hear something new?
- Can someone tell a funny or unsettling story from an evening when they never opened the mission list?
