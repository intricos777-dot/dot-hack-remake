# dot-hack-remake - Development Status

## Completed
- 3D character models (JSON + OBJ)
- World definitions (JSON)
- AI-reactive NPCs (2500-3000 per game, 10 reaction triggers each)
- Quest lines (story, side, final, hidden)
- Intro/victory/gameover/pause screens (JSON)
- Procedural textures (8 types)
- 3D model files (OBJ)
- Content manifests
- Launch scripts (Python)
- Desktop icons (.desktop)
- Steam shortcuts (shortcuts.vdf)
- Controller support (Xbox One S Controller mapped)
- Keyboard input (WASD + Q/E zoom)
- Sky blue background rendering

## Remaining Work
- Parameterize renderer with game-specific world/zone args — DONE (`te-sdl2-world --world/--disc/--chars/--textures`)
- Load game-specific textures into renderer — DONE (PNG decoder, 8 textures applied to objects)
- Load game-specific 3D models into renderer — DONE (rich character/monster/structure meshes from 21 definitions; OBJ export)
- Add lighting (directional + ambient) — DONE (Light struct, lit() shading, era-appropriate light colors in drawScene)
- Add player movement and collision — DONE (basic WASD movement + camera follow in MineOS::drawWorld; position persisted via SaveData pos_x/pos_z)
- Add combat system — DONE (dhack::CombatEngine wired into World state: random encounters, turn-based Slash/Thunder/Cure/Defend/Flee, drops, victory/defeat)
- Add HUD/UI overlay — DONE (HP/MP/corruption/location/pos HUD; pause menu with Save/Load/Exit; combat overlay)
- Add save/load system — DONE (mine::SaveSystem wired to pause menu: Save Game slot 1, Load Game slot 1, position + state persisted)
- Add skybox — DONE (drawSky gradient using Zone sky colors)
- Add bloom/post-processing — DONE (applyBloom glow pass in drawScene)
- Full game loop with game state management — DONE (ShellState Boot/Login/Desktop/World + pause/combat overlay; SaveData round-trip)
- Canon intro/outro screens rendered in-engine — DONE (intro menu from previous build)

## Engine
- Binary: /home/sin/Projects/twilight-elysium/build/te-sdl2-world
- Controller: Xbox One S Controller (detected)
- Renderer: SDL2 + OpenGL 4.6
- Background: Sky blue (0.4, 0.6, 0.9)
- Usage: `--world <json> --disc "" --chars <json> --textures <dir> --export-models <dir> [--headless]`

## Notes for Agents
- Asset paths: /home/sin/Projects/{game}/Content/
- Character data: /home/sin/Projects/{game}/characters/
- World data: /home/sin/Projects/{game}/worlds/
- NPC data: /home/sin/Projects/{game}/npcs/
- Quest data: /home/sin/Projects/{game}/quests/
- Screen data: /home/sin/Projects/{game}/screens/
- Textures: /home/sin/Projects/{game}/Content/Textures/
- Models: /home/sin/Projects/{game}/Content/Models/
