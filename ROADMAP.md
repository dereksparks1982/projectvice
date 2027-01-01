# RACE AND CHASE 9
## Complete Development Roadmap

**A living crime world. Every system connected. Every decision matters.**

---

# 1. PROJECT OVERVIEW

Race and Chase 9 is an original, top-down, open-world crime sandbox inspired by the atmosphere, freedom and gameplay depth of classic Grand Theft Auto games.

The game is moving to **Peninsula County in the 1980s**, a fictional coastal county. The Florida Keys inspire its geography, not its name, borders or history.

## Current creative direction

This direction supersedes earlier regional names and historical settings. Aim for original 1980s coastal crime satire: neon signs, bold silhouettes, nightlife and irreverent humour. Keep the mangroves, islands and long bridges. Let Pen City have elevated trains, Art Deco towers, clubs, newspaper offices and a busy working waterfront. Period character matters more than reproducing any real city.

- **Editor first:** start with terrain and water. Supply period construction sets, interiors, vehicles, storefront lettering, street furniture and lighting as optional catalogue items. Never regenerate a player's neighbourhoods.
- **Street life:** use blue, New York-inspired public phone booths as landmarks. Let players call a cab, contact an informant or pick up work. A ringing phone should offer an unexpected lead that the player can ignore.
- **Buildings:** show roofs from outside and reveal only the occupied building on entry. Develop locks, keys, room assignments and reusable furnished blueprints.
- **Controls:** **E** talks, answers and activates. **F** crosses a doorway or gets into or out of a vehicle.
- **Period pass:** adapt vehicles, clothes, police equipment, radio, advertising and businesses to the 1980s. Existing campaign assets are not a finished period conversion.

The player experiences the world through two protagonists:

- **Ray:** A male undercover police officer with a working-class background, operating inside the criminal world of Peninsula County.
- **Kit:** A female local woman from an affluent family, born in Peninsula City, rebellious and connected to people from many different walks of life.

The player can control either character independently or work with both together.

Race and Chase 9 is intended to be a living world rather than simply a sequence of missions. Businesses operate, criminals conduct their affairs, police investigate, residents follow routines, and the consequences of player actions remain in the world.

The game is being developed around a custom engine and a modular system architecture.

## Core principles

1. One persistent open world.
2. Two independent protagonists.
3. Player freedom and meaningful consequences.
4. Independent criminal, commercial and social systems.
5. A believable fictional coastal setting with its own history.
6. A world that continues operating outside missions.
7. Modular development through independent plugins.
8. Support for future community-created modifications.
9. No unnecessary hand-holding or tedious domestic chores.
10. A complete, playable game rather than a collection of disconnected demonstrations.

---

# 2. MODULAR GAME ARCHITECTURE

## The base game and plugin system

Every major gameplay system must be treated as an independent mod or plugin.

The base game provides the engine, world, characters and shared functionality. Additional systems are developed separately and plugged into the game as they are completed.

This is a fundamental development requirement.

We should not build every feature directly into one enormous collection of interconnected source files.

Instead, we establish the base game and build additional systems as independent modules.

### Base game responsibilities

The base game provides:

- Custom game engine.
- Rendering and world simulation.
- Map and environment loading.
- Character movement and controls.
- Ray and Kit character framework.
- NPC framework.
- Vehicle framework.
- Police framework.
- Inventory and equipment framework.
- Dialogue and interaction framework.
- Mission framework.
- Economy and money framework.
- Audio and radio framework.
- Save and load system.
- Input and controller support.
- Plugin manager.
- World editor.
- Shared APIs for plugin communication.

The base game should contain the functionality that other systems need to use.

### Plugin responsibilities

Each additional system is developed as a separate plugin.

A plugin can introduce its own:

- Gameplay mechanics.
- NPCs and character relationships.
- Missions and events.
- Businesses and locations.
- Vehicles and equipment.
- Dialogue and interactions.
- Configuration files.
- Art, audio and other assets.
- Persistent data and save information.
- User interface elements.

Plugins should use the base game's existing functionality whenever possible rather than duplicating it.

For example, a criminal organisation plugin should use the existing NPC, police, vehicle, inventory and mission systems.

### Proposed directory structure

    Race and Chase 9/
    |
    |-- BaseGame/
    |   |-- Engine/
    |   |-- Rendering/
    |   |-- World/
    |   |-- Characters/
    |   |-- NPCs/
    |   |-- Vehicles/
    |   |-- Police/
    |   |-- Missions/
    |   |-- Economy/
    |   |-- Inventory/
    |   |-- Dialogue/
    |   |-- Audio/
    |   |-- SaveSystem/
    |   |-- WorldEditor/
    |   |-- PluginManager/
    |   |-- PluginAPI/
    |
    |-- Plugins/
    |   |-- ProstitutionRing/
    |   |-- DrugTrade/
    |   |-- GangSystem/
    |   |-- RobberySystem/
    |   |-- BusinessSystem/
    |   |-- StreetRacing/
    |   |-- Aviation/
    |   |-- MarineActivities/
    |   |-- DatingAndSocial/
    |   |-- CriminalOrganisations/
    |
    |-- Mods/
    |   |-- Community/
    |
    |-- Assets/
    |
    |-- Saves/
    |
    |-- Config/

This is the proposed logical structure. Exact source-code organisation can evolve as the engine develops.

## Plugin manager

The base game needs a dedicated plugin manager.

It must support:

- Discovering installed plugins.
- Loading plugins when the game starts.
- Enabling and disabling individual plugins.
- Checking plugin compatibility.
- Checking required dependencies.
- Detecting missing files and assets.
- Preventing incompatible plugins from loading.
- Reporting plugin errors.
- Managing plugin configuration.
- Registering plugin content with the game.
- Saving plugin-specific data.

A plugin should not need to be rewritten every time another unrelated plugin is added.

## Plugin API / SDK

The base game must establish a common Plugin API early in development.

This provides standard connections between plugins and the base game.

Examples include:

- Registering NPCs.
- Creating missions.
- Adding locations.
- Registering businesses.
- Creating vehicles.
- Adding interactions.
- Registering dialogue.
- Accessing police responses.
- Accessing the economy.
- Registering events.
- Saving and loading plugin data.
- Adding interface elements.

Plugins should communicate through approved interfaces and shared events rather than directly modifying unrelated systems.

## Plugin dependencies and compatibility

Each plugin must declare:

- Plugin name.
- Version.
- Required game version.
- Required plugins.
- Optional plugins.
- Dependencies.
- Assets and resources.
- Configuration requirements.

The game should warn the player when a required dependency is missing or when two plugins are incompatible.

## Independent plugin data

Each plugin should own its own configuration and persistent gameplay data.

For example, disabling the Street Racing plugin should not erase the player's money, vehicle ownership or unrelated criminal progress.

The save system must distinguish between base-game information and plugin-specific information.

If a plugin is temporarily disabled, its save data should be preserved.

The game should also handle missing plugins safely when loading a saved game.

## Third-party mod support

The long-term goal is to let other developers create their own plugins.

The Plugin API should eventually be documented and released as a Race and Chase 9 SDK.

This creates the possibility of community-created:

- Criminal organisations.
- Businesses.
- Missions.
- Vehicles.
- Maps.
- Characters.
- Weapons and equipment.
- Gameplay systems.
- Radio stations.
- Entire new activities.

The game should be designed with this possibility in mind from the beginning.

---

# 3. WORLD AND SETTING

## Peninsula County, the 1980s

The county draws on coastal Florida, with a fictional geography and city plan.

The setting should capture the atmosphere of the period through architecture, vehicles, music, clothing, businesses, law enforcement and local culture.

### Main regions

- Peninsula City.
- Port Lucero.
- Bayfront.
- East Quay.
- Grand Palm.
- Nettle Key.
- Southern wetlands.
- Outer islands.
- Marathon Sound.
- Cypress back roads.

### Peninsula City

The primary urban centre.

It contains:

- Downtown business district.
- Residential neighbourhoods.
- Poorer working-class districts.
- Wealthy neighbourhoods.
- Hotels and entertainment districts.
- Industrial areas.
- Shopping areas.
- Police stations.
- Hospitals.
- Garages.
- Nightclubs.
- Restaurants.
- Waterfront areas.

### Port Lucero

A working port and industrial district.

Includes:

- Commercial docks.
- Warehouses.
- Shipping businesses.
- Fishing operations.
- Freight yards.
- Boat services.
- Criminal activity.
- Waterfront employment.

### Grand Palm

An affluent district with expensive homes, exclusive clubs, hotels and wealthy residents.

### Southern wetlands

A large rural and wilderness region with:

- Back roads.
- Small settlements.
- Fishing locations.
- Remote properties.
- Airstrips.
- Wildlife.
- Hidden locations.
- Criminal activity.

### Islands and coastal regions

The coastal regions should include:

- Islands.
- Bridges.
- Marinas.
- Beaches.
- Fishing communities.
- Resorts.
- Small settlements.
- Boating routes.
- Ferry services.

The county should feel geographically connected rather than like separate disconnected maps.

---

# 4. THE TWO PROTAGONISTS

## Ray

Ray is a male undercover police officer.

He comes from a working-class background and is originally from a smaller town.

He operates in Peninsula City while investigating organised crime.

His life involves maintaining his cover, building criminal contacts, following police instructions and deciding how far he is willing to go to complete an investigation.

Ray's gameplay includes:

- Undercover investigations.
- Criminal contacts.
- Police assignments.
- Informants.
- Evidence gathering.
- Surveillance.
- Arrest opportunities.
- Corrupt police encounters.
- Maintaining his cover.
- Personal relationships.
- Independent criminal opportunities.

Ray must balance his responsibilities to law enforcement against the opportunities and dangers of the criminal world.

## Kit

Kit is a woman born in Peninsula City.

She comes from an affluent family but has a rebellious personality and knows people who operate outside respectable society.

She has her own money, vehicle, equipment, contacts, work opportunities and personal life.

Kit is not simply Ray's companion. She is a fully playable protagonist with her own story and motivations.

Her gameplay includes:

- Local criminal contacts.
- Business opportunities.
- Social relationships.
- Independent missions.
- Criminal investigations.
- Personal rivalries.
- Driving and vehicle activities.
- Access to wealthy and working-class circles.
- Independent choices and consequences.

## Character switching

The player can switch between Ray and Kit.

Each character maintains separate:

- Position.
- Money.
- Equipment.
- Inventory.
- Relationships.
- Wanted status.
- Criminal reputation.
- Adrenaline.
- Personal activities.
- Mission progress where appropriate.

The inactive character can continue living independently through the game's character and NPC simulation systems.

## Cooperative character mechanics

When both characters are together, the player can issue companion commands:

- Follow.
- Wait.
- Cover.
- Drive.
- Meet up.
- Split up.
- Call for help.

One character can drive while the other aims.

The characters can work together, disagree, betray one another or develop different loyalties.

Their relationship must reflect the player's decisions.

## Character death and captivity

Character death should have meaningful consequences.

In standard mode, hospital recovery and other appropriate systems can allow the game to continue.

Hardcore mode can use permanent death.

If one protagonist dies, the surviving character can continue the campaign with altered dialogue, opportunities and relationships.

If both die in Hardcore mode, the playthrough ends.

Captivity is another possible gameplay state. The other protagonist may attempt a rescue.

Even if both characters are captured, the game should provide a difficult escape opportunity rather than automatically ending the playthrough.

---

# 5. CRIME AND CRIMINAL ORGANISATIONS

Criminal activity should exist throughout the county.

The criminal world should contain independent organisations, rivalries, alliances, businesses and individuals.

Criminal organisations should not simply stand around waiting for the player.

They should conduct their own activities and respond to changes in the world.

Potential criminal activities include:

- Robbery.
- Burglary.
- Vehicle theft.
- Smuggling.
- Drug trafficking.
- Gambling.
- Extortion.
- Protection rackets.
- Fraud.
- Illegal businesses.
- Organised prostitution.
- Corruption.
- Fencing stolen property.

Criminal organisations should have:

- Leadership.
- Members.
- Territory.
- Businesses.
- Finances.
- Relationships.
- Rivals.
- Internal disputes.
- Police attention.
- Independent activities.

The player can become involved with these organisations through Ray, Kit or both.

---

# 6. POLICE AND LAW ENFORCEMENT

Police activity is a major part of the world simulation.

The game should include:

- Patrol officers.
- Detectives.
- Traffic enforcement.
- Police dispatch.
- Investigations.
- Vehicle searches.
- Foot pursuits.
- Roadblocks.
- Witness reports.
- Vehicle plate alerts.
- Criminal intelligence.
- Corrupt officers.
- Undercover operations.

## Wanted system

The game uses a six-star wanted system.

Police response should become more serious as the player's criminal activity escalates.

The response should involve more than simply spawning additional police vehicles.

Police should communicate, investigate, search areas and react to evidence and witness reports.

## Special response units

SWAT and higher-level specialist response units should be available for extreme situations.

These are law-enforcement gameplay systems, not map locations or military bases.

The player should be able to encounter different levels of police response depending on the severity of the situation.

---

# 7. WORLD SIMULATION AND NPCs

The county should operate independently of the player.

NPCs should have:

- Names and identities.
- Occupations.
- Homes.
- Routines.
- Relationships.
- Money.
- Personal interests.
- Vehicles.
- Daily activities.
- Reactions to events.

The world should include workers, business owners, criminals, police officers, residents, tourists and other characters.

NPCs should remember important interactions where appropriate.

Businesses should open and close according to their schedules.

Vehicles should travel throughout the county.

Criminal groups should conduct activities independently.

Police should investigate reported crimes.

Events should continue even when the player is elsewhere.

The existing random encounter and Street Stories systems should be expanded through this framework.

---

# 8. VEHICLES, AVIATION AND MARINE GAMEPLAY

Vehicles are an important part of Race and Chase 9.

The game should support:

- Cars.
- Trucks.
- Motorcycles.
- Commercial vehicles.
- Emergency vehicles.
- Boats.
- Aircraft.

Vehicle ownership, storage, damage, repair, fuel and persistence should be supported.

The player should be able to purchase, steal, store and customise vehicles where appropriate.

## Aviation

Aviation gameplay should include:

- Small aircraft.
- Larger aircraft.
- Airports.
- Airstrips.
- Helipads.
- Aircraft ownership.
- Aircraft storage.
- Flight activities.

The world should include both a major airport and smaller aviation facilities.

## Marine gameplay

The coastal setting should support:

- Boats.
- Fishing.
- Marinas.
- Docks.
- Ferries.
- Salvage.
- Coastal travel.
- Water-based criminal activities.

Weather and storms should influence the environment and certain activities.

---

# 9. ECONOMY AND BUSINESSES

The economy should connect to the rest of the world.

The player should be able to earn and spend money through legitimate and criminal activities.

Potential systems include:

- Employment.
- Business ownership.
- Vehicle purchases.
- Property.
- Restaurants.
- Nightclubs.
- Garages.
- Hotels.
- Gambling.
- Deliveries.
- Fares.
- Criminal enterprises.

Businesses should have operating hours, employees, customers and financial activity.

The economy should be shared through the base game so that plugins can add their own businesses and financial activities without duplicating the underlying money system.

---

# 10. SOCIAL LIFE AND RELATIONSHIPS

Race and Chase 9 should include optional social gameplay.

The player can develop friendships, romantic relationships, rivalries and personal connections.

These relationships should influence dialogue, opportunities and character behaviour.

Potential activities include:

- Restaurants.
- Bars.
- Nightclubs.
- Bowling.
- Social visits.
- Dating.
- Entertainment.
- Local events.
- Personal favours.

Relationships should be optional and should not become a collection of repetitive domestic chores.

---

# 11. RADIO, MUSIC AND AUDIO

The radio system should support multiple stations and music styles appropriate to the 1980s.

Stations should have their own identities, presenters, advertisements and programming.

Potential station types include:

- Rock.
- Disco.
- Soul.
- Funk.
- Country.
- Latin.
- Talk radio.
- News.
- Police radio.

The audio system should also support:

- Vehicle audio.
- Environmental sound.
- NPC dialogue.
- Police dispatch.
- Radio advertisements.
- Mission-specific audio.
- Plugin-registered audio content.

Plugins should be able to add radio stations without changing the base radio system.

---

# 12. WEATHER AND ENVIRONMENT

The environment should contribute to the atmosphere and gameplay.

Potential conditions include:

- Sunshine.
- Rain.
- Heavy rain.
- Thunderstorms.
- Tropical storms.
- Fog.
- Nighttime conditions.

Weather can influence visibility, traffic, NPC behaviour, aviation and marine activities.

The county should have a believable day-and-night cycle.

---

# 13. WORLD EDITOR

Race and Chase 9 should include an accessible in-game world editor.

The editor should allow the player or developer to modify the actual game world.

Planned capabilities:

- Place and remove objects.
- Edit roads.
- Create buildings and locations.
- Adjust terrain.
- Place NPCs.
- Place vehicles.
- Create spawn points.
- Create mission locations.
- Configure world events.
- Undo and redo.
- Save and load maps.
- Export `.pvmap` files.
- Test changes immediately.

The editor should have a visible menu button so the player does not have to remember a keyboard shortcut.

The existing editor concept includes freezing gameplay while editing and allowing changes to be tested immediately.

---

# 14. GAMEPLAY PLUGINS

The following are proposed independent plugins.

Each should be developed separately and connected to the base game through the Plugin API.

## Plugin: Prostitution Ring

A standalone criminal enterprise and investigation system.

The plugin introduces an organised prostitution operation operating in Peninsula County.

Its world content can include:

- Nightclubs.
- Hotels.
- Apartments.
- Employees.
- Management characters.
- Criminal contacts.
- Financial records.
- Investigations.
- Missing-person cases.
- Corrupt police connections.
- Missions and branching outcomes.

The system should distinguish between consenting adult sex workers and individuals who are being exploited, threatened or coerced.

The gameplay should focus on organised crime, corruption, exploitation, investigation and player decisions rather than graphic sexual content.

### Character involvement

**Ray:** Investigates the organisation undercover, gathers evidence and discovers corruption within law enforcement.

**Kit:** Has local connections to the club and its employees. Her personal relationships can provide access to information and opportunities.

### Example plugin characters

- Victor Marlowe: Public-facing owner of the operation.
- Frank D'Angelo: Operations manager.
- Lorraine Bell: Senior employee with knowledge of the organisation.
- Detective Harold Briggs: Corrupt police detective.

### Example missions

1. A Friendly Introduction.
2. Under the Table.
3. The Missing Account.
4. The Other Side of Town.
5. The Books.
6. A Police Matter.
7. The Velvet Rope.
8. Everybody Has a Price.
9. No Way Out.
10. Closing Time.

### Branching outcomes

The player can expose the organisation, make a deal, sell information, protect individuals, cooperate with rival criminals or allow the operation to continue under new management.

The outcome should influence the county.

Businesses may close or change ownership, employees may relocate, police investigations may continue, rival factions may compete for territory and relationships may change.

The plugin should use the existing base-game systems for NPCs, missions, dialogue, police, businesses, money and save data.

It must not create separate replacements for those systems.

## Plugin: Drug Trade

A separate criminal economy system.

Potential features:

- Criminal suppliers.
- Buyers.
- Dealers.
- Distribution networks.
- Rival organisations.
- Financial transactions.
- Police investigations.
- Territory disputes.
- Missions and encounters.

The plugin should integrate with the existing economy, NPC and police systems.

## Plugin: Gang System

A dedicated organisation and territory system.

Features:

- Gang membership.
- Leadership.
- Rivalries.
- Alliances.
- Territory.
- Gang reputation.
- Recruitment.
- Independent gang activities.
- Gang-related missions.
- Changing relationships.

## Plugin: Robbery System

A separate system for criminal theft and robbery activities.

Potential content:

- Shop robberies.
- Residential burglaries.
- Vehicle theft.
- Business robberies.
- Jewellery theft.
- Random encounters.
- Police response.
- Evidence and witness systems.

## Plugin: Business System

Allows the player and NPCs to own and operate businesses.

Potential businesses:

- Restaurants.
- Bars.
- Nightclubs.
- Garages.
- Hotels.
- Shops.
- Entertainment venues.

The plugin should connect to the base economy and NPC systems.

## Plugin: Street Racing

Features:

- Street races.
- Racing contacts.
- Rival drivers.
- Wagers.
- Vehicle reputation.
- Race events.
- Police interference.
- Persistent racing rivalries.

## Plugin: Aviation

Features:

- Aircraft activities.
- Aircraft ownership.
- Flight missions.
- Aviation contacts.
- Airports and airstrips.
- Aircraft storage.
- Aviation-related criminal activities.

## Plugin: Marine Activities

Features:

- Fishing.
- Boat ownership.
- Marine transport.
- Salvage.
- Boat races.
- Coastal encounters.
- Marine criminal activities.

## Plugin: Dating and Social Life

Features:

- Social contacts.
- Friendships.
- Dating.
- Relationships.
- Social events.
- Character-specific interactions.
- Relationship consequences.

---

# 15. EXISTING GAMEPLAY AND DEVELOPMENT STATUS

The following is the known development inventory and should be checked against the current GitHub main branch before implementation planning.

| System | Known development position |
|---|---|
| County map | Existing southern mainland, Everglades, Keys and northern districts |
| Docks and boats | Existing marine content and coastal activities |
| Traffic | Existing traffic simulation |
| NPCs | Existing street characters and routines |
| Robbery | Existing petrol station robbery content |
| Story | Existing Mercer Jewels story device |
| Police | Existing patrols, dispatch, searches and wanted system |
| Characters | Ray and Kit switching and separate character data |
| Activities | Bowling, deliveries, fares and off-duty activities |
| Audio | Local speech bank, captions and dispatch |
| Vehicles | Garages and vehicle ownership |
| Aviation | Existing aircraft and helipad content |
| World editor | Existing F12 editor concept and map tools |

These are existing development references, not a claim that every feature is complete or production-ready.

The revised development process should audit the actual repository and classify every feature as:

- Complete.
- Partially implemented.
- Prototype.
- Planned.
- Needs repair.
- Needs integration.

The plugin architecture should be introduced without unnecessarily discarding working gameplay.

---

# 16. DEVELOPMENT ROADMAP

## Phase 1: Base Game Foundation

Establish the reliable foundation.

Priorities:

1. Stabilise the custom engine.
2. Establish the base-game directory structure.
3. Identify shared game systems.
4. Establish the Plugin Manager.
5. Define the Plugin API.
6. Establish plugin configuration and metadata.
7. Establish plugin dependency handling.
8. Establish plugin-specific save data.
9. Ensure the existing world loads correctly.
10. Preserve current working gameplay.

**Milestone:** The base game can load a simple independent test plugin.

## Phase 2: First Working Plugins

Develop several small plugins to prove the architecture.

Priorities:

1. Test NPC registration.
2. Test dialogue registration.
3. Test new locations.
4. Test mission registration.
5. Test plugin configuration.
6. Test enabling and disabling plugins.
7. Test persistent plugin data.
8. Test dependency checking.

**Milestone:** Multiple independent plugins can run together without interfering with each other.

## Phase 3: Core Gameplay Systems

Develop the major gameplay modules.

Priorities:

1. Criminal organisations.
2. Drug trade.
3. Robbery system.
4. Business system.
5. Street racing.
6. Aviation.
7. Marine activities.
8. Social and relationship systems.

**Milestone:** Major gameplay systems operate as independent modules.

## Phase 4: Story and Character Expansion

Expand Ray and Kit's individual campaigns and shared experiences.

Priorities:

1. Undercover investigations.
2. Criminal contacts.
3. Character-specific missions.
4. Joint missions.
5. Branching story outcomes.
6. Betrayal and loyalty.
7. Captivity and rescue.
8. Persistent character consequences.

**Milestone:** Both protagonists have meaningful independent and shared gameplay.

## Phase 5: Living County

Expand the simulation.

Priorities:

1. Independent NPC schedules.
2. Business activity.
3. Criminal organisation behaviour.
4. Police investigations.
5. Traffic and transportation.
6. Random encounters.
7. Persistent world events.
8. Weather and environmental interaction.

**Milestone:** Peninsula County feels active outside the player's immediate activities.

## Phase 6: World Editor and Modding

Expand the editor and community support.

Priorities:

1. Improve in-game editing.
2. Map creation and export.
3. Plugin SDK documentation.
4. Plugin examples.
5. Third-party plugin support.
6. Compatibility tools.
7. Community mod structure.

**Milestone:** Other developers can create and install compatible Race and Chase 9 plugins.

## Phase 7: Integration and Quality

The final stage focuses on making all systems work together.

Priorities:

1. Performance.
2. Save reliability.
3. Plugin compatibility.
4. NPC consistency.
5. Police consistency.
6. Mission stability.
7. World simulation stability.
8. User interface consistency.
9. Linux packaging.
10. Complete standalone testing.

**Milestone:** A reliable, expandable Race and Chase 9 release.

---

# 17. DEVELOPMENT RULES

These rules govern future development.

1. The base game is the foundation.
2. Every major new gameplay system is an independent plugin.
3. Establish shared APIs rather than creating duplicate systems.
4. Plugins must be independently configurable.
5. Plugins must declare dependencies.
6. Plugin-specific save data must be preserved.
7. Existing working features must not be casually removed.
8. New plugins must integrate with the living world.
9. The world editor remains part of the game.
10. Development must prioritise meaningful batches of work.
11. GitHub main remains the authoritative project version.
12. Local development should be synchronised from GitHub before building.
13. Planning documents do not authorise code changes or builds.
14. The established game layout should not be changed without an explicit request.
15. Every major development batch should deliver a meaningful improvement.

---

# 18. LONG-TERM VISION

Race and Chase 9 should become a complete, expandable crime-world platform.

The base game supplies the world, engine and shared systems.

Plugins provide the individual gameplay experiences.

The player should be able to expand the game without requiring the entire engine to be rewritten every time a new system is introduced.

The same architecture should eventually allow community developers to contribute their own content.

The ultimate goal is a persistent, interconnected coastal world where Ray and Kit live their own lives, criminal organisations operate independently, law enforcement responds dynamically and the player's actions permanently influence the county.

**RACE AND CHASE 9**

*One world. Two protagonists. Countless possibilities. Expandable by design.*# RACE AND CHASE 9
## Complete Development Roadmap

**A living crime world. Every system connected. Every decision matters.**

---

# 1. PROJECT OVERVIEW

Race and Chase 9 is an original, top-down, open-world crime sandbox inspired by the atmosphere, freedom and gameplay depth of classic Grand Theft Auto games.

The game takes place in fictional Peninsula County in the 1980s.

The player experiences the world through two protagonists:

- **Ray:** A male undercover police officer with a working-class background, operating inside the criminal world of Peninsula County.
- **Kit:** A female local woman from an affluent family, born in Peninsula City, rebellious and connected to people from many different walks of life.

The player can control either character independently or work with both together.

Race and Chase 9 is intended to be a living world rather than simply a sequence of missions. Businesses operate, criminals conduct their affairs, police investigate, residents follow routines, and the consequences of player actions remain in the world.

The game is being developed around a custom engine and a modular system architecture.

## Core principles

1. One persistent open world.
2. Two independent protagonists.
3. Player freedom and meaningful consequences.
4. Independent criminal, commercial and social systems.
5. A believable fictional coastal setting with its own history.
6. A world that continues operating outside missions.
7. Modular development through independent plugins.
8. Support for future community-created modifications.
9. No unnecessary hand-holding or tedious domestic chores.
10. A complete, playable game rather than a collection of disconnected demonstrations.

---

# 2. MODULAR GAME ARCHITECTURE

## The base game and plugin system

Every major gameplay system must be treated as an independent mod or plugin.

The base game provides the engine, world, characters and shared functionality. Additional systems are developed separately and plugged into the game as they are completed.

This is a fundamental development requirement.

We should not build every feature directly into one enormous collection of interconnected source files.

Instead, we establish the base game and build additional systems as independent modules.

### Base game responsibilities

The base game provides:

- Custom game engine.
- Rendering and world simulation.
- Map and environment loading.
- Character movement and controls.
- Ray and Kit character framework.
- NPC framework.
- Vehicle framework.
- Police framework.
- Inventory and equipment framework.
- Dialogue and interaction framework.
- Mission framework.
- Economy and money framework.
- Audio and radio framework.
- Save and load system.
- Input and controller support.
- Plugin manager.
- World editor.
- Shared APIs for plugin communication.

The base game should contain the functionality that other systems need to use.

### Plugin responsibilities

Each additional system is developed as a separate plugin.

A plugin can introduce its own:

- Gameplay mechanics.
- NPCs and character relationships.
- Missions and events.
- Businesses and locations.
- Vehicles and equipment.
- Dialogue and interactions.
- Configuration files.
- Art, audio and other assets.
- Persistent data and save information.
- User interface elements.

Plugins should use the base game's existing functionality whenever possible rather than duplicating it.

For example, a criminal organisation plugin should use the existing NPC, police, vehicle, inventory and mission systems.

### Proposed directory structure

    Race and Chase 9/
    |
    |-- BaseGame/
    |   |-- Engine/
    |   |-- Rendering/
    |   |-- World/
    |   |-- Characters/
    |   |-- NPCs/
    |   |-- Vehicles/
    |   |-- Police/
    |   |-- Missions/
    |   |-- Economy/
    |   |-- Inventory/
    |   |-- Dialogue/
    |   |-- Audio/
    |   |-- SaveSystem/
    |   |-- WorldEditor/
    |   |-- PluginManager# RACE AND CHASE 9
## Complete Game Design & Development Roadmap

**Peninsula County, the 1980s**

*Two people. Two different worlds. One county full of secrets.*

---

# 1. The vision

Race and Chase 9 is a 2D, top-down, open-world crime and life simulation set in a fictional coastal county in the 1980s.

The game takes inspiration from the freedom, atmosphere, humour and open-world possibilities of the classic Grand Theft Auto games, particularly the feeling of exploring a living world where the player is free to make their own entertainment.

Race and Chase 9 is not intended to be a collection of missions connected by loading screens. It is intended to be a world that continues to exist whether the player is participating in its events or not.

Players should be able to:

- Follow the main story.
- Explore the county without completing missions.
- Steal, purchase, collect and customise vehicles.
- Work legitimate jobs.
- Become involved in organised crime.
- Investigate suspicious activity.
- Build friendships and relationships.
- Buy property and establish businesses.
- Fly aircraft and operate boats.
- Fish, bowl, gamble, race and participate in everyday activities.
- Play as either of the two protagonists.
- Bring the protagonists together or allow them to live separate lives.
- Make decisions that permanently affect the world.

The central philosophy is simple:

**The player should be able to create their own stories without the game constantly telling them what to do.**

The world should be entertaining even when absolutely nothing important is happening.

# 2. The setting

## Peninsula County

Peninsula County is a fictional coastal setting in the 1980s, inspired by the Florida Keys but not bound to their history.

The county contains a mixture of coastal towns, residential neighbourhoods, commercial districts, beaches, industrial areas, marinas, islands, countryside, wetlands and major transport routes.

The setting should capture the 1980s through cars, architecture, clothing, businesses, music, advertisements, police vehicles and local culture.

### Main geographical areas

- Peninsula City: The principal urban centre, with downtown streets, residential districts, commercial buildings and nightlife.
- Port Lucero: A working port town with warehouses, freight operations, docks and industrial activity.
- Bayfront: A coastal district with waterfront businesses, apartments, marinas and tourist attractions.
- East Quay: An industrial waterfront neighbourhood with shipping operations and organised criminal interests.
- Grand Palm: An affluent district featuring expensive properties, hotels, private clubs and wealthy residents.
- Nettle Key: A smaller coastal community with fishing boats, freight activity and secluded waterfront locations.
- Southern wetlands: Dirt roads, isolated settlements, wildlife, fishing locations and hidden routes.
- Outer islands: A chain of islands connected by coastal highways, bridges and marine routes.
- Marathon Sound: A southern coastal region with marinas, beaches, boating and aviation opportunities.
- Cypress back roads: Rural routes, salvage yards, farms and isolated properties.

These areas should have their own visual identity, local population, economy, businesses, criminal influences and everyday activities.

### Transportation geography

The county should support:

- Major highways.
- Local streets.
- Dirt roads.
- Bridges and causeways.
- Canals and waterways.
- Marinas and docks.
- Ferry routes.
- Airports and airstrips.
- Industrial freight routes.
- Remote trails and hidden locations.

Geography should influence the simulation. A closed bridge should change traffic routes. A storm should affect boats and aviation. A busy port should generate commercial traffic and opportunities for criminal activity.

# 3. The protagonists

The game revolves around two playable characters: Ray and Kit.

They are not interchangeable characters wearing different clothes. They have different backgrounds, personalities, relationships, ambitions, resources and reasons for becoming involved in the events of Peninsula County.

Their differences should influence how they experience the world.

## 3.1 Ray

**Role:** Undercover police officer.

**Background:** Working-class upbringing in a smaller town outside Peninsula County.

Ray comes from a poor background. He did not grow up surrounded by wealth or privilege. His upbringing was considerably different from Kit's, and he has had to work his way into the position he occupies.

He is an undercover police officer operating in Pen City and surrounding areas.

His assignment places him in contact with criminals, questionable businesses, corrupt individuals and people who have no idea who he really works for.

Ray must maintain his cover while deciding how far he is prepared to go to complete his investigation.

### Ray's character foundations

- Male.
- White.
- Working-class background.
- Originally from a smaller town.
- Undercover police officer.
- Has an official handler.
- Must maintain a believable civilian identity.
- Has access to police information and certain official resources.
- Can develop relationships with criminal groups.
- Can become increasingly exposed as his investigation progresses.

### Ray's personality

Ray should be practical and streetwise. He understands working people because he comes from that environment himself.

He is not automatically a perfect policeman or a heroic figure. He has weaknesses, personal ambitions and the ability to make very questionable decisions.

His upbringing should influence his attitude towards wealthy people, authority, money and social class.

He may be uncomfortable in certain upper-class environments, while Kit may be completely at home there.

Their contrasting backgrounds should create natural conversations, arguments and humour.

### Ray's undercover responsibilities

Ray must balance three competing interests:

1. His official responsibilities to law enforcement.
2. His developing relationships with criminal organisations and local contacts.
3. His own survival, finances and personal ambitions.

His cover can become compromised through:

- Flashing his badge in the wrong circumstances.
- Being recognised by someone from his police career.
- Leaving evidence behind.
- Being connected to police vehicles or equipment.
- Developing suspicious relationships.
- Being identified by criminals.
- Becoming involved in activities that contradict his official cover.

His handler should be a recurring character with their own personality, priorities and questionable methods.

Ray should not be able to solve every problem simply by identifying himself as a police officer.

## 3.2 Kit

**Role:** Second playable protagonist.

**Background:** Born and raised in Pen City. Comes from an upper-class family.

Kit is a woman who grew up in a very different environment from Ray.

She was born in Pen City and comes from an affluent background. However, she is rebellious and has become acquainted with people who are considerably more dangerous than the respectable people her family would prefer her to associate with.

Her connections give her access to parts of the county that Ray might struggle to enter without attracting attention.

Unfortunately, some of those connections could get her killed.

### Kit's character foundations

- Female.
- White.
- Born in Pen City.
- Upper-class upbringing.
- Rebellious personality.
- Has connections with questionable and dangerous individuals.
- Has her own money, vehicle and equipment.
- Has independent contacts and activities.
- Has her own ambitions and personal problems.

### Kit's personality

Kit should not simply be Ray's assistant or a female version of him.

She has her own identity, opinions, strengths and weaknesses.

Her privileged upbringing does not mean she is sheltered or incapable. Her rebellion should have consequences, and her relationships with dangerous people should be more complicated than simply knowing a few criminals.

She may understand wealthy society, business owners and influential families better than Ray.

At the same time, her association with criminal circles can place her in situations where her upbringing offers absolutely no protection.

Kit should be capable of making decisions Ray disagrees with, and Ray should be capable of making decisions Kit considers foolish.

### Kit's independent world

Kit has:

- Her own finances.
- Her own vehicle.
- Her own equipment.
- Her own contacts.
- Her own friendships.
- Her own social life.
- Her own potential romantic relationships.
- Her own criminal connections.
- Her own opportunities and problems.

She must continue to exist as a character when the player is controlling Ray.

Likewise, Ray must continue to exist when the player is controlling Kit.

# 4. Ray and Kit's relationship

The relationship between Ray and Kit is one of the central foundations of Race and Chase 9.

They come from different social backgrounds and have different motivations.

Ray is an undercover officer trying to maintain his cover. Kit is a rebellious local woman whose connections may prove useful, dangerous or both.

Their meeting should develop naturally through the story.

The exact circumstances of their first meeting can be developed as part of the opening storyline, but the important point is that their partnership must have a believable reason to exist.

They should not immediately become inseparable simply because the game needs two protagonists.

### Their relationship should develop through:

- Shared experiences.
- Arguments.
- Humour.
- Personal sacrifices.
- Mutual assistance.
- Financial disagreements.
- Secrets.
- Betrayals.
- Loyalty.
- Trust.
- Competing ambitions.

They should be able to become close friends, reluctant partners or something considerably less friendly.

The player should influence their relationship through actions rather than simply selecting dialogue options.

### Cooperation

When together, the characters should be able to:

- Travel in the same vehicle.
- Drive while the other aims.
- Follow one another.
- Wait at a location.
- Provide cover.
- Meet at designated locations.
- Split up.
- Reunite.
- Call for help.
- Participate in joint criminal activities.
- Help each other escape dangerous situations.

### Character switching

The player should be able to switch between Ray and Kit using the existing character-switching system.

Switching characters must not reset their independent circumstances.

Each character retains their own:

- Position.
- Money.
- Bank balance.
- Equipment.
- Weapons.
- Vehicle ownership.
- Wanted status.
- Adrenaline.
- Relationships.
- Injuries.
- Personal activities.
- Current commitments.

The inactive character should continue living independently through the world simulation.

# 5. Character development and progression

Both characters should develop through their experiences.

Progression should not be limited to increasing health or weapon damage.

### Individual progression

Ray can develop:

- Undercover experience.
- Police contacts.
- Criminal contacts.
- Reputation.
- Driving ability.
- Combat ability.
- Investigation opportunities.
- Knowledge of criminal organisations.

Kit can develop:

- Local connections.
- Business relationships.
- Criminal contacts.
- Social influence.
- Reputation.
- Driving ability.
- Combat ability.
- Access to exclusive locations.
- Independent income opportunities.

### Shared progression

The pair can develop:

- Shared properties.
- Joint businesses.
- Shared vehicles.
- Joint contacts.
- Mutual trust.
- Shared criminal opportunities.
- Shared enemies.
- Long-term consequences.

Neither character should need to follow the same progression path.

# 6. Death, captivity and difficulty

Race and Chase 9 should be challenging.

The game should avoid making every mistake harmless. Dangerous situations should have consequences, and preparation should matter.

The intended difficulty should be demanding, drawing inspiration from classic NES-era games and the unforgiving nature of Dark Souls without making the game unnecessarily frustrating.

## Standard mode

In standard mode:

- Death results in a hospital or clinic respawn.
- Some loose cash may be lost.
- Owned weapons and savings remain protected according to the existing save rules.
- Being knocked unconscious can result in waking up where the character fell.
- If abducted, the character may wake up at the captors' destination.
- Arrest results in police booking and appropriate consequences.
- Undelivered criminal cargo may be confiscated.

## Hardcore mode

Hardcore mode introduces permanent character death.

The rules should support two possible outcomes:

**One character dies:**

- The surviving character can continue the playthrough.
- The story changes to reflect the death.
- Dialogue and relationships change.
- Certain missions and opportunities may disappear.
- Some characters may become enemies.
- Other characters may become allies.
- The surviving protagonist must deal with the consequences.

**Both characters die:**

- The playthrough ends permanently.

The game should make the risks clear before the player begins a Hardcore save.

## Captivity

Characters can be abducted or captured.

If one character is captured, the player can switch to the other and attempt a rescue.

If both are captured, the game must still provide a difficult escape opportunity.

Escape should require the player to make use of the environment, available equipment, opportunities and decisions.

Captivity should not simply be a game-over screen.

# 7. The living world

The county must operate independently of the protagonists.

Residents should have routines, employment, relationships, vehicles and personal circumstances.

The world should not freeze simply because the player leaves an area.

### Civilian simulation

NPCs should:

- Travel between locations.
- Go to work.
- Visit shops.
- Eat at restaurants.
- Attend entertainment venues.
- Visit friends.
- Drive their own vehicles.
- React to crime.
- Witness accidents.
- Report suspicious activity.
- Remember important encounters.
- Develop relationships with other NPCs.

The county should contain ordinary people, not just criminals and potential targets.

Most residents should be decent company.

### Persistent events

Events should exist before the player becomes involved.

A suspicious vehicle should already have its occupants, cargo, destination and purpose before the player notices it.

The player can:

- Investigate.
- Follow.
- Intervene.
- Report it.
- Steal the vehicle.
- Ignore it.

If ignored, the event should continue without the player.

Its outcome should be determined by the simulation rather than changed to force the player into a mission.

### Street Stories

Street Stories are ambient opportunities that arise naturally.

They should not require a mission marker or a formal acceptance system.

Examples include:

- A suspicious vehicle travelling between districts.
- A dispute outside a nightclub.
- A stolen vehicle being transported.
- A suspicious delivery.
- A witness trying to attract attention.
- A stranded motorist.
- A robbery in progress.
- A strange incident at a marina.
- A local business dealing with criminal pressure.

The world should remember what happened and use those outcomes to create future encounters.

# 8. Crime and criminal organisations

Crime is a major part of the game, but it should not be the only activity available.

The county contains different criminal groups with their own territory, businesses, rivalries and financial interests.

### Proposed organisations

| Organisation | Area | Main interests |
|---|---|---|
| Harbour Kings | East Quay | Docks, stevedores and shipping |
| Tiburones | Nettle Key | Boats and night freight |
| Marconi outfit | Grand Palm | Hotels, lending and permits |
| Iron Saints | Mainland highway | Tow yards and motorcycle operations |
| Sunset Syndicate | Resort strip | Nightclubs and race betting |
| Swamp Rats | Cypress back roads | Salvage and inland routes |
| Corsairs | Outer cays | Offshore transfers and wrecks |
| Brotherhood | Port Lucero | Warehouse security and political influence |

These are proposed organisations, not necessarily permanent enemies.

Each should have internal disagreements, financial problems, leadership struggles and opportunities for cooperation.

### Criminal activities

- Vehicle theft.
- Robbery.
- Burglary.
- Smuggling.
- Illegal gambling.
- Street racing.
- Fencing stolen goods.
- Criminal deliveries.
- Organised jobs.
- Armed confrontations.
- Business protection.
- Black-market trading.
- Criminal investigations.

### Territory

Territorial influence should affect:

- NPC behaviour.
- Business ownership.
- Local prices.
- Vehicle traffic.
- Radio chatter.
- Criminal opportunities.
- Police activity.
- Access to certain locations.

Territory should not simply be a coloured area on a map.

The player should be able to understand who controls an area by observing the people and businesses operating there.

# 9. Law enforcement and the wanted system

Law enforcement must be an important part of the world.

The police should react according to the severity of an incident, the information available to them and the circumstances of the crime.

### Existing systems

- Police patrols.
- Police dispatch.
- Six wanted stars.
- Police searches.
- Police vehicle identification.
- Plate alerts.
- Arrest and release.
- Police pursuits.
- Vehicle swapping to evade detection.

### Future improvements

- Improved police routing.
- Different law enforcement agencies.
- Marine police response.
- Aviation response.
- More realistic witness reports.
- Better search behaviour.
- Improved roadblocks.
- Police intelligence.
- Persistent investigation records.

### Police response levels

The game should include normal patrol officers, progressively stronger police responses, SWAT and a specialist unit above SWAT for extreme situations.

The specialist unit should be reserved for exceptionally serious incidents.

Police escalation should be believable and should not turn every ordinary crime into a military operation.

### Ray's special circumstances

Ray's undercover identity creates additional gameplay.

He can sometimes use his badge or police connections, but doing so may expose his identity.

Kit should not have the same official access.

The distinction between their legal identities should matter.

# 10. Vehicles and transportation

Vehicles are a major part of the game.

The county should contain a broad selection of vehicles appropriate to the 1980s.

### Vehicle categories

- Cars.
- Trucks.
- Vans.
- Motorcycles.
- Bicycles.
- Buses.
- Taxis.
- Emergency vehicles.
- Police vehicles.
- Boats.
- Fishing vessels.
- Commercial vessels.
- Helicopters.
- Fixed-wing aircraft.

### Vehicle ownership

Players should be able to:

- Steal vehicles.
- Purchase vehicles.
- Sell vehicles.
- Register vehicles.
- Store vehicles.
- Customise vehicles.
- Repair vehicles.
- Recover damaged vehicles.
- Collect rare vehicles.
- Expand garage capacity.

Vehicle ownership should be persistent.

A rare vehicle should not randomly disappear and respawn elsewhere with a different identity.

### Vehicle simulation

Future development should include:

- Suspension behaviour.
- Traction by axle.
- Tyre damage.
- Engine cooling.
- Vehicle damage.
- Mechanical failures.
- Vehicle recovery.
- Towable loads.
- Passenger systems.
- Motorbike rider behaviour.
- Vehicle cargo.
- More detailed customisation.

### Vehicle economy

The county should contain:

- Dealerships.
- Used-car lots.
- Private sellers.
- Auctions.
- Tow yards.
- Garages.
- Repair shops.
- Vehicle collectors.

The vehicle market should develop its own personality.

# 11. Aviation and marine activities

Aircraft and boats should feel like part of everyday life in Peninsula County.

### Aviation

The game should eventually support:

- Small private aircraft.
- Larger aircraft.
- Helicopters.
- Airports.
- Smaller airstrips.
- Helipads.
- Aircraft ownership.
- Aircraft maintenance.
- Flight routes.
- Air traffic.
- Aviation-related missions and activities.

### Marine activities

- Fishing boats.
- Speedboats.
- Commercial vessels.
- Ferries.
- Marinas.
- Boat ownership.
- Marine transport.
- Salvage.
- Water-based criminal activity.
- Coastal exploration.

The existing three aircraft and eight helipads provide a foundation for continued aviation development.

# 12. Economy, work and businesses

The player should have legitimate ways to earn money.

Not every financial opportunity should involve stealing something.

### Employment and activities

- Taxi driving.
- Vehicle recovery.
- Deliveries.
- Freight work.
- Fishing.
- Boat transport.
- Construction.
- Vehicle repairs.
- Commercial driving.
- Other local employment.

### Businesses

The county should contain businesses that can be visited, worked at, purchased or influenced.

Potential businesses include:

- Restaurants.
- Bars.
- Nightclubs.
- Hotels.
- Garages.
- Vehicle dealerships.
- Marinas.
- Warehouses.
- Gambling establishments.
- Shops.
- Entertainment venues.

Businesses should have owners, employees, finances and local reputations.

Property ownership should be more than a purchase screen.

# 13. Social life and relationships

Race and Chase 9 should include a meaningful social simulation.

The protagonists should have lives beyond crime.

### Social activities

- Bowling.
- Pool.
- Darts.
- Restaurants.
- Bars.
- Nightclubs.
- Golf.
- Tennis.
- Live music.
- Beach outings.
- Gambling.
- Fishing.
- Social gatherings.

### Friendships

Recurring characters should have their own schedules and personalities.

Friendships should develop through interaction and shared experiences.

Friends may offer:

- Information.
- Introductions.
- Transportation.
- Assistance.
- Business opportunities.
- Unique activities.

### Dating

The game should support adult romantic relationships.

The existing proposed contacts include:

- Donna, a diner waitress.
- Valerie, a detective.
- Carmen, a freight skipper.
- Bonnie, a mechanic.
- Sandy, a lifeguard.
- Rita, a club regular.

Each should have an individual personality and interests.

Relationships should not require repetitive gift-giving or constant maintenance.

The player should be free to decline invitations, miss calls or spend time elsewhere without an arbitrary relationship penalty.

Ray and Kit should each have their own potential relationships.

# 14. Radio, music and entertainment

Radio should be a major part of the atmosphere.

The music, broadcasting style, advertisements and news should reflect the 1980s.

### Radio stations

Different stations should cover different musical styles and audiences.

Potential programming includes:

- Rock.
- Disco.
- Soul.
- Funk.
- Country.
- Pop.
- Talk radio.
- News.
- Local advertisements.
- Comedy.
- Traffic reports.

Radio presenters should have personalities and recurring broadcasts.

### Additional entertainment

The county should contain:

- Cinemas.
- Bowling alleys.
- Nightclubs.
- Bars.
- Live music venues.
- Arcades.
- Sporting facilities.
- Local newspapers.

Radio and newspapers should react to important events in the world.

They should report known facts, rumours and competing accounts rather than magically knowing everything.

# 15. Weather and environmental simulation

The weather should influence the world.

### Weather conditions

- Sunshine.
- Cloud cover.
- Rain.
- Thunderstorms.
- Tropical storms.
- Heavy wind.
- Fog.
- Flooding.

Weather should affect:

- Vehicle handling.
- Visibility.
- Pedestrian behaviour.
- Boating.
- Aviation.
- Traffic.
- Outdoor activities.
- Certain criminal opportunities.

The county should have a functioning day and night cycle.

Shops, entertainment venues and NPC routines should respond to time.

# 16. World editing and creation tools

The Builder's Yard and F12 World Editor are central to the future development of Race and Chase 9.

The editor should become the main workspace for creating and modifying the county.

### Existing editor features

- F12 workspace.
- Selection tools.
- Brush tools.
- Line tools.
- Box tools.
- Layer visibility.
- Undo and redo.
- `.pvmap` export.
- Reversible playtesting.
- Teleportation.
- God mode.
- Master keys.
- Aircraft placement and testing.

### Future editor features

- Geography authoring.
- Road creation.
- Building templates.
- Reusable structures.
- Traffic links.
- Population spawners.
- Vehicle spawners.
- Business placement.
- Ownership assignment.
- District editing.
- Waterways.
- Airport and airstrip creation.
- NPC schedules.
- Criminal organisation placement.

The editor should make it possible to create an area, save it, reopen it, modify it and immediately test it in the game.

The long-term goal is to reduce the amount of hard-coded world design inside the C++ engine.

# 17. Current development status

This section separates existing playable systems from planned improvements.

| System | Current state | Main remaining work |
|---|---|---|
| World | Southern mainland, Everglades, Keys highway and northern districts | More detailed geography and additional islands |
| Water | Docks, boats, ferries, salvage and storms | Expanded marine simulation |
| Street life | Traffic, turning, U-turns and 160 street characters | Schedules, ambient events and stronger persistence |
| Crime | Petrol stations, robbery and Mercer Jewels | More interiors, cargo and criminal activities |
| Police | Patrols, dispatch, six stars, searches and plate alerts | Improved routing and agency variety |
| Characters | Ray and Kit, switching, independent finances and equipment | Deeper cooperation, cover identities and consequences |
| Social life | Bowling, deliveries, fares, contacts and off-duty routines | Expanded relationships and nightlife |
| Sound | Local speech bank, captions and dispatch | More voices and broadcasts |
| Vehicles | Existing vehicle fleet, garages and ownership | Larger persistent fleet and mechanical simulation |
| Editing | F12 workspace, terrain and road painting, BMP tracing reference, map import/export and playtest | Traffic links, building, geography and population authoring |
| Aviation | Three aircraft and eight helipads | Continuous flight and air traffic |
| Platform | Native C++20 and SDL2 on Linux x86-64 | Profiles, controls and broader hardware testing |

# 18. The story and campaign

The campaign should develop around Ray and Kit's lives and the circumstances that bring them together.

It should not require the player to complete every available activity.

The Mercer Jewels incident provides an early example of how their competing interests can shape the story.

### Mercer Jewels

The existing jewellery bag can become an important early branching decision.

Ray has reasons to hand the evidence to his handler.

Kit may have reasons to fence the jewellery or use it to resolve her own financial problems.

The player may also choose to keep it.

Each decision should create different consequences.

Possible outcomes:

- Ray earns credibility with his handler.
- Kit gains money but creates new enemies.
- A third party begins searching for the missing bag.
- A corrupt official becomes implicated.
- The protagonists disagree about what should happen next.

### The story should allow:

- Cooperation.
- Separation.
- Betrayal.
- Reconciliation.
- Competing loyalties.
- Criminal advancement.
- Police investigations.
- Financial problems.
- Personal relationships.
- Permanent consequences.

### Possible endings

- Expose a criminal or political operation.
- Keep an operation running under new management.
- Hand one faction over to another.
- Disappear south with Kit.
- Allow one protagonist to pursue a different future.
- Reach an ending shaped by the death of the other protagonist.

These are possibilities, not compulsory story routes.

# 19. Development priorities

Race and Chase 9 should be developed in meaningful stages.

The objective is to strengthen the existing playable game before adding large amounts of disconnected content.

## Phase 1: Foundation and world building

**Primary objective:** Make the world editor the central tool for creating the county.

Tasks:

- Continue extracting geography from hard-coded C++.
- Add reusable buildings.
- Extend road authoring beyond drivable painted roads and bridges to include traffic links.
- Add traffic links.
- Support district creation.
- Expand map importing and tracing beyond the current BMP reference.
- Improve building placement.
- Support population and vehicle spawners.

**Demonstration:** Create a district, save it, reopen it, move a petrol station and immediately test the changes.

## Phase 2: Geography and the coastal world

**Primary objective:** Expand and improve Peninsula County.

Tasks:

- Improve the southern peninsula.
- Develop the curved island chain.
- Expand islands and coastlines.
- Improve canals and waterways.
- Add more detailed bridges.
- Add additional rural roads.
- Improve beaches and waterfront areas.
- Expand airport and airstrip geography.

**Demonstration:** Drive across the county and sail through a channel created in the editor.

## Phase 3: Persistent vehicles and mechanical simulation

**Primary objective:** Make vehicles feel like permanent possessions and individual machines.

Tasks:

- Expand the vehicle fleet.
- Add original vehicle models and year variants.
- Expand used-car lots.
- Add private sellers.
- Add auctions.
- Improve garages.
- Add mechanical damage.
- Improve tyres and suspension.
- Add vehicle cargo.
- Improve towing and recovery.

**Demonstration:** Encounter a rare vehicle, see it again days later with the same identity and driver, and recover it after an accident.

## Phase 4: Street Stories and world simulation

**Primary objective:** Make the county feel alive without requiring missions.

Tasks:

- Add independent criminal errands.
- Add suspicious vehicles.
- Add contextual vehicle cargo.
- Improve NPC routines.
- Improve witness memory.
- Add persistent ambient incidents.
- Add more businesses and ownership changes.
- Improve police reactions to civilian crimes.

**Demonstration:** Follow a suspicious vehicle, intervene in its activity, discover its existing cargo and encounter consequences later.

## Phase 5: Ray and Kit

**Primary objective:** Expand the two protagonists into fully developed independent characters.

Tasks:

- Develop their personal histories.
- Expand their individual contacts.
- Add cover identities for Ray.
- Add more Kit-specific opportunities.
- Improve character switching.
- Add companion commands.
- Add shared vehicle activities.
- Add independent off-screen routines.
- Add betrayal and loyalty systems.
- Add character-specific dialogue.
- Improve injury, arrest and captivity systems.

**Demonstration:** Play as Ray while Kit conducts an independent activity, receive a call from her, meet up and complete an event together.

## Phase 6: Law enforcement and criminal organisations

**Primary objective:** Create a more sophisticated relationship between crime, police and territory.

Tasks:

- Improve police routing.
- Add distinct agencies.
- Expand marine and aviation response.
- Improve investigations.
- Expand SWAT response.
- Add the specialist extreme-response unit.
- Improve faction territory.
- Add criminal leadership changes.
- Add rivalries and negotiations.
- Add more criminal activities.

**Demonstration:** A criminal incident changes a district's influence, affects local businesses and produces a police response based on the actual circumstances.

## Phase 7: Social life and the economy

**Primary objective:** Give the protagonists a meaningful life outside the main story.

Tasks:

- Expand jobs.
- Add more businesses.
- Expand dating and friendships.
- Add nightlife.
- Add more minigames.
- Expand property ownership.
- Add business income.
- Improve local shopping.
- Add more entertainment venues.

**Demonstration:** Spend an evening bowling, meet a recurring contact, receive a business opportunity and return to the same venue later to find that the world has changed.

## Phase 8: Aviation, marine and environmental systems

**Primary objective:** Complete the transportation and environmental experience.

Tasks:

- Continuous aircraft flight.
- Air traffic.
- Aircraft ownership.
- Marine traffic.
- Expanded boating.
- Weather effects.
- Water simulation improvements.
- Flooding.
- More realistic storms.
- Additional aviation and marine activities.

**Demonstration:** Fly between airports, land, travel to a marina and continue the journey by boat.

## Phase 9: Story, consequences and endings

**Primary objective:** Bring the separate systems together into a complete campaign.

Tasks:

- Develop the opening story.
- Establish Ray and Kit's meeting.
- Expand the Mercer Jewels storyline.
- Develop criminal and police storylines.
- Add major character decisions.
- Add branching dialogue.
- Add betrayal and reconciliation.
- Add permanent death consequences.
- Add multiple endings.
- Connect campaign events to free roam.

**Demonstration:** Complete a major story decision and continue playing in a county that remembers what happened.

## Phase 10: Game completion and refinement

**Primary objective:** Turn the expanding project into a polished and reliable game.

Tasks:

- Improve performance.
- Improve save reliability.
- Add player profiles.
- Add control rebinding.
- Improve text scaling.
- Improve long-session stability.
- Improve accessibility.
- Test different hardware.
- Refine gameplay balance.
- Improve onboarding.
- Complete documentation.

**Demonstration:** Start a new game, play through the opening, save, reload and continue without losing world or character state.

# 20. Technical principles

Race and Chase 9 should preserve its existing technical direction.

### Engine

- Native C++20.
- SDL2.
- Linux x86-64 as the current platform target.

### Persistence

Persistent state should be based on stable identities.

Vehicles, characters, businesses, criminal cargo and important events should retain their identities across saves.

Avoid creating duplicate vehicles, characters or cargo when an area is unloaded and reconstructed.

### Simulation

Use the same underlying rules for the player and NPCs wherever possible.

NPCs should not be given artificial advantages or disadvantages simply because the player is nearby.

Events should retain their facts when the player leaves the area.

### Editor

World creation should progressively move into editable data rather than remain buried in engine code.

### Development discipline

- Preserve existing working systems.
- Avoid replacing established mechanics without a clear reason.
- Build meaningful batches rather than endless tiny test builds.
- Keep the playable game available throughout development.
- Make each major development stage demonstrable.
- Keep documentation consistent with the actual game.
- Do not mark planned systems as complete until they are playable.

# 21. Essential design rules

These principles should guide every future feature.

1. **The world exists independently of the player.**
2. **Ray and Kit are two distinct protagonists, one man and one woman.**
3. **Neither protagonist should become a disposable companion.**
4. **Character switching must preserve individual circumstances.**
5. **The player should be free to ignore missions and activities.**
6. **Events must have consistent facts and believable outcomes.**
7. **Consequences should persist.**
8. **The county should contain ordinary life, not just criminal activity.**
9. **The 1980s must influence the world, its culture and its technology.**
10. **Difficulty should be challenging without being unfair.**
11. **Permanent death should matter when Hardcore mode is selected.**
12. **The game should reward exploration and curiosity.**
13. **The world editor should become a central development tool.**
14. **New systems should connect to existing systems instead of becoming isolated features.**

# 22. The ultimate goal

Race and Chase 9 should become a complete, open-world experience set in the 1980s.

A player should be able to begin the game as Ray, discover his undercover assignment, become involved with Kit and gradually develop two completely different lives within the same county.

One afternoon might involve an undercover meeting, a suspicious delivery and a police investigation.

The next might involve Kit taking her car to the beach, meeting a friend, going bowling and getting into an argument with somebody she knows.

Another day might involve a boat trip, an aircraft purchase, a criminal opportunity or a long drive across the islands.

The player should be able to follow the story, abandon it for a while, make terrible decisions, recover from mistakes and discover things that were never placed on a mission list.

The county should remember what happened.

The characters should remember who helped them and who betrayed them.

And when the player finally reaches the end of the story, the world should still be worth exploring.

**Race and Chase 9 is not just about committing crimes. It is about living two lives in a world that never stops moving.**# Race and Chase 9 • Development roadmap

[EDIT]

Ray is an undercover cop working in Pen City he is from the smaller town. He meets Kit either as part of an investigation or some other way and they become a playable pair either seperate or by themselves. Kit is a woman born in Pen city and is white upper class rebel who has gotten to know a few to many people. Some of which could get her killed. Ray is white and came from trailer trash. 

I want a hardcore mode where one or both characters can die for good and the playthrough is done. OR only one may die and you can still finish the story and play the game as normal but the story might be different because both of you are not there or they may reference her or his death defending on who is alive and because of this certain missions or opportunities might be gone. 

On regular mode you just come back at the hospital or if you where knocked out you come back where you where or where you were taken if you were taken captive. Thats another thing I want the characters to be able to be upducted and if you have both characters you can use one to save the other. If both are taken captive then there should be some sort of opportunity for you to to escape on your own if together regardless. It shouldnt be easy. The game in general should be nearly as unforgiving as dark souls but maybe not as bad but NES challenging at least. 


If you're building **Race ’n Chase**, and want to capture what makes Grand Theft Auto special without simply copying its missions or setting, you need to understand the ingredients that make GTA, GTA.

Here is a breakdown of the defining features across the series, excluding GTA 6.

# **The features that make GTA what it is**

## **1. Open-world freedom**

[Some Fun Technical Facts about GTA San Andreas](https://images.openai.com/static-rsc-4/5dqsZ2K_axqWc_FBsuApiUVUKoZGTLy9hc-2MOooHWVrGBcrV7LbCHCN2qPo9__j5yvyV-ytBCBfUbmvDVE1zt6nwzAZLsmBCcmftDR6EHkEf6EpjEhkruGV5WtI0eMpUOdFRpAZf8qcBcdwvgALwHLOA2DhxBLO1Cm4T4jR4KM?purpose=inline)

[Steam Community :: Guide :: Grand Theft Auto Vice City: Classic Edition](https://images.openai.com/static-rsc-4/F4HwNhLZADYncWzvxqQDsn0P6GxToQ2pynjTCaJIdaYYmLU7W-Ni-gLRtV_7DArIsLTkh12tZUPuc_k_grGZxoEBSDSs8SozUGRP_zSUoF2UQoE-R9JiilJXEn2t9QajgmtAzeG9qaRW4ug0od2QDQv-lB6oH-lKO7Wzzitn7r4?purpose=inline)

[Grand Theft Auto V PS5 review – worth the wait for GTA 6? | T3](https://images.openai.com/static-rsc-4/t6V79G5gogkpofX0sVYcQZuxsi4W7eZBeVzPEwNYzBCVBl08aLguYJm_opoW5yotMyycbXk6ehnqHVG3mwu5_9zX5kpWv0z3yY1iP5QJnjyvbSy3LJMq-BlRnIoR8jJ_RHA7zfCNbaeyK_rbdDXa2P20M9ZwJ1RMZyXSrDkiS7M?purpose=inline)

[GTA: San Andreas: todos os códigos para PC e Android](https://images.openai.com/static-rsc-4/RUd9dAoz37Fsn24WzdtZqCjGdTlWYNNwjnbBkfSKMyqGfPOE7LDGPzQVh3SQQggCWR_sZ9LMvPM-mBUNDKCjdvto-MmmTS0CXgtN7OMpIrO1lm31v3SZx4VgHeBq_ZN-MOSiEUQu54-HDFc_NIKFlGhjeRvFYfSgoHmI5_9zB5g?purpose=inline)

14

- Large, explorable cities and countryside.
- Freedom to travel almost anywhere.
- No requirement to follow the main story.
- Hidden locations and secret areas.
- Day and night cycles.
- Dynamic weather.
- Discoverable landmarks.
- Interiors and enterable buildings.
- Multiple districts with distinct identities.

## **2. Vehicles and transportation**

[Kikizo | News: GTA San Andreas: Impressions, Gameplay Videos, New Screens & Uncut Trailer (Page 3)](https://images.openai.com/static-rsc-4/QGZDqqA_f2ansquZuTVuZuEb-TKzjEK9NxNRNRmX4UnF1bB-wN2XS4buLttotjSRqRD6MQe8EXkOd0lB9xR6xHcC9GK_yP1HZpOgUQjzfRQAi7UjOEeafdsPKjZ7eikEbZGWoTOCkjUhOcig6DVT4IqVoZGj5UUkmRlxf7VqKNM?purpose=inline)

[EarthDiamond459 (@earthdiamond459) on X](https://images.openai.com/static-rsc-4/_-wX5b6CKtr9vl0mlmjWvrK4X2g5imKuRcxaOGx_e5ajO4qCnLP9ckQePmvfAc4LiOG480Ahmvz7MGr1np84TXBstf5AK2OXkpq9DDY4LIvVw9Qv3IQuhVIG5tpPwgSw7zX2QH91P1SfhFCg8gVJliK4obUFPJy2bB_pYJirJac?purpose=inline)

[Test - Grand Theft Auto : Vice City - Gamatomic](https://images.openai.com/static-rsc-4/O72fGX15HkVkd6dZumqBIGM1m7WTv_0EjDRNINl3u66dJND8WVMP4Q_ALyaslj-v0OIBgNKAWEOC_TMLmxHeLYzvP-jCLPKwLxDKNpDj8V3HKgS_4GiILaPdGLSBUDvru4E-a0ybuepk2YS-6arBXktm869ht-6VuyejlZWnvQc?purpose=inline)

10

- Steal, buy and drive vehicles.
- Cars, trucks, motorcycles and bicycles.
- Boats and watercraft.
- Helicopters and airplanes.
- Vehicle damage and destruction.
- Vehicle customization.
- Garages and vehicle storage.
- Different vehicle handling characteristics.
- Traffic systems and civilian drivers.
- Public transportation.

## **3. Police and wanted system**

[20 Years Ago, ‘Grand Theft Auto: San Andreas’ Perfectly Re-Created Nineties Los Angeles](https://images.openai.com/static-rsc-4/dRlLmIGN_gGjTFJlrThnIAlgmHmfbSc4k5vPYDibRpGr2seUVGvuqeD1e73kYUO96PST2lkjaSb0aP454Flrsf3AZAp2iPACJZ5n-uzWSbOBpjfsZavR-ix0d5JgU8mWZcYGuhoa4_I3Qfk6SDJ8OgvhlfbZMzK07L03Fkpeafo?purpose=inline)

[Cómo escapar de la policía en GTA 5](https://images.openai.com/static-rsc-4/a9Iu2L3xFIvS45bWXdpf7BRaA4K8SWxxDfYVFUT0nlI4Tr0TpuJ-r6UU9QEjePV9SHwRAbU12QMasOtAlYK5biHoO3mz_qnpJux5xsUtxepHixxOmPaXosEt-BkQXHpSBLm4jkTWUKsYFPkyqDKmPWeMLuuYKxW4clO264u8WhA?purpose=inline)

[GTA Vice City cheat codes for money, helicopter, car, health, and more - GeekBite](https://images.openai.com/static-rsc-4/_BbvgyioaLvev-mOX_Qg62RNB0dyM1Lq0Aqh4jUAf8pSk_yj9wB6BqbAm3EQzP2DErTgpy2d9kMUPNxK_539QR-myKxfCbdRhBu6sWOeRmj-mUwel-9HSv5BVCQQjD1Zq8fXIX6di9vg3q5L3KSdWotAxlBxfIEE7VmSewvkMJE?purpose=inline)

12

- Wanted levels.
- Police pursuits.
- Roadblocks.
- Police patrols.
- Police helicopters.
- SWAT response.
- Higher-level tactical response units.
- Police intelligence and search behaviour.
- Losing the police through hiding or escaping.
- Police stations and law enforcement vehicles.
- Different responses depending on the severity of crimes.

## **4. Crime and criminal activities**

- Car theft.
- Robberies.
- Bank heists.
- Drug-related criminal storylines.
- Gang warfare.
- Assassinations.
- Illegal street racing.
- Smuggling.
- Armed confrontations.
- Fences and black-market businesses.
- Criminal organisations.
- Property and business ownership.

## **5. Combat and weapons**

[GTA:サンアンドレアス：決定版‐Part6～縄張り制覇。処刑ミッションを戦車でクリアしたぜ！ | ジャンク公式ゲームブログ　Powered by(笑)](https://images.openai.com/static-rsc-4/09DUXpWZkt4hPk3Gc9cXmhAG12l9mdufoF7WbJerv8nb8GVTMnvDJkLyuMGieXZzmyIV5CvuHe3C7nVNUHAo_zO_bebpK-bvB_04-8ik4uA6VqQJMTTZ0_e5uodhm6fu0Xe3CN3yT7FoHQFLkEJpH1dNlnDhrpvsWdNsgD39f2o?purpose=inline)

[- YouTube](https://images.openai.com/static-rsc-4/34ZNS0Hu02w30GrRma-FaREihIiKcytVWj8C9xSYu98MZaMaBWTW18wnpZzr9RrTvZcQ_zqwMugo72Qw9F5bk0JcjoF7Edp1B4X1NrQvuz6u7ykqPO9CYDG9XLroIglNlfVei4WoUzEINpU4jyYYWcBUnXvsm2asfHlJMg4ukU4?purpose=inline)

14

- Melee combat.
- Handguns.
- Shotguns.
- Rifles.
- Explosives.
- Weapon shops.
- Weapon selection and inventory.
- Ammunition management.
- Cover mechanics.
- Different fighting styles.
- NPC combat behaviour.

## **6. Living world and NPCs**

- Pedestrians with individual behaviours.
- Civilian traffic.
- NPC conversations.
- Random encounters.
- Gang territories.
- Factions and rival groups.
- Civilian reactions to crime.
- Emergency services.
- Shops and businesses.
- NPC schedules and routines.
- Random world events.

## **7. Missions and storytelling**

- Main storyline.
- Side missions.
- Strangers and random encounters.
- Character development.
- Cinematic cutscenes.
- Mission checkpoints.
- Multiple mission types.
- Heists and elaborate criminal operations.
- Optional activities.
- Collectibles and hidden packages.

## **8. Activities and minigames**

[GTA San Andreas - Wysoka stawka, lowridery, wyścig | Eurogamer.pl](https://images.openai.com/static-rsc-4/Dh63YxfHil3iAojBS-4FqHdilPeY2WFYmV2kh8uCBmd7a1kcIxzkLhTmrOa2qKd6iJBWAQFnWuvEE7yGaImz2AOwOU8BLYJiwAiomS8Nbb_WWGMhZ_2dq3BZBlxaGYuDtfZeVzkZ_tNQCljaD2-azsf_3r5VufBFbdt9JDLNXIs?purpose=inline)

[I'm going to play GTA 6 for the side activities above…](https://images.openai.com/static-rsc-4/kqkGtE3od6l5qM8-ILmsofPoA0UAzEvSXvcheEvANjuCA78ppYn7DkPNVT6Bif1P7lWiDgdvQLKAkZkaNxpp1L4oXcPs82bDrpa9fiBmt_LQw5QhS9NILTpVlMlX3sHZM06EqhgZ5Mi_ENqSbp3btItP9_SIHKkUu2jVmRdnzkc?purpose=inline)

[Steam Community :: Grand Theft Auto IV: The Complete Edition](https://images.openai.com/static-rsc-4/ftYZQSXeSDKgk7Z-g_qMSV1N3ioODd2Aj6KWAyR9EgY_RXLJfMsyXyApqvMduJnbXgZnOnr27xqS-KmOSiR5wy9rigcbpbvplNPOAHQGEl_x1HqladE84cykZYph0gYGbHGNcYYXvgj-RZJEoB8KbNA9qhGmelicJ_TwYqfpHcI?purpose=inline)

7

- Street racing.
- Taxi driving.
- Ambulance missions.
- Firefighter missions.
- Police missions.
- Paramedic activities.
- Delivery jobs.
- Gambling.
- Bowling.
- Golf.
- Tennis.
- Gym and fitness.
- Flying schools.
- Driving schools.
- Hunting.
- Fishing.
- Stunt challenges.

## **9. Economy and businesses**

- Earn money through missions.
- Purchase properties.
- Buy vehicles.
- Buy weapons.
- Purchase clothing.
- Businesses that generate income.
- Restaurants and food.
- Clothing stores.
- Ammunition stores.
- Vehicle dealerships.
- Gambling establishments.

## **10. Character customisation**

- Clothing.
- Hairstyles.
- Facial hair.
- Tattoos.
- Body shape.
- Physical fitness.
- Character statistics.
- Skills and abilities.
- Different playable characters in certain entries.

## **11. Radio, music and entertainment**

[Here's Some More GTA: Trilogy Definitive Edition Comparison Videos And Screenshots To Start Your Day](https://images.openai.com/static-rsc-4/cEZb3SwIiFSWLg2ee_ZS_x3UbAvMs3YbN_l5CQu-wH-H04XqDDp_wa-pTIaoIvX_uucsesaW87dMZHZwtQGi8DgpyF2u412nYN7F3vSu03-u3S6DqsMZzHouzuQnFbZU8-DIzuPq_TtjIUTwd9ABd9oUCMI9K7GJqgU-6YmXRPA?purpose=inline)

[Press X to Preserve - Drawn Distant](https://images.openai.com/static-rsc-4/JTtq0HbzX_1xU9UiNNGtSejjkXpT6O-PihRp-QCCu5MjSQ3P9VwdNlNLC0xEq6FIc3Z5lJBopSD74GYC4kPXR8alTWPgPVXlyfjmbNFfanADe3YekVATSA0mL282UZKJ_vFvk_IxFc8pXItiuYxiV0N7AVjxdwwRambNAwtx2Xs?purpose=inline)

[Grand Theft Auto's radio stations were created after a chance chat on a beach | indy100](https://images.openai.com/static-rsc-4/ddIXpFneiAUIGkRfGzEZK6TvOBIBfz_p3deUfOW0KBao1N5hy1z-hq5utgSl941MKrtzACbAbzbD9aQf_3sTDzCPWKfxH2Nx-tZNSXWH20eUCDXiWKq65UaIDmd0ugKbeOT80wm4oHiSD1tdLi2OujPOx7ydhBMjuzRx5Qd_2sY?purpose=inline)

8

- Multiple radio stations.
- Different musical genres.
- Talk radio.
- News broadcasts.
- Commercials.
- DJ personalities.
- Vehicle radio controls.
- Satirical television programmes.
- In-game newspapers and news reports.

## **12. World design and atmosphere**

- Distinctive cities.
- Beaches and coastlines.
- Residential neighbourhoods.
- Downtown business districts.
- Industrial zones.
- Airports.
- Ports and harbours.
- Countryside.
- Mountains and wilderness.
- Deserts.
- Suburbs.
- Bridges and tunnels.
- Shopping districts.

## **13. Multiplayer and online features**

- Multiplayer free roam.
- Competitive racing.
- Deathmatches.
- Cooperative missions.
- Player-created activities.
- Property ownership.
- Vehicle collections.
- Character progression.
- Online businesses.
- Social interaction.

## **14. Secrets, Easter eggs and exploration**

- Hidden packages.
- Collectible objects.
- Secret vehicles.
- Hidden interiors.
- Unusual encounters.
- References to popular culture.
- Mysterious locations.
- Unlockable rewards.
- Environmental storytelling.

# **The GTA identity checklist**

These are the elements I consider absolutely fundamental to the GTA formula.

| Feature                      | Importance |
| ---------------------------- | ---------- |
| Open-world freedom           | Essential  |
| Vehicle stealing and driving | Essential  |
| Police wanted system         | Essential  |
| Criminal activities          | Essential  |
| Living civilian population   | Essential  |
| Large explorable cities      | Essential  |
| Combat and weapons           | Essential  |
| Missions and storyline       | Essential  |
| Radio stations               | Essential  |
| Side activities              | Essential  |
| Vehicle variety              | Essential  |
| Exploration and secrets      | Essential  |
| Businesses and economy       | Important  |
| Character customisation      | Important  |
| Multiplayer                  | Optional   |
| Dynamic weather              | Important  |

**My biggest recommendation for Race ’n Chase:** Don't concentrate exclusively on making a crime game. Make a believable world where crime is only one thing the player can get involved in.

The magic of GTA is that you can spend an hour completing missions, another hour driving around listening to the radio, or another hour causing absolute chaos with the police.

That freedom is the real foundation.
[EDIT END]

[Play v0.0.13](README.md) · [Builder guide](docs/WORLD-BUILDER.md) · [Field guide](docs/UNDERCOVER.md) · [County design book](docs/COUNTY.md) · [World](docs/PEN-CITY.md) · [Relationships](docs/ENCOUNTERS.md) · [Engine](docs/ENGINE.md)

**Peninsula County, the 1980s.** Two partners with different reasons to lie. A fishing town with a municipal budget that could buy a navy. A southbound highway where every bridge gives you time to reconsider your last decision.

Give the player control immediately. Keep the direct overhead camera and original, readable pixel art: compact cars, dense blocks and streets that stay legible at speed. Aim for a grounded, bleak crime drama with dry humor and morally gray people. Let a quiet afternoon of driving, fishing or bowling be as deliberate a choice as a robbery. Violence is a player choice, not a morality score; police response is based on evidence and witnesses rather than an arbitrary punishment meter. Ray and Kit are ride-or-die partners in an open relationship, with no relationship meter, jealousy timer or required family arc. Keep every character, vehicle, map, sound and interface original.

## What runs today

[Builder's Yard](docs/WORLD-BUILDER.md) is the newest playable system. The next priority is moving geography, roads, reusable buildings and population rules into that workspace while Street Stories expands the persistent simulation. The campaign can wait.

| Area | Playable on main | Remaining work |
| --- | --- | --- |
| Land and sea | Connected north-south peninsula, dense multi-neighborhood Pen City core, lower-density Cypress Crossing at about half the city's footprint, southern Everglades gateway, southwest Keys highway, 16 shoreline docks, boats, ferries, salvage, storms and two road events | Grow the whole county to the larger concept scale, lengthen outer Keys, swimming, working naval station and full aviation |
| Street life | Traffic takes turns and U-turns. Cypress Crossing has rural residents and work vehicles; a marker-free carrier event can appear in ordinary traffic. | More independent event families, factions, ownership changes, schedules, police reacting to civilian offences |
| Crime | 15 petrol stations with fuel, repair and robbery. Mercer Jewels has an interior, alarm, hiding place and two ways to dispose of the bag. Traffic stories carry cocaine, stolen farm goods or bootleg liquor. | More independent criminal activity, more interiors, witnesses who remember descriptions, crew jobs and businesses |
| Law | 14 patrols, calls, stops, six stars, searches, release, police plate alerts and unseen vehicle swaps | Wider routing tests, distinct agencies, marine and air response |
| Protagonists | Ray starts undercover. Kit has her own money, car and gear. Switch with Tab. Focus, rage, four outfits, badge exposure, savings, boot storage and 44 equipment slots are available. | Cover identities, a shared ride, companion orders, betrayal and consequences |
| Social life | Five-stop off-duty routines, lookout invitations, Len and Vera, Last Frame, bowling, fares, deliveries and Missing Freight | Optional adult dates and hookups, casino visits, sex workers, nightlife, expanded games and a campaign; no relationship meter or upkeep |
| Sound | Local English speech bank, captions, nearby conversations, stereo attenuation and dispatch | More voices, conditional dialogue, CB, scanner and original broadcasts |
| Garage | Free apartment panel and eight spaces each, 15 road models, tyre leaks, legal sales, registration, key press, tow-yard front | Larger streamed fleet, auction houses, detailed garages and impound |
| Editing and flight | F12 workspace, terrain, road and decoration brushes, polygon, zoom, BMP tracing reference, four hideable layers, undo/redo, `.pvmap` import/export, reversible playtesting, three aircraft and eight pads | Building authoring, more tracing formats, traffic links, vehicle and population spawners, continuous flight and air traffic |
| Platform | Native C++20 and SDL2 on Linux x86-64. Fresh Sunshine State save and editor layer. | Profiles, rebinding, scalable text, long-session performance and wider hardware tests |

The [field guide](docs/UNDERCOVER.md) describes actual controls. The sections below are work in order of priority. They are proposals without release dates.

### 0.0.13 • Cypress Crossing

The map now distinguishes a large urban core from Cypress Crossing, a substantial but lower-density rural town at about half the core's footprint. Civic landmarks, dense city blocks, rural businesses, trailer courts, working vehicles and residents give the two places different identities. The Cypress Derby adds a second optional five-checkpoint road event. The whole county still needs the larger concept scale and more independent event families.

### 0.0.12 • One Island

The northern districts now form one continuous island with a changing coastline. Existing causeways cross waterways, southern terrain remains distinct, and the offshore Keys remain reachable by boat and highway.

### 0.0.6 • The Architect

Keep `county.map` next to the executable. This editable file defines land areas, headlands and bridge bounds. In **F12**, press **/** to filter the catalogue, Enter to finish typing and **P** to sample a placed item. **O** cycles the fuel operator and **− / =** set fuel units per dollar. Repaint to apply. Place working fuel pumps or $10 first-aid points, then Enter to save. The PEN2 layer imports PEN1. Street grids, traffic and building generation still use code.

### 0.0.7 • Sunshine State

Fresh map and save format. **M → E** pins the Everglades boat ramp. **M → S** pins Lands End. Travel south from Port Lucero on the road at x 8640. Turn east into Peninsula City, then take the coastal highway through the Upper Keys and Marathon Sound. Follow the cream roads on the atlas. The gold pin shows a bearing. Four additional docks, five service stops and four more helipads cover the south. The northern neighbourhoods remain playable. Old saves and world layers are ignored.

### 0.0.8 • Gone by Morning

**K → L** opens the Gazette. Page with A/D, press 1–7 to pin a real listing and buy at the vehicle with K → 1. Prices reflect mileage. Take a registered non-starter vehicle to a dealer and press **K → S** to sell. The collector request changes every three minutes. Sold plates retire. Nine new variants and two-way highway traffic join the fleet. This preview revises the fresh map slot layout.

### 0.0.9 • Mud & Steel

The first deformable-ground pass is playable in the Everglades. Soft surfaces now carry persistent rut, compaction, loose-material and height data. The Terrapin dozer cuts and carries spoil while the Gator excavator digs and fills toward the mouse. Large cuts and piles alter passability. Next terrain work is water saturation, suspension load, wheel-by-wheel sinkage, recovery gear and broader construction equipment.

### 0.0.10 • Street Stories

The first marker-free ambient opportunity is live: a Manta carrier moves with ordinary traffic and keeps hidden cargo across pursuit, collision and save reload. Interruption, return fire and delivery feed the same persistent crime state. More independent offenders and callbacks remain the next Street Stories work.

### 0.0.11 • Builder's Yard

The F12 workspace combines terrain, road and decoration tools with undo, locked layers and reversible playtesting. Painted roads support driving and police routing but do not yet create civilian traffic links. Building authoring and traffic links remain editor priorities.

## Player-requested features (roadmap)

### Property, map discovery, taxi associates and helicopters
- **Built:** three houses, three safehouses and three two-space garages, confirmed purchases, home rest/save and weapon lockers, saved deeds and garage vehicles/cargo.
- **Built:** terrain/coastline GPS overview, searchable/category-filtered icon catalogue, keyboard/click waypoints and decluttered markers.
- **Built:** taxi companies in Mangrove Cove, Pen City and Cayo Vista. Associates retain 100% of fares, can borrow street vehicles, and dispatch recovers them after a shift.
- **Built:** sight-based police helicopter pursuit during the opening and at high wanted levels; flyable aircraft near Pen City and the southern military base.
- **Later:** furnished/walk-in property interiors, garage selection menus and expansions, altitude/fuel/aircraft rescue missions, multi-category map toggles.

### Driving and mud
- Driving feels like a motor turning wheels: weight, momentum, slides and wheelspin, never glued to the road.
- Pavement, gravel, dirt and mud each drive differently.
- Lean into mud like *MudRunner*: sinking, bogging down, rutting and churning.
- A mud-runner track in the swamps and a series of mud racing events against AI, alongside the other race tracks.

### Opening sequence (required to unlock the open world)
- Kit drives while Ray shoots; Ray's shots keep missing, so Kit tells him to take the wheel. Kit keeps the only gun and shoots at police; the player only drives.
- A midway roadblock throws a spike strip that flattens some of the tyres.
- The chase stays on the road: no off-road driving during it.
- The guidance arrow then points to a swamp buggy, driven off the highways through the swamp to Mangrove Cove.
- Chapter one has no deadline: stay as long as you like, with more stores, features and incentives.

### Mangrove Cove ally and side missions
- Ray's brother from another mother hides the pair and gives work. Proposal: junkyard owner and fence who scraps hot vehicles (including the swamp buggy) and cooks on the side. A crooked sheriff can be a separate contact. **Open decision.**
- Classic side missions from Mangrove Cove: taxi, vigilante and fire-fighting.

### Racing
- Dirt figure-8 near Mangrove Cove, paved oval near Pen City and drag strip at the closed military base past Cayo Vista.
- **Built:** four mud events with separate best times.
- Later: race betting, more events and rivals.

### Friendships
- A friend stays a friend unless either side betrays the other (see `docs/ENCOUNTERS.md`).
- **Built:** one friend per town with a favour and a perk; hurting them is permanent betrayal.
- **Later:** story-driven betrayals by friends, outings and more friends.

### Stock market and phone
- One stock market. Visit the exchange to buy or sell, or call the exchange if rich enough to have a phone.
- A phone may be a story gift, paid for by someone else, self-paid, or stolen and cut off weeks or months later, so sometimes there is none.
- **Built:** six companies, exchange and phone trading; bought ($3,000), gifted and stolen phones.
- **Later:** story-gifted phone, news-driven prices, recurring bills.

### Swamp woman and the survival world (idea, not yet committed to)
- A woman lives in the swamp. Find her and she offers a drink.
- The drink transports the player into a top-down survival world in the style of *Rust*.
- The player can stay there and build on the land, among hostile and friendly tribes.

## Next build sequence

| Working title | Scope | Demonstration |
| --- | --- | --- |
| The Architect | Continue extracting hard-coded geography, spawns and roads from C++. Add reusable structures and traffic links to the new F12 workspace. | Trace a district, reopen it, move a petrol station, change its owner and test it immediately. |
| Peninsula Rebuild | Retire the current geography as a design target and build from the approved large-peninsula concept. Budget longer highway legs and settlements before decorating; keep distinct city, rural, wetland, beach and Keys districts densely populated. | Drive from inland rural roads to Pen City and the far Keys, with recognizable places and optional events along the entire route. |
| Gone by Morning | Expand the persistent fleet, original model years, options, used lots, private sellers, auctions, papers, garage extensions and a collector market. | Spot the same rare convertible with the same driver days later. No duplicate spawn after taking it. |
| Rubber and Steel | Add traction by axle, suspension, cooling, wheel damage, towable loads and custom parts. Develop rider lean, passengers, helmets and falls. | Follow a damaged NPC to the shoulder, tow the vehicle and recover its contents after repair. |
| Street Stories | Add persistent ambient opportunities: suspicious vehicles, contextual boot cargo, independent criminal errands, optional player intervention and callbacks generated from the actual outcome. No mission marker is required. | Follow a suspicious lowrider, interrupt it, survive the reaction, open the wrecked car's boot and discover cargo that existed before the player got involved. |
| Air and Sea | Continuous flight, weather, altitude, ownership, air traffic, rescue and coast patrol. | Fly between the mainland and Kestrel while traffic and both men continue to live in the world. |
| Organised Crime | Front businesses, crew territory and police agencies. | A crew loses an island after losing its boats, trade and local allies. |
| After Dark | Golf, optional outings, richer contact preferences, dates, clubs and walkable apartments. | A declined job returns later. Time away leaves earned relationships unchanged. |

### Editor contract

Keep placement separate from temporary GM actions. A draft can be previewed, discarded, promoted or rolled back. Add an object inspector, rotation, duplication, rectangles, terrain brushes, reusable building templates, floors, doors, linked tills, population spawners, patrol zones, traffic arrows and conditional events. A placed functional object supplies its own defaults. Generate lanes and test routes when a road changes. Offer independent switches for editing, powers, collision overlays, command console and NPC control. Keep them removable from public packages.

Current progress: four citygen-based city and town templates can be previewed and placed as editable roads and solid building tiles. Interiors, services, arbitrary city seeds and civilian routes on authored roads remain future work.

### Vehicle contract

Use a persistent identity beyond the current 160-slot active fleet. Store model, year, trim, motor, mileage, paint, driver, papers, tyre state, contents and ownership history. Add dated newspaper ads, factory options, salvaged wrecks, estate sales and one-off vehicles. A player can find a favourite before unlocking a business. Retain the free starter apartments and car storage.

The long-term catalogue target is **328 original vehicles**, including 258 cars, trucks, emergency and military models, 25 motorcycles, 25 boats and 20 aircraft. Test weighted distribution across wealthy streets, working neighbourhoods, the ports, beach, farm belt and airfield. Allow visitors and unexpected finds. Never bias traffic towards the active player's model. Provide GM tools to inspect the weighting and count repeats by district.

A closed garage protects a vehicle, never duplicates it and never silently overwrites a full slot. Active and inactive protagonists each retain their own fleet. An unattended character can earn money but must never spend it. Explicit spending requires the player to be present. Declining, ignoring or missing an outing carries no penalty. Good and bad impressions persist until an action changes them.

There is no universal relationship score. Named characters can remember concrete actions only when they witness or learn about them; missed calls and optional intimacy never trigger automatic jealousy, punishment or decay. The partners' loyalty to one another does not require exclusivity, and their private lives are not forced into a story reveal.

### Engineering candidates

The current build uses the existing C++20 renderer and SDL2, plus Box2D's segment-distance code and a tire model adapted from carphysics2d. Evaluate [Dear ImGui](https://github.com/ocornut/imgui) for editor panels, [Clipper2](https://github.com/AngusJohnson/Clipper2) and [Earcut](https://github.com/mapbox/earcut.hpp) for coast and road geometry, the rest of [Box2D](https://github.com/erincatto/box2d) for rigid-body collision and trailers, [EnTT](https://github.com/skypjack/entt) for regional entity storage and [BehaviorTree.CPP](https://github.com/BehaviorTree/BehaviorTree.CPP) for authored routines. Benchmark each against the native version before deciding. Compare traffic scenarios with [SUMO](https://github.com/eclipse-sumo/sumo) and flight handling with [JSBSim](https://github.com/JSBSim-Team/jsbsim) as external references.

## 1. Extend the Keys and make the pursuit survive the drive

Build the longer southern road first. Target **40–60 minutes at normal traffic speed** from the northern mainland to the far port, with frequent places to pull off. Prioritise geography over old slot compatibility. Measure an ordinary drive, a clean fast run and a bridge closure before settling the scale. Avoid making the existing cars slower to hit the target.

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

## 3. Make Ray's cover and Kit's partnership playable

Give Ray a handler, a used-car cover, a choice of civilian arms and separate exposure with each crew. A badge used in front of a future informant matters later. Kit has her own work, loyalties and terrible ideas. Build an outing with both partners before building a long mission. Add follow, wait, cover, drive, meet up, split and call for help. Either partner can drive while the other aims. Give each an independent life when the camera changes.

Retain free roaming from the opening. Add an optional story route and an unrestricted free-roam start alongside the existing all-gear sandbox. Use focus for precision and evasive steering, rage for close fights and later add driving practice and marksmanship bonuses without mandatory training.

**Pass when** a failed joint job can end in separation, recovery or a new lead. Neither protagonist duplicates, loses their weapons nor forgets the unfinished job after switching.

## 4. Make islands worth fighting over

Street Stories feeds directly into this layer: ambient smugglers, burglars, couriers and fences should already be moving goods before territory systems begin changing who controls them. Start with two organisations contesting two neighbouring docks and one bridge. Use the [eight proposed groups](docs/COUNTY.md#who-owns-a-block) as separate economic rivals. Move influence through freight, protection, cash, leadership, territory and alliances. Allow informants, divided loyalty and double agents. Keep quiet residential areas. The current street warning is an isolated encounter.

Add lock-ups, chop shops, garages, safehouses, a bank job, hireable crew, business ownership, passive income and an evidence trail. Track cash, bags and cargo in individual boots. Tie a stolen car to its contents through towing, impound, recovery and an optional insurance claim. Preserve permanent weapon ownership. Keep station cash separate from quest goods.

**Pass when** cutting off a supplier changes control without the player clearing a district. A crew can take an island, lose its leader, splinter and lose the island. Leave $10,000 in a boot, tow it, save, reload, retrieve the car and verify the exact contents once.

## 5. Open the water, the air and emergency services

Expand the three-aircraft travel prototype. Start with swimming, a way back aboard, boat fuel, damage, marinas, diving, salvage, fishing and a working ferry. Then add a flyable utility helicopter, fuel, landings and rescue. Place pads at hospitals, Kestrel, patrol headquarters, a resort, a yacht and one outlying industrial platform. Test rotor clearance, marked roofs and off-screen aircraft storage. Kestrel currently has a pad, passing aircraft and scenery.

Deepen combat with injury locations, an optional stylised dismemberment setting, close-range shotgun effects, chainsaw reactions, cover, glass, tyres, engines, vehicle fires, destructible street fixtures and secondary collisions. Dispatch ambulance, fire, tow and coroner crews. Add animal encounters and different reactions to storms. Keep healing available through clinics, cabinets and fallen fruit.

**Pass when** an incident on a bridge can trigger a rescue from the water, a detour and a later news item. Confirm that emergency vehicles can clear the scene.

## 6. Give the county a social life and a voice

Build six recurring adult contacts before expanding to dozens. Support overlapping relationships, optional flowers and chocolates, dinners, real bowling, pool, darts, dancing, drive-ins, concerts, comedy, gambling, bars and an adult club. Let friends initiate an outing or go on their own. Keep invitations optional and handle mutual intimacy with a private fade-out. See [the first six](docs/COUNTY.md#six-people-to-meet).

Expand local speech with occupation, mood, history and regional delivery. Add original talk radio, local music, mock adverts, weather, a police scanner, newspapers and CB chatter. A rumour can become a job. A report can be wrong. Let a player hear the correction next morning. Keep captions and independent controls for speech, effects and music.

**Pass when** one player spends a week ignoring calls without penalty and another completes a good evening after losing at bowling. Conversations remain intelligible at a crowded curb and distant talk disappears. At least 25 distinct encounters should support observation or intervention.

## Release checks for each substantial build

- Keep one authoritative branch, `main`. Include the Linux executable, source, runtime files, manifest, changes and controls in the same revision.
- Run the gameplay suite and SDL smoke test from a clean package. Verify the current slot, a damaged slot, autosave protection and a save made mid-pursuit.
- Replay each fixed incident. Check map labels, mouse aim at different window sizes, captions, colour contrast, remapping and an offline start. Track time spent driving between decisions as well as frame time.
- Keep new menus optional. Avoid compulsory errands, hunger, relationship penalties, morality scores and long waits after death or booking. A player who ignores the next mission should still have a good night.
