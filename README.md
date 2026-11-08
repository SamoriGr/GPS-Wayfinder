# GPS Wayfinder

GPS Wayfinder is an embedded navigation project inspired by waypoint indicators in video games.

The goal is to create a handheld device that continuously points an on-screen arrow toward a selected real-world destination.

The system will use:

- GPS to determine the current location
- A magnetometer/compass to determine device heading
- Embedded C for navigation and control logic
- A display to show the direction and distance to the destination
- A custom STM32-based PCB in a later hardware revision

## Planned Architecture

```text
GPS ──UART──► STM32
               │
Compass ─I²C───┤
               │
Display ◄─SPI──┘
```

The device will calculate the bearing from the current GPS coordinates to the selected waypoint, compare that bearing with the current compass heading, and rotate the displayed arrow accordingly.

## Project Status

🚧 In Development

Current goals:

- Select development hardware
- Prototype GPS communication
- Read compass heading data
- Implement bearing calculations
- Display a rotating navigation arrow
- Design a custom PCB in KiCad
- Validate the final hardware
