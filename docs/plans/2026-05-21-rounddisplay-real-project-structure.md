# Round Display Real Project Structure

## Goals

- Keep the hardware bring-up base separate from the real product code
- Reuse one small `round_display_port` module across future round-screen apps
- Make `src/` focus on business screens instead of board wiring

## Minimal Layout

- `src/main.cpp`: firmware entry, bootstraps the port and the first screen
- `src/app/`: app startup, state wiring, navigation hooks
- `src/screens/`: LVGL screens and reusable UI composition
- `src/services/`: sensors, BLE, Wi-Fi, storage, API adapters
- `lib/round_display_port/`: TFT, touch, LVGL tick/flush/input glue

## Migration Rule

- Keep board-specific constants in `round_display_port`
- Keep feature logic out of the port module
- Promote only stable hardware glue from the debug base into this project
