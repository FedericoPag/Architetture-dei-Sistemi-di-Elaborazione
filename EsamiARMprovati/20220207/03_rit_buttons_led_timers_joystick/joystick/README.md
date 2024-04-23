# `joystick` lib


## Exported handler

The handler for the **joystick** _should be set_ in the RIT handler as this peripheral cannot create interrupts.
It can be either self-defined or handled by the library. In the latter case, it is required to insert an handler in the RIT handler as defined below.

## Dependencies

- `utils`
  - `pinConnections.h`

## Usage

| Mode | Flags to be set | Library Functions | Handlers exported | Handlers required - reset | Handlers required - RIT |
| --- | --- | --- | --- | --- | --- |
| legacy usage | - | `JOY_updateStatus` | - | joy initialization (`JOY_init()`) | - |
| simulated interrupt with RIT | `_JOY_WITH_RIT` | - | `JOY_handler(JOY_direction)` | joy initialization (`JOY_init()`) _AND_ [RIT initialization](../RIT/README.md) | `JOY_RIThandler()` |
