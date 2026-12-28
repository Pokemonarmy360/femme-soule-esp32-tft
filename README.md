<p align="center">
  <img src="https://github.com/user-attachments/assets/4d2868c4-67e9-4981-b366-f8a0981ff694" alt="Femme Soule — ESP32 ILI9341 Video Player" width="100%">

</p>

<h1 align="center">Femme Soule — ESP32 ILI9341 Video Player</h1>

<p align="center">
  Full-color, <strong>no-SD-card</strong> MJPEG animation player featuring <strong>Femme Soule</strong> from <em>Drunken Goddess Reflux</em> (Japanese title: <em>Pukey Goddess Shot Trick</em>).<br>
  Inspired by viral <em>Love Me Not</em> ESP32 / ESP8266 OLED projects — upgraded for a <strong>2.8" ILI9341 color TFT display (320×240)</strong>.<br>
  Built with <a href="https://pokemonarmy360.github.io/esp32-video2h/"><strong>ESP32 Video2H</strong></a> (<a href="https://github.com/Pokemonarmy360/esp32-video2h">repo</a>)
</p>

---

## Preview (Full 12s, Muted Loop)

<p align="center">
  <img src="https://github.com/user-attachments/assets/f4f410db-62c9-4016-bd8e-37f4ff86398f" alt="Femme Soule 12-second muted looping preview" width="280">

</p>

<p align="center">
  <a href="reference_video.mp4">▶ Open full-quality 720×720 <code>reference_video.mp4</code></a>
</p>

> [!TIP]
> **Made with [ESP32 Video2H](https://pokemonarmy360.github.io/esp32-video2h/) ([GitHub repo](https://github.com/Pokemonarmy360/esp32-video2h))!**
> You can generate your own `video_data.h` right inside the free, browser-based **ESP32 Video2H** web app — no installs, no Python, no FFmpeg, and zero uploads. Supports MP4, WebM, MOV, and GIF for OLED, Color TFT, and E-Paper displays.

---

## Highlights

- **Full-color 240×240 @ 15 FPS playback** centered on the 320×240 landscape display (full vertical height, clean black side bars, zero distortion)
- **No SD card required** — all 181 baseline JPEG frames live in internal flash (`PROGMEM` in `video_data.h`, **2.08 MB** payload)
- **Zero extra switches or buttons** — boots straight into the looping animation
- **Flicker-free rendering** — `JPEGDEC` decodes directly from flash inside a single `startWrite()` / `endWrite()` SPI transaction per frame
- **Drift-free FPS pacing** — timestamp-locked loop timing instead of plain `delay()`
- **Cross-chip ESP32 support** — works on **ESP32-C5**, **ESP32-S3**, and **classic ESP32**

---

## Board Compatibility

| Board | Compatible? | Notes |
| :--- | :---: | :--- |
| **ESP32-C5** | ✅ Tested | Waveshare **ESP32-C5-WIFI6-KIT** (`N32R8` — 32 MB Flash / 8 MB PSRAM) |
| **ESP32-S3** | ✅ Yes | Update the SPI pin `#define`s at the top of the `.ino` to match your board |
| **Classic ESP32** (`WROOM` / `WROVER`) | ✅ Yes | Update the SPI pin `#define`s at the top of the `.ino` to match your board |

> **Flash & RAM requirements:** This exact 12-second clip compiles to **`2.45 MB` flash** and **`37 KB` SRAM (`11%`)**. Any ESP32 / ESP32-S3 / ESP32-C5 with a **`3MB APP` partition** works (even 4 MB flash with `Huge APP`, no PSRAM needed). **8 MB / 16 MB / 32 MB flash + 8 MB PSRAM** boards (such as the `N32R8`) give you plenty of extra room if you want to embed longer or higher-FPS edits.

---

## Repository Files

| File | Description |
| :--- | :--- |
| `femme-soule-drunken-goddess-reflux-esp32c5-ili9341.ino` | Main Arduino IDE sketch (keep `video_data.h` in the same folder) |
| `video_data.h` | 181 baseline JPEG frames (`240×240`, 4:2:0, `q=75`, ~2.08 MB payload) + offset/length tables |
| `reference_video.mp4` | Original 12.19 s (`720×720`, 30 FPS) reference clip used to build `video_data.h` |
| `LICENSE` | MIT License (covers the code and docs; see [License](#license)) |
| `README.md` | Wiring diagram, Arduino IDE setup, and how it works |

---

## Hardware Used (Tested Setup)

- **Board:** Waveshare **ESP32-C5-WIFI6-KIT** (`ESP32-C5-WROOM-1-N32R8` — **32 MB Flash**, **8 MB PSRAM**, 240 MHz RISC-V)
- **Display:** **SmartElex 2.8" TFT LCD Touch Display** (**ILI9341** 240×320 SPI + **XPT2046** touch)
- **Power / Flashing:** **UART USB-C port**

> **Wiring note:** Follows the Bruce `ESP32-C5-tft` pinout with **only `SCK` moved from `GPIO 6` → `GPIO 8`**, because `GPIO 6` connects to the onboard battery voltage divider (`BAT_ADC`) on the Waveshare ESP32-C5-WIFI6-KIT.

---

## Wiring Diagram (ESP32-C5 + SmartElex 2.8" ILI9341)

### Display Pins

| SmartElex Pin | ESP32-C5 GPIO | Notes |
| :--- | :--- | :--- |
| **VCC** | **3.3V** | *Check the `J1` solder jumper on the back: `J1` closed = `3.3V`, `J1` open = expects `5V` into onboard regulator* |
| **GND** | **GND** | Common ground |
| **RESET** | **RST / EN** | Tied to board reset (`TFT_RST = -1` in code) |
| **DC** | **GPIO 24** | Data / Command |
| **CS** | **GPIO 23** | Display Chip Select |
| **SCK** | **GPIO 8** | **Changed from `GPIO 6`** (avoids `BAT_ADC`) |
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

### ASCII Schematic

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

- Wire directly (no 10kΩ resistors needed; ESP32 logic is 3.3V).
- **Never use `GPIO 15`** on the ESP32-C5 N32R8 (reserved internally for 8 MB PSRAM).
- Flash via the **UART USB-C port**.
- Using **ESP32** or **ESP32-S3**? Just wire your ILI9341 to your board's SPI pins and edit the `#define TFT_*` lines at the top of the `.ino`.

---

## Arduino IDE Setup & Required Settings

### 1. Board Package
1. **File → Preferences** → add to *Additional Boards Manager URLs*:
   ```text
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
2. **Tools → Board → Boards Manager** → install **`esp32`** (by Espressif Systems, **`3.3.x`** or newer for ESP32-C5).

### 2. Required Libraries
**Sketch → Include Library → Manage Libraries...**:
- **`Adafruit GFX Library`** *(accept dependencies such as Adafruit BusIO)*
- **`Adafruit ILI9341`**
- **`JPEGDEC`** *(by Larry Bank — **`v1.8.2` or newer** for ESP32-C5 RISC-V compatibility)*

### 3. **Tools** Menu Settings (ESP32-C5 N32R8)

| Setting | Value | Why It Matters |
| :--- | :--- | :--- |
| **Board** | `ESP32C5 Dev Module` | Targets ESP32-C5 (pick your matching board for ESP32 / ESP32-S3) |
| **Port** | *COM port for UART USB-C* | Flashing & Serial Monitor |
| **USB CDC On Boot** | `"Disabled"` | Routes `Serial` through the UART USB-C port |
| **CPU Frequency** | `"240MHz (WiFi)"` | Maximum JPEG decode speed |
| **Flash Frequency** | `"80MHz"` | Fast flash reads |
| **Flash Mode** | `"QIO"` | Optimal throughput |
| **Flash Size** | **`"32MB (256Mb)"`** *(or `"16MB (128Mb)"` if 32MB isn't listed)* | **Don't leave on `"4MB (32Mb)"`!** Lowercase `Mb` is megabits (`32Mb` = 4 MB). N32R8 has **32 MB = 256 Mb**. |
| **Partition Scheme** | **`"16M Flash (3MB APP/9.9MB FATFS)"`** *(or any option with ≥ `3MB APP`)* | **Fixes `Sketch too big`!** Compiled sketch is ~`2.45 MB` (`2,571,618` bytes), exceeding the default `1.25 MB` app partition (`1,310,720` bytes). |
| **PSRAM** | `"Enabled"` | Matches the N32R8's 8 MB PSRAM |
| **Erase All Flash Before Sketch Upload** | **`"Enabled"`** *(first upload only)* | Cleanly wipes previous firmware (such as Bruce). Turn back to `"Disabled"` afterward for faster re-uploads. |
| **Upload Speed** | `"921600"` | Drop to `"115200"` if uploads time out |
| **JTAG Adapter / Matter / Zigbee** | `"Disabled"` | Unused |

### 4. Upload
1. Open `femme-soule-drunken-goddess-reflux-esp32c5-ili9341.ino` (`video_data.h` opens as the second tab automatically).
2. Confirm the **Tools** settings above and click **Upload (→)**.
3. *Stuck at `Connecting........`?* Hold **`BOOT`**, tap **`RST`**, wait ~1 second, then release **`BOOT`**.
4. Open Serial Monitor at **`115200` baud** to see the actual measured loop FPS.

---

## How It Works

1. **Frame Extraction:** `reference_video.mp4` (`720×720`, 12.19 s, 30 FPS) is resampled to **`240×240` @ `15 FPS`** (**181 frames**) using Lanczos scaling.
2. **MJPEG Encoding:** Each frame is lightly sharpened and encoded as a **baseline JPEG** (4:2:0, non-progressive, `q=75`) totaling **`2,185,601` bytes (`2.08 MB`)** (~12 KB/frame).
3. **Flash Storage (`PROGMEM`):** All frames are stored sequentially in `const uint8_t VIDEO_DATA[] PROGMEM` inside `video_data.h`, indexed by `FRAME_OFFSETS[181]` and `FRAME_LENGTHS[181]`.
4. **Shared SPI Safety:** `setup()` sets `TFT_BL` (`GPIO 25`) `HIGH` and holds `TOUCH_CS` (`GPIO 1`) `HIGH` so the XPT2046 stays quiet on the shared SPI bus.
5. **Fast Decoding:** `JPEGDEC::openFLASH()` decodes directly from flash into `RGB565_LITTLE_ENDIAN` MCU blocks and streams them with `tft.setAddrWindow()` + `tft.writePixels()` inside one `startWrite()` / `endWrite()` SPI transaction per frame.
6. **Exact Loop Pacing:** Frame deadlines are computed from `loopStartMs + ((i + 1) * 1000) / VIDEO_FPS`, eliminating cumulative timing drift.

### Compiled Footprint (ESP32-C5)
- **Program Storage:** `2,571,618` bytes (~`2.45 MB`)
- **Dynamic Memory (Globals):** `37,084` bytes (`11%` of `327,680` bytes)

---

## Troubleshooting

- **White or blank screen:** Verify `LED → GPIO 25`, `SCK → GPIO 8` (not `GPIO 6`), and `RESET → RST / EN`.
- **Glitchy pixels or colors:** Lower `#define SPI_HZ 27000000` to `16000000` for longer jumper wires.
- **Slightly below 15 FPS:** Raise `#define SPI_HZ` to `40000000` if wires are short.
- **Upside-down image:** Change `tft.setRotation(1);` to `tft.setRotation(3);`.
- **Dim screen on 3.3V:** Check the **`J1`** jumper on the back of the SmartElex module (`open` expects 5V into the onboard regulator; `closed` bypasses it for 3.3V).

---

## License

The Arduino sketch and documentation (`README.md`) are released under the **MIT License** — see [LICENSE](LICENSE).

> **Third-party media exclusion:** The MIT License covers **the code and documentation only**. It does **not** grant rights to `reference_video.mp4`, the preview GIF, the banner, the frames inside `video_data.h`, or the **Femme Soule** / ***Drunken Goddess Reflux*** (***Pukey Goddess Shot Trick***) character and artwork. All rights to the original game, character, and referenced edit belong to their respective owners. If you are a rights holder and want the media removed, please open an issue.

---

## Author

Created and developed by [@Pokemonarmy360](https://github.com/Pokemonarmy360) — Concept, design, testing, and development.

---

## 💖 Support / Contact

Want to test builds, share feedback, or support this project? Connect directly:

[![GitHub](https://img.shields.io/badge/GitHub-Pokemonarmy360-%23121011.svg?style=flat&logo=github&logoColor=white)](https://github.com/Pokemonarmy360) [![Instagram](https://img.shields.io/badge/Instagram-Pokemonarmy360-%23E4405F.svg?style=flat&logo=instagram&logoColor=white)](https://www.instagram.com/pokemonarmy360/) [![Discord](https://img.shields.io/badge/Discord-Pokemonarmy360%20Server-%235865F2.svg?style=flat&logo=discord&logoColor=white)](https://discord.gg/gxNmbHDCXB)

- 🐙 **GitHub:** [@Pokemonarmy360](https://github.com/Pokemonarmy360)
- 📸 **Instagram:** [Pokemonarmy360](https://www.instagram.com/pokemonarmy360/)
- 💬 **Discord Server:** [Pokemonarmy360](https://discord.gg/gxNmbHDCXB)
