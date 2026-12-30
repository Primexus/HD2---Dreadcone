# Dreadcone

An Automaton strategic weapons fortress concept and HellForge enemy-mod prototype for Helldivers 2.

## Concept

The Dreadcone is a reimagined war drone: a colossal, mostly subterranean weapons platform that rises when the
Automatons decide a battlefield has become strategically important. Its silhouette is a pinecone-like fortress. The
current scale proposal is about 914 m tall and 30 m across, but that ratio and the overall size need to be revisited
against mission maps and gameplay readability.

### Weapons and protection

- It uses the Automatons' familiar red energy bolts rather than kinetic armor-piercing shells.
- Each active turret is envisioned as a Quad Heavy Fusion Cycler, comparable in role to a Shredder Tank.
- A shield based on Illuminate technology, studied by J.O.E.L., protects the fortress. It has a fixed health pool, does
  not regenerate, and can withstand several orbital bombardments because the Dreadcone is far less mobile than a Hive
  Lord.
- The proposed shield is about one metre thick. LASGUN impacts do not trigger the nuclear interaction associated with
  Holtzman shields.
- Suspensor fields let the fortress move, but only very slowly.

### Encounter

**Buried:** The Dreadcone starts fully concealed underground. A squad passing through its territory is not enough to
bring it out. The HUD may warn of **“Unusual seismic activity nearby”** as divers approach.

**Deployment:** Repeated orbital bombardments or destroying enough fabricators as side objectives could raise the
threat enough to trigger its emergence. Tremors and a menacing Automaton sound announce the deployment. Once exposed,
it hunts nearby enemies. This trigger is a design goal, not behavior implemented by the current prototype.

**Combat:** No more than four turrets operate at once. If a turret loses line of sight, it waits briefly before another
turret takes over. EMS strikes can temporarily interrupt suppressive fire. Eagles and Buzzards are unavailable while
the Dreadcone is active, since its turrets can target aircraft; air support returns once it is destroyed.

The encounter should be reserved for missions with a SEAF presence. Otherwise, the Dreadcone risks fixating only on the
players. The prototype currently has no `GM_SEAF` restriction. Restore a mission gate for the finished encounter.

### Defeat

There are two proposed approaches:

1. **Break the shield:** Concentrate enough firepower to exhaust its fixed shield pool, then destroy the exposed
   fortress like a fabricator.
2. **Infiltrate beneath it:** Reach the space under the shield and detonate a Hellbomb or Stone Burner from inside.
   Entering should be possible, but hazardous: movement is slow, and staying inside too long may cause asphyxiation.
   The experience should feel somewhat like swimming underwater.

The under-shield route is intended to reward a risky close approach, not to be a guaranteed shortcut.

## Prototype status

The current source registers a Shredder Tank-derived Automaton enemy in a rare, single-unit patrol on difficulty 8 and
above, without a director-tag restriction. Its registered entity resource is
`primexus/dreadcone/entity`. The project includes a `dev-spawner.json` registration for Dev Spawner 0.5.2+, where it
appears as **Dreadcone** under the Automaton MODS list. It is marked untried by Dev Spawner. The CMake build copies the
registration next to the staged manifest and DLL.

This proves only the HellForge enemy registration and spawn path. In game, the prototype still uses the Shredder Tank's
model, movement, weapons, and behavior. It does **not** implement the Dreadcone model, buried state, emergence trigger,
shield, four-turret logic, EMS response, aircraft lockout, or either defeat route.

## Development milestones

1. Verify the unrestricted prototype patrol and test the Dreadcone entry in Dev Spawner.
2. Establish a workable scale and create the pinecone fortress model and supporting game data.
3. Identify the entity components or runtime hooks needed for the shield, slow movement, turrets, and EMS response.
4. Prototype the buried-to-deployed transition and activity-based deployment criteria.
5. Implement and test both defeat routes, including movement and asphyxiation beneath the shield.
6. Tune spawn frequency, damage, shield health, audio/HUD warnings, and mission pacing.
7. Investigate adding a Dreadcone presence modifier to the planet/operation deployment screen, including whether a
   game-data or UI hook can support it.

Some of these mechanics may require HellForge SDK support or game hooks that do not yet exist. Keep them as explicit
feasibility questions until tested rather than treating them as implemented features.

## Build and install

The HellForge C SDK, Zig, CMake, and Ninja are installed under `D:\Games\HellForge`. The CMake preset in this project
uses that installation and copies the built manifest and DLL into its `mods` folder:

For a one-click build and staging run, launch `build-mod.bat` from Explorer or a terminal. It runs the same commands:

```powershell
& 'D:\Games\HellForge\tools\cmake\bin\cmake.exe' --preset default
& 'D:\Games\HellForge\tools\cmake\bin\cmake.exe' --build --preset default
```

The preset is specific to this machine's HellForge path; update `CMakeLists.txt` and `CMakePresets.json` if the
installation moves. The manifest targets HellForge C SDK 20. The enemy registration calls used by the prototype
require SDK 17 or newer.
