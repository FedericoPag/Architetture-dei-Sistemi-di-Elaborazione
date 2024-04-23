# `led` lib

## Exports

- `LED_init()`, `LED_deinit()`
- `LED_On(led_num)`, `LED_Off(led_num)`
- `LED_Out(value[0-255])`

## Dependencies

- none

## Handlers required

- in reset handler: `LED_Out(0)`
