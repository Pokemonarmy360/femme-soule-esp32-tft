# Femme Soule — Drunken Goddess Reflux (*Pukey Goddess Shot Trick*) ESP32-C5 ILI9341 Video Player

A full-color, **no-SD-card** **ESP32-C5** animation player featuring **Femme Soule** from ***Drunken Goddess Reflux*** (known in Japan as ***Pukey Goddess Shot Trick***) — inspired by the viral *Love Me Not* ESP32/ESP8266 OLED animation projects, upgraded for a **2.8-inch color TFT display (SmartElex ILI9341, 320×240)**.

Plays a crisp **12.19-second, 240×240 @ 15 FPS full-color MJPEG edit** directly from internal flash (**2.08 MB** payload) with **zero SD card, zero extra buttons, and zero flicker**.

---

## Features

- **Full-color 240×240 @ 15 FPS playback** centered on the 320×240 landscape screen (native full height, zero distortion, clean black side bars)
- **No SD card required** — all 181 baseline JPEG frames are stored in internal flash (`PROGMEM` in `video_data.h`)
- **Zero extra switches or wiring mods** — boots straight into the looping animation
- **Fast, flicker-free rendering** — decodes straight from flash via `JPEGDEC` inside a single `startWrite()` / `endWrite()` SPI transaction per frame
- **Drift-free FPS pacing** — timestamp-locked loop timing instead of fixed `delay()`
- **Waveshare ESP32-C5-WIFI6-KIT safe wiring** — moves SPI `SCK` from `GPIO 6` → `GPIO 8` to avoid the onboard `BAT_ADC` voltage divider

---

## Repository Files

| File | Description |
| :--- | :--- |
| `femme-soule-drunken-goddess-reflux-esp32c5-ili9341.ino` | Main Arduino IDE sketch (open this file; keep `video_data.h` in the same folder) |
| `video_data.h` | 181 baseline JPEG frames (`240×240`, 4:2:0, `q=75`, ~2.08 MB binary payload) + offset/length tables |
| `reference_video.mp4` | Original 12.19 s (`720×720`, 30 FPS) reference edit used to generate `video_data.h` |
| `LICENSE` | MIT License (covers the sketch code and documentation; see [License](#license)) |
| `README.md` | Wiring diagram, Arduino IDE settings, and technical breakdown |

---

## Hardware Used

- **Board:** Waveshare **ESP32-C5-WIFI6-KIT** (`ESP32-C5-WROOM-1-N32R8` — **32 MB Flash**, **8 MB PSRAM**, 240 MHz RISC-V)
- **Display:** **SmartElex 2.8" TFT LCD Touch Display** (**ILI9341** 240×320 SPI display + **XPT2046** touch controller)
- **Power / Flashing:** **UART USB-C port** on the ESP32-C5 kit

> **Note:** This wiring is based on the Bruce `ESP32-C5-tft` pinout with **only `SCK` moved from `GPIO 6` to `GPIO 8`** because `GPIO 6` is wired to the onboard battery voltage divider (`BAT_ADC`) on the Waveshare ESP32-C5-WIFI6-KIT.

---

## Wiring Diagram

### Display Pins (SmartElex 2.8" ILI9341 → ESP32-C5)

| SmartElex Pin | ESP32-C5 GPIO | Notes |
| :--- | :--- | :--- |
| **VCC** | **3.3V** | *Check the `J1` solder jumper on the back of the display: `J1` closed = `3.3V`, `J1` open = expects `5V` into onboard regulator* |
| **GND** | **GND** | Common ground |
| **RESET** | **RST / EN** | Tied to board reset (`TFT_RST = -1` in code) |
| **DC** | **GPIO 24** | Data / Command |
| **CS** | **GPIO 23** | Display Chip Select |
| **SCK** | **GPIO 8** | **Changed from `GPIO 6`** (avoids `BAT_ADC` on Waveshare C5-WIFI6-KIT) |
| **SDI (MOSI)** | **GPIO 7** | SPI Data In |
| **SDO (MISO)** | **GPIO 2** | SPI Data Out |
| **LED (Backlight)** | **GPIO 25** | Driven `HIGH` in `setup()` |

### Touch Pins (XPT2046 — Shared SPI Bus)

| Touch Pin | ESP32-C5 GPIO | Notes |
| :--- | :--- | :--- |
| **T_CLK** | **GPIO 8** | Shared with `SCK` |
| **T_DIN** | **GPIO 7** | Shared with `SDI (MOSI)` |
| **T_DO** | **GPIO 2** | Shared with `SDO (MISO)` |
| **T_CS** | **GPIO 1** | Held `HIGH` in `setup()` so touch doesn't clash on SPI |
| **T_IRQ** | *Not connected* | Leave empty |

### ASCII Wiring Diagram

```text
ESP32-C5 (N32R8)                    SmartElex 2.8" ILI9341
----------------                    ----------------------
3.3V     -------------------------> VCC
GND      -------------------------> GND
RST / EN -------------------------> RESET
GPIO 24  -------------------------> DC
GPIO 23  -------------------------> CS
GPIO 8   ---+---------------------> SCK       (CHANGED from GPIO 6)
            +---------------------> T_CLK     (touch)
GPIO 7   ---+---------------------> SDI(MOSI)
            +---------------------> T_DIN     (touch)
GPIO 2   ---+---------------------> SDO(MISO)
            +---------------------> T_DO      (touch)
GPIO 25  -------------------------> LED (Backlight)
GPIO 1   -------------------------> T_CS      (touch, kept HIGH in code)
                                    T_IRQ     (leave empty)
```

### Hardware Notes
- **Direct 3.3V logic:** Wire directly — no 10kΩ resistors or level shifters needed for the ESP32-C5.
- **Never use `GPIO 15`:** Reserved internally for the 8 MB PSRAM on the N32R8 module.
- **Flash via the UART USB-C port** (not the native USB port if you want Serial Monitor output with `USB CDC On Boot: Disabled`).
- **If using Bruce firmware with this same wiring:** change SPI clock `GPIO 6` → `GPIO 8` in `boards/ESP32-C5-tft/`.

---

## Arduino IDE Setup & Required Settings

### 1. Board Package
1. Open **File → Preferences** and add to *Additional Boards Manager URLs*:
   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
2. Open **Tools → Board → Boards Manager**, search **`esp32`** (by Espressif Systems), and install **`3.3.x` or newer**.

### 2. Required Libraries
Open **Sketch → Include Library → Manage Libraries...** and install:
- **`Adafruit GFX Library`** *(accept dependencies such as Adafruit BusIO)*
- **`Adafruit ILI9341`**
- **`JPEGDEC`** *(by Larry Bank — install **`v1.8.2` or newer** for ESP32-C5 RISC-V compatibility)*

### 3. Required **Tools** Menu Settings (Important!)

| Setting | Value | Why It Matters |
| :--- | :--- | :--- |
| **Board** | `ESP32C5 Dev Module` | Targets ESP32-C5 RISC-V |
| **Port** | *COM port for UART USB-C* | Flashing & Serial Monitor |
| **USB CDC On Boot** | `"Disabled"` | Routes `Serial` through the UART USB-C port |
| **CPU Frequency** | `"240MHz (WiFi)"` | Maximum decode speed |
| **Flash Frequency** | `"80MHz"` | Fast flash reads for JPEG frames |
| **Flash Mode** | `"QIO"` | Optimal flash throughput |
| **Flash Size** | **`"32MB (256Mb)"`** *(or `"16MB (128Mb)"` if 32MB isn't listed)* | **Do NOT leave on `"4MB (32Mb)"`!** Lowercase `Mb` is megabits (`32Mb` = only 4 MB). The N32R8 board has **32 MB = 256 Mb**. |
| **Partition Scheme** | **`"16M Flash (3MB APP/9.9MB FATFS)"`** *(or any option with ≥ `3MB APP`)* | **Fixes `Sketch too big`!** The compiled sketch is ~`2.45 MB` (`2,571,618` bytes), which exceeds the default `1.25 MB` app partition (`1,310,720` bytes). |
| **PSRAM** | `"Enabled"` | Matches the N32R8's 8 MB PSRAM |
| **Erase All Flash Before Sketch Upload** | **`"Enabled"`** *(first upload only)* | Cleanly wipes previous firmware (like Bruce) and old partition/NVS tables. Switch back to `"Disabled"` afterward for faster re-uploads. |
| **Upload Speed** | `"921600"` | Drop to `"115200"` if uploads time out |
| **JTAG Adapter / Matter / Zigbee** | `"Disabled"` | Not used by this sketch |

> **Why did Arduino IDE say "Sketch too big" on a 32 MB board?**
> By default, Arduino IDE assumes a 4 MB chip and reserves only **`1.25 MB`** for your sketch (`APP0`), leaving the rest for OTA backups and SPIFFS. Changing **Flash Size** + **Partition Scheme** to a **`3MB APP`** layout fixes it immediately.

### 4. Upload
1. Open `femme-soule-drunken-goddess-reflux-esp32c5-ili9341.ino` in Arduino IDE (`video_data.h` automatically opens as a second tab).
2. Double-check the **Tools** settings above.
3. Click **Upload (→)**.
4. *If it stalls at `Connecting........`:* hold **`BOOT`**, tap **`RST`**, wait ~1 second, and release **`BOOT`**.
5. Open Serial Monitor at **`115200` baud** to see the actual measured loop FPS.

---

## How It Works

1. **Frame Extraction:** `reference_video.mp4` (`720×720`, 12.19 s, 30 FPS) is decoded with FFmpeg and scaled using high-quality **Lanczos** resampling to **`240×240` @ `15 FPS`** (**181 frames**).
2. **MJPEG Encoding:** Each frame is slightly sharpened and saved as a **baseline JPEG** (4:2:0 chroma subsampling, `progressive=False`, quality `q=75`) via Pillow. Total payload: **`2,185,601` bytes (`2.08 MB`)** — average ~12 KB/frame.
3. **Flash Storage (`PROGMEM`):** All 181 JPEG frames are concatenated into one flat `const uint8_t VIDEO_DATA[] PROGMEM` array in `video_data.h`, indexed by `FRAME_OFFSETS[181]` and `FRAME_LENGTHS[181]`.
4. **Shared-SPI Bus Safety:** `setup()` drives `TFT_BL` (`GPIO 25`) `HIGH` to turn on the backlight and holds `TOUCH_CS` (`GPIO 1`) `HIGH` so the XPT2046 touch controller stays deselected while sharing `SCK`, `MOSI`, and `MISO`.
5. **Fast Decoding & Rendering:** For each frame, `JPEGDEC::openFLASH()` reads directly from flash with zero copying, decodes MCU blocks in `RGB565_LITTLE_ENDIAN` format, and pushes each block directly via `tft.setAddrWindow()` + `tft.writePixels()` inside **one `tft.startWrite()` / `tft.endWrite()` SPI transaction per frame**.
6. **Drift-Free Timing:** Each frame waits until `loopStartMs + ((i + 1) * 1000) / VIDEO_FPS`, keeping playback locked to **15 FPS** without cumulative drift.

### Compiled Footprint (ESP32-C5)
- **Flash (Program Storage):** `2,571,618` bytes (~`2.45 MB` — fits easily in a `3 MB APP` partition)
- **SRAM (Global Variables):** `37,084` bytes (`11%` of `327,680` bytes)

---

## Troubleshooting & Tweaks

- **White or blank screen:** Check that `LED` is wired to `GPIO 25`, `SCK` is wired to `GPIO 8` (not `GPIO 6`), and `RESET` goes to `RST / EN`.
- **Glitchy pixels or colors:** Lower `#define SPI_HZ 27000000` to `16000000` if using long Dupont jumper wires.
- **Slightly under 15 FPS:** If your jumper wires are short, raise `#define SPI_HZ 27000000` to `40000000`.
- **Upside-down image:** Change `tft.setRotation(1);` to `tft.setRotation(3);`.
- **Dim screen on 3.3V:** Check the **`J1`** jumper on the back of the SmartElex 2.8" module (`open` expects 5V into the onboard regulator; `closed` bypasses it for 3.3V).

---

## License

The Arduino sketch (`femme-soule-drunken-goddess-reflux-esp32c5-ili9341.ino`) and documentation (`README.md`) are released under the **MIT License** — see [LICENSE](LICENSE).

> **Third-party media exclusion:** The MIT License applies **only to the code and documentation**. It does **not** grant rights to `reference_video.mp4`, the embedded video frames inside `video_data.h`, or the character **Femme Soule** / ***Drunken Goddess Reflux*** (***Pukey Goddess Shot Trick***) artwork. All rights to the original game, character, and referenced edit belong to their respective owners.

## Credits & Notice

- Inspired by the popular DIY *Love Me Not* ESP32 / ESP8266 OLED animation community projects.
- Character: **Femme Soule** from ***Drunken Goddess Reflux*** (Japanese title: ***Pukey Goddess Shot Trick***).
- Non-commercial fan electronics demo showing embedded MJPEG playback on an ESP32-C5 + ILI9341 display. If you are a rights holder and would like the reference video/frames removed, please open an issue.
