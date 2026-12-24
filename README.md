# ZERO – The Descent (Unreal Engine 5)

This repository is the C++ gameplay foundation for a third-person dark-fantasy action RPG. It is not a finished MMORPG or a complete visual game yet. It contains no character, monster, environment, animation, or VFX asset files; those are required for the anime 3D look and need to be added with their licences.

## Open the project

1. Install Unreal Engine 5 through the Epic Games Launcher.
2. Clone or download this repository.
3. Open `Zero.uproject` in Unreal Editor and allow it to generate project files and compile the C++ module.
4. Create a level, add a `PlayerStart`, and set the level as the editor startup map. Press Play to test movement and combat logic.
5. To see the intended art direction, create Blueprint children of `ZeroCharacter` and `ZeroEnemyCharacter`, assign licensed skeletal meshes and animation blueprints, set the player Blueprint as the level's default pawn, and place enemy Blueprint instances in the level.

The project intentionally does not bundle third-party art. For a first visual pass, use a properly licensed rigged anime character, a matching sword/attack animation set, and one dark-fantasy environment and enemy pack. Import skeletal assets as FBX, retarget animations to the chosen character skeleton, and assign the attack montage to the combat component. Blueprint `OnCombatAction` events are provided for connecting Niagara effects, hit reactions, and skill telegraphs.

## Included gameplay foundation

- Third-person camera, WASD movement, sprint, jump, and dodge.
- Three-hit sword combo with forward hit detection and optional animation montage.
- Sword Aura (unlocks at level 299), Frost Nova (295), and Meteor (290), each with cooldowns.
- Basic enemy pursuit, melee attacks, health, and defeat handling.
- Descent level setter clamped to 0–300 and Blueprint events for health and combat feedback.

Controls: WASD move, mouse look, Shift sprint, Space jump, K dodge, J or left-click attack, 1–3 skills.

## GitHub and testing

GitHub stores the source and assets; it does not run Unreal Engine projects or host a playable UE5 build like GitHub Pages does for a static HTML game. Build a Windows or Linux package from Unreal Editor to test it outside the editor. Do not commit generated `Binaries`, `Intermediate`, `Saved`, or `DerivedDataCache` folders.

## Current limitations

This is a single-player prototype foundation. It has no multiplayer networking, accounts, quest system, loot persistence, production UI, final level, or art assets. The previous HTML prototype is a design reference and is not part of the Unreal runtime.
