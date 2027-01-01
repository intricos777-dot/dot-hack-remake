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
- Add lighting (directional + ambient) — in progress (world shader has directional light)
- Add player movement and collision — TODO
- Add combat system — TODO (engine has combat scaffold in legend_of_dragoon)
- Add HUD/UI overlay — TODO
- Add save/load system — TODO
- Add bloom/post-processing — TODO
- Add skybox — TODO (sky.png loaded; world sky color per zone)
- Full game loop with game state management — TODO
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
