# Karim Dynamic Lighting

Native **Windows 11 Dynamic Lighting** (`HID LampArray`, Usage Page `0x59`) controller firmware for **ATmega32U4** boards (Arduino Pro Micro, Leonardo, etc.) driving **60 addressable WS2812B RGB LEDs**, built with [LUFA](https://github.com/abcminiuser/lufa) and [light_ws2812](https://github.com/cpldcpu/light_ws2812).

## Repository Structure

```text
LUFA/
└── WindowsDynamicLighting/
    ├── Config/
    │   ├── AppConfig.h
    │   └── LUFAConfig.h
    ├── Descriptors.c
    ├── Descriptors.h
    ├── DynamicLighting.c
    ├── DynamicLighting.h
    ├── light_ws2812.c
    ├── light_ws2812.h
    ├── ws2812_config.h
    └── makefile
```

*(Note: Ensure `LUFA_PATH = ../LUFA` is set in `makefile` so it points directly to the `LUFA` core folder one level up.)*

## Features

* **Native Windows 11 Support:** Implements the full USB HID `LampArray` specification (Usage Page `0x59`, Usage `0x01`)—no third-party background software (SignalRGB, OpenRGB, etc.) required.
* **Low Memory Footprint:** Stores USB descriptors and strings in Flash (`PROGMEM`) and computes per-LED 3D coordinates on the fly, keeping SRAM usage minimal (~11% of the ATmega32U4's 2.5 KB).
* **High-Speed Updates:** Uses a 64-byte Interrupt OUT endpoint (`EP2`) alongside Control/Feature endpoints to process `LampMultiUpdateReport` and `LampRangeUpdateReport` packets smoothly.

## Hardware Wiring

1. **Data (`DIN`):** Connect the LED strip's data input to **Arduino Pin 5 (`PC6`)** on the ATmega32U4 through a **330Ω–470Ω** resistor.
2. **Power (`5V` & `GND`):** Power the 60-LED strip from a dedicated **5V power supply** (60 LEDs at full white draw up to ~3.6A; do not power the strip from the microcontroller's `VCC` pin).
3. **Common Ground:** Connect the external power supply's `GND` directly to the ATmega32U4's `GND` pin.
4. **Decoupling Capacitor (Recommended):** Place a **1000µF** capacitor across the 5V and GND terminals of the external power supply.

## Prerequisites (Windows + MSYS2)

1. Install [MSYS2](https://www.msys2.org/) and open the **MSYS2 UCRT64** terminal.
2. Update packages and install `make` and the AVR-GCC toolchain:
   ```bash
   pacman -Syu
   pacman -S --needed make mingw-w64-ucrt-x86_64-avr-toolchain mingw-w64-ucrt-x86_64-avrdude
   ```
3. Ensure the UCRT64 binaries are in your `PATH`:
   ```bash
   export PATH="/ucrt64/bin:$PATH"
   ```

## Building the Firmware

Navigate to the project directory inside MSYS2 and run `make`:

```bash
cd /path/to/LUFA/WindowsDynamicLighting
make
```

This compiles the source files and generates `DynamicLighting.hex`.

## Flashing to the ATmega32U4

1. Open **Windows Device Manager** and expand **Ports (COM & LPT)**.
2. **Double-tap RESET** on your ATmega32U4 board (short `RST` to `GND` twice within 1 second) to enter bootloader mode for 8 seconds, and note the temporary bootloader port (e.g., `COM7`).
3. Flash `DynamicLighting.hex` using `avrdude` (replace `COM7` with your port):
   ```bash
   avrdude -p atmega32u4 -c avr109 -P COM7 -b 57600 -U flash:w:DynamicLighting.hex:i
   ```
4. Unplug and replug the board, then open **Windows 11 Settings > Personalization > Dynamic Lighting** to configure effects and brightness.

## Customization

* **Change Device Display Name:**
  1. Edit `ProductString` in `Descriptors.c`:
     ```c
     const USB_Descriptor_String_t PROGMEM ProductString = USB_STRING_DESCRIPTOR(L"Karim Dynamic Lighting");
     ```
  2. Increment `ReleaseNumber` in `DeviceDescriptor` (e.g., `VERSION_BCD(0,0,3)`) so Windows refreshes its cached USB device name.
  3. Rebuild with `make` and re-flash.
* **Change LED Count:** Update `#define LAMP_COUNT 60` in `DynamicLighting.c` and adjust `PositionXInMicrometers` / `BoundingBoxWidthInMicrometers` to match your strip's physical length.
* **Change Data Pin:** Edit `#define ws2812_port` and `#define ws2812_pin` in `ws2812_config.h`.
