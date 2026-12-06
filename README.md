# Windows Dynamic Lighting

Native **Windows 11 Dynamic Lighting** (`USB HID LampArray`, Usage Page `0x59`) firmware for the **ATmega32U4** (Arduino Pro Micro / Leonardo) controlling **60 WS2812B addressable RGB LEDs**, built with the [LUFA](https://www.lufa-lib.org/) USB stack and [light_ws2812](https://github.com/cpldcpu/light_ws2812).

Because Windows Dynamic Lighting requires the standard HID LampArray protocol over USB, this firmware stores all USB and HID report descriptors in Flash (`PROGMEM`) to fit comfortably inside the ATmega32U4's 2.5 KB of SRAM alongside the 60-LED color buffer.

---

## Repository Structure

```text
WindowsDynamicLighting/
├── LUFA/                             # Bundled LUFA USB stack & DMBS build system
├── README.md
└── WindowsDynamicLighting/
    ├── Config/
    │   ├── AppConfig.h
    │   └── LUFAConfig.h              # Enables USE_FLASH_DESCRIPTORS & 64-byte endpoints
    ├── .gitignore                    # Excludes compiled AVR binaries & obj/
    ├── COMMANDS.md                   # Quick reference commands for building & flashing
    ├── Descriptors.c                 # USB Device, Configuration & HID LampArray descriptors
    ├── Descriptors.h                 # USB endpoint & string descriptor definitions
    ├── DynamicLighting.c             # Main loop & 6 LampArray HID report handlers
    ├── DynamicLighting.h             # Header & LUFA USB event prototypes
    ├── light_ws2812.c                # Lightweight AVR WS2812B LED driver
    ├── light_ws2812.h
    ├── ws2812_config.h               # Configures data output pin (Pin 5 / PC6)
    ├── Set-DeviceName.ps1            # PowerShell script to rename device in Device Manager
    └── makefile                      # AVR-GCC / LUFA build configuration
```

---

## Hardware Wiring

**Important:** Do **not** power 60 WS2812B LEDs directly from the ATmega32U4's `5V` or `VCC` pin. At full white brightness, 60 LEDs can draw up to **3.6A**, which will damage the board's voltage regulator or polyfuse.

| LED Strip Pin | Connect To | Notes |
| :--- | :--- | :--- |
| **DIN** (Data In) | **Arduino Pin 5 (`PC6`)** | Place a **330Ω – 470Ω resistor** in series near the strip |
| **5V** | **External 5V Power Supply (+)** | Use a 5V 4A+ power supply; add a **1000µF capacitor** across 5V & GND |
| **GND** | **External 5V Power Supply (-) & Board `GND`** | Common ground between the power supply and ATmega32U4 is mandatory |

---

## Building the Firmware (Windows / MSYS2)

### 1. Install MSYS2 & the AVR Toolchain
1. Download and install [MSYS2](https://www.msys2.org/).
2. Open **MSYS2 UCRT64** from the Windows Start Menu and update packages:
   ```bash
   pacman -Syu
   ```
3. Install `make`, `avr-gcc`, `avr-binutils`, `avr-libc`, and `avrdude`:
   ```bash
   pacman -S --needed make mingw-w64-ucrt-x86_64-avr-toolchain mingw-w64-ucrt-x86_64-avrdude
   ```

### 2. Compile `DynamicLighting.hex`
Navigate to the `WindowsDynamicLighting` directory inside your cloned repository (e.g., if cloned to `C:\Users\YourName\WindowsDynamicLighting`):
```bash
cd /c/Users/YourName/WindowsDynamicLighting/WindowsDynamicLighting
make
```
A successful build outputs **`DynamicLighting.hex`** (~5.1 KB Flash, ~275 bytes SRAM).

---

## Flashing to the ATmega32U4

1. Open **Windows Device Manager** (`Win + X` > **Device Manager**) and expand **Ports (COM & LPT)**.
2. Plug your ATmega32U4 board into USB and **double-tap RESET** (short `RST` to `GND` twice quickly) to enter bootloader mode for 8 seconds.
3. Note the bootloader `COM` port that appears (e.g., `COM7`), then immediately run:
   ```bash
   avrdude -p atmega32u4 -c avr109 -P COM7 -b 57600 -U flash:w:DynamicLighting.hex:i
   ```
   *(Replace `COM7` with your board's actual bootloader COM port.)*

---

## Using with Windows 11 Dynamic Lighting

1. Unplug and replug the ATmega32U4 board after flashing.
2. Open **Windows 11 Settings > Personalization > Dynamic Lighting**.
3. Toggle **Use Dynamic Lighting on my devices** to **On**.
4. Your strip will appear under **Connected devices** as **Karim's ATmega32U4 60-LED Dynamic Lighting**, ready for built-in Windows lighting effects (Solid color, Wave, Rainbow, Breathing, Gradient, etc.).

### Optional: Rename "USB Input Device" in Device Manager
Windows uses its generic `hidusb.sys` driver for Dynamic Lighting devices, which displays as **USB Input Device** in Device Manager by default. To display your custom product name in Device Manager without installing unsigned drivers:

1. Ensure the ATmega32U4 is plugged in.
2. Right-click **`Set-DeviceName.ps1`** inside `WindowsDynamicLighting/` and select **Run with PowerShell** (or run `.\Set-DeviceName.ps1` from PowerShell).
3. Approve the Administrator prompt—the script sets the `FriendlyName` registry key for `VID_03EB&PID_204F` and refreshes Device Manager automatically.

---

## Customization

* **Change the Device Name:** Edit `ProductString` in `Descriptors.c` (keep the `L` prefix for UTF-16 Unicode) and increment `ReleaseNumber` in `DeviceDescriptor` so Windows refreshes its USB descriptor cache:
  ```c
  const USB_Descriptor_String_t PROGMEM ProductString = USB_STRING_DESCRIPTOR(L"My Custom LED Strip");
  ```
* **Change the Number of LEDs:** Update `#define LAMP_COUNT 60` in `DynamicLighting.c` (and adjust `PositionXInMicrometers` spacing if desired), then run `make clean && make`.
* **Change the Data Pin:** Edit `#define ws2812_port` and `#define ws2812_pin` in `ws2812_config.h` (currently set to Port `C`, Pin `6` = Arduino Pin 5).
* **Change the Windows Settings Icon:** Edit `report->LampArrayKind` in `DynamicLighting.c` (`1` = Keyboard, `2` = Mouse, `3` = Game Controller, `4` = Peripheral, `5` = Scene/Ambient Lighting, `7` = Chassis), increment `ReleaseNumber` in `Descriptors.c`, and re-flash.
