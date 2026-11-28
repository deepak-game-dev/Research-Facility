# Research Facility

A third-person tactical sci-fi shooter built in Unreal Engine with C++ and Blueprints. The player infiltrates a locked-down underground research complex, neutralizes patrolling security guards, and completes a multi-stage escape sequence to reach the surface.

## Demo Video

▶️ [Watch Research Facility — C++ Third-Person Tactical Shooter Demo](https://youtu.be/dCkstGOV7Gg)

## Screenshots

| | | |
|---|---|---|
| ![Main menu](screenshots/main-menu.png) | ![Player death screen](screenshots/player-death.png) | ![Mission complete screen](screenshots/mission-complete.png) |
| Main menu | Player death screen | Mission complete screen |

## Gameplay

Starting from the entrance sector, the player must:

1. Locate a security keycard.
2. Breach the Control Room.
3. Access Security Terminal 1.
4. Restore facility power at the main generator.
5. Unlock the high-security exit sector.
6. Override Security Terminal 2.
7. Ride the two-button exit lift to the upper level to complete the mission.

Along the way the player fights patrolling AI guards, manages ammunition, and works through objective-locked doors and terminals.

```mermaid
flowchart LR
    A[Keycard] --> B[Control Room]
    B --> C[Security Terminal 1]
    C --> D[Restore Power]
    D --> E[Exit Sector Unlocked]
    E --> F[Security Terminal 2]
    F --> G[Exit Lift]
    G --> H[Mission Complete]
```

## Systems

- **Weapon system:** a two-step camera-to-muzzle line trace so shots leave the rifle barrel and land on the centered crosshair. Includes magazine and reserve ammo tracking, timed reloading, damage application, and equip and holster states.
- **Enemy AI:** AI Perception (sight, extended chase radius and last-known-location tracking) combined with Behavior Trees and NavMesh pathing through doorways. Encounter trigger zones track combat encounters.
- **Mission and objectives:** a state-driven progression system that enforces the objective chain across keycards, security terminals, power restoration and locked doors.
- **Exit lift:** a multi-floor elevator platform with independent Up and Down call buttons, unlocked only after the final terminal override.
- **UI:** main menu, objective and ammo HUD, centered crosshair, pause menu (P), death screen and mission complete screen.
- **Level design and lighting:** Start Room, Corridor, Control Room, Power Room and Exit Area, with uniform facility lighting and fixed post-process exposure for consistent visibility.

## Code overview

| Class | Responsibility |
|---|---|
| `ARF_WeaponBase` | Shooting, ammo, reloading, equip and holster state |
| `ARF_EnemyAIController` | Guard perception and decision making |
| `ARF_EnemyEncounterTrigger` | Combat encounter zones |
| `ARF_MissionManager` | Overall mission state |
| `ARF_ObjectiveManager` | Objective chain and progression |
| `ARF_Keycard` | Keycard pickup |
| `ARF_InteractiveDoor` | Objective-locked doors |
| `ARF_SecurityTerminal` | Terminal interaction |
| `ARF_PowerSystem` | Facility power and generator |
| `ARF_ExitTrigger` | Mission completion trigger |

Source files are in the `Source` folder.

## Building

Requirements: Unreal Engine with C++ support, and Visual Studio with the "Game development with C++" workload.

1. Clone the repository.
2. Right-click the `.uproject` file and choose **Generate Visual Studio project files**.
3. Open the generated `.sln` file and build the project in the **Development Editor** configuration.
4. Open the `.uproject` file and press Play.

> Note: this repository contains the C++ source, project configuration and documentation. Large art and level assets are not included because of their size.

## Links

- Portfolio: https://deepak-game-dev.github.io
- YouTube channel: https://www.youtube.com/@DeepakGameDev
- LinkedIn: https://www.linkedin.com/in/deepak-game-dev/
