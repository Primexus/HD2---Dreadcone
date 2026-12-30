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
appears as **Dreadcone** under the Automaton MODS list. It is marked untried by Dev Spawner. The CMake build stages the
spawner registration and model data next to the manifest and DLL.

The current test model is a simple cylinder generated as an OBJ in `model/cylinder.obj`, applied to a copy of the
Liberator unit because HellForge cannot rewrite the Shredder Tank's mesh format yet. This is a visual test: the unit
copy also brings the Liberator's material and physics. Its tag title is **Dreadcone** and it starts at a 3x creation
scale; change `scale_min` in `src/dreadcone.c` to tune newly spawned units.

The shield prototype uses the Harvester's network-compatible base, then takes the shared unit, health, AI, locomotion,
sensing, transport, status-effect, and behavior records from the Shredder Tank. Copying only the Harvester's
`ShieldComponentData` onto a Shredder-based entity made its networked component set incompatible with every existing
entity, so HellForge refused registration. This revised composition is experimental and unverified in game; the
Harvester's other components (including weapon mounts) remain unless explicitly replaced. The prototype also does
**not** implement the buried state, emergence trigger, four-turret logic, EMS response, aircraft lockout, or either
defeat route.

## Development milestones

1. Verify the unrestricted prototype patrol and test the Dreadcone entry in Dev Spawner.
2. Tune the test model's scale and collision, then create the pinecone fortress model and supporting game data.
3. Identify the entity components or runtime hooks needed for the shield, slow movement, turrets, and EMS response.
4. Prototype the buried-to-deployed transition and activity-based deployment criteria.
5. Implement and test both defeat routes, including movement and asphyxiation beneath the shield.
6. Tune spawn frequency, damage, shield health, audio/HUD warnings, and mission pacing.
7. Investigate registering Dreadcone as a planet subfaction and showing its presence on the deployment screen.
   - The HellForge planet catalogue includes Hive Lords as the built-in Terminid subfaction `hive-lords`. The installed
     C SDK can register enemies, squads, and replacements and gate them on existing director tags, but has no API for
     registering a subfaction or director tag.
   - This likely needs HellForge-side metadata/catalogue and planet UI support, plus a way to carry the selected
     subfaction into mission director conditions. First verify whether the game accepts and displays an unknown
     subfaction key; if not, identify the required game-data/UI hook and its compatibility risks.
   - The HellForge loader and launcher source are not in this repository, so core API work would need to happen there.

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
installation moves. Regenerate the cylinder OBJ with `python model/build_cylinder_obj.py`; then rebuild its unit data
with the CMake build, which stages the data spec and OBJ with the manifest and DLL. The manifest targets HellForge C
SDK 20. The enemy registration calls used by the prototype require SDK 17 or newer.
