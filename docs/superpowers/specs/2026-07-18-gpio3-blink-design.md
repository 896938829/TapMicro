# GPIO3 LED Blink Design

## Goal

Provide a minimal ESP-IDF application for first-time hardware verification on
the ESP32-C6. An LED connected with its anode to GPIO3 through a current-limiting
resistor and its cathode to ground will blink continuously.

## Behavior

- Configure GPIO3 as a push-pull output.
- Drive GPIO3 high for 500 ms so the LED is on.
- Drive GPIO3 low for 500 ms so the LED is off.
- Repeat indefinitely.

## Implementation

The application will use the ESP-IDF GPIO driver in `main/tap-micro.c`.
`app_main` will configure GPIO3 with `gpio_config`, then run a simple loop that
calls `gpio_set_level` and delays with FreeRTOS `vTaskDelay`.

The component registration will explicitly require the GPIO driver component if
the installed ESP-IDF version requires that dependency.

## Error Handling

GPIO configuration will be checked with `ESP_ERROR_CHECK`. A configuration
failure will therefore be reported through the standard ESP-IDF error handling
path instead of continuing with an invalid GPIO setup.

## Verification

- Build the project with the configured ESP-IDF toolchain and ESP32-C6 target.
- Confirm the firmware links without warnings or errors caused by the change.
- After flashing to hardware, visually confirm a 500 ms on / 500 ms off pattern.

Hardware flashing and visual confirmation require the connected development
board and are separate from the local build verification.
