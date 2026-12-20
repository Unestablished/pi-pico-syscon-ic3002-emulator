# PS3 Syscon IC3002 Thermal Sensor Emulator (RP2040 / Raspberry Pi Pico)

Hardware I2C slave emulator written in C using the official Raspberry Pi Pico SDK (`pico_i2c_slave`). Emulates the `IC3002` South Bridge ambient/board temperature sensor (`ADT75ARMZ` / `TMP75AIDGKR`, I2C address `0x49`) on PlayStation 3 `SEM-001` motherboards to resolve `A0A02033` and `A0A01214` instant RLOD faults.

## Symptoms & Syscon Error Codes Fixed
- **Immediate triple-beep and flashing red light (RLOD)** the instant rear standby power is switched ON (without pressing the power button).
- **Syscon Error Log codes:**
  - `A0A02033` / `A0902033` / `A0002033` — South Bridge Thermal Sensor SMBus/I2C communication error.
  - `A0A01214` — Thermal South Bridge Sense out-of-range (`0.00°C` / `0x0000` on `tmp 14`).

## How It Works
On `SEM-001` (and `COK-001` / `COK-002` / `DIA-001`) boards, `IC3002` is a local I2C temperature sensor (`ADT75` / `TMP75`) wired with `A0=1, A1=0, A2=0` (I2C address **`0x49`**). During standby initialization, the Mullion Syscon polls `0x49` and reads 2 bytes from register `0x00`. This firmware responds at `0x49` with `0x19, 0x00` (**`25.00°C`**).

> **Disclaimer:** Reporting a fixed `25.00°C` disables live South Bridge ambient temperature monitoring. Use this primarily for board diagnostics and bench verification, or ensure adequate chassis airflow if used long-term.

## Wiring (`SEM-001` `IC3002` Pads → Raspberry Pi Pico)
Remove the faulty `IC3002` chip (`MSOP-8`) from the motherboard before wiring:

| `SEM-001` `IC3002` Pad | Signal | Raspberry Pi Pico Pin | Notes |
| :--- | :--- | :--- | :--- |
| **Pad 1** | `SDA` (via `R3032` `47Ω`) | **GP0** (Physical Pin 1) | 3.3V open-drain I2C data |
| **Pad 2** | `SCL` | **GP1** (Physical Pin 2) | 3.3V open-drain I2C clock |
| **Pad 4 / 5 / 6** | `GND` | **GND** (Physical Pin 3 or 38) | Common ground reference |
| **Pad 8** *(optional)* | `+3.3V_THERMAL` | **VSYS** (Physical Pin 39) | Connect via **Schottky diode** (`1N5819`, stripe to Pico) if not using USB power |

### Power-Up Order
- **USB Bench Test:** Plug the Pico into USB *before* turning on the PS3's rear rocker switch so the I2C slave is already listening when the Syscon boots.
- **Self-Powered Install:** Wire `+3.3V_THERMAL` (Pad 8) or `+3.3V_EVER` through a low-drop Schottky diode (`1N5819`) to `VSYS` (Pin 39) so the Pico boots automatically with standby power.

## Building from Source (VS Code + Raspberry Pi Pico Extension)
1. Install **Visual Studio Code** and the official **Raspberry Pi Pico** extension.
2. Open this folder in VS Code (uses Pico SDK `v2.x`).
3. Click **Compile** in the bottom status bar to generate `build/ic_3002_emu.uf2`.
4. Hold **BOOTSEL** while plugging the Pico into USB and copy `ic_3002_emu.uf2` onto the `RPI-RP2` drive.
