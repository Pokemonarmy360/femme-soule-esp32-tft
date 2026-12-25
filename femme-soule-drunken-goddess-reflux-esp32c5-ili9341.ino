/*
 * Full-Color 240x240 @ 15 FPS MJPEG Video Player (NO SD CARD)
 * Target: Waveshare ESP32-C5-WIFI6-KIT (N32R8: 32MB Flash, 8MB PSRAM)
 *         + SmartElex 2.8" ILI9341 (320x240)
 *
 * Required Libraries (Arduino Library Manager):
 * - Adafruit GFX Library
 * - Adafruit ILI9341
 * - JPEGDEC (by Larry Bank)
 *
 * Arduino IDE Tools Settings:
 * - Board:            ESP32C5 Dev Module (via UART USB-C port)
 * - Flash Size:       32MB (or 16MB/8MB if 32MB isn't listed)
 * - Partition Scheme: Huge APP (3MB No OTA/1MB SPIFFS)   <-- IMPORTANT!
 * - PSRAM:            Enabled
 * - Erase All Flash:  Enabled (first upload over Bruce; Disabled after)
 */

#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <JPEGDEC.h>

#include "video_data.h"

// ===================== YOUR EXACT WIRING =====================
#define TFT_SCK   8     // Changed from 6 -> 8 for Waveshare C5-WIFI6-KIT
#define TFT_MOSI  7
#define TFT_MISO  2
#define TFT_CS    23
#define TFT_DC    24
#define TFT_RST   -1    // Connected to board RST / EN
#define TFT_BL    25    // Backlight pin
#define TOUCH_CS  1     // Kept HIGH so XPT2046 doesn't clash on SPI

// ===================== DISPLAY CONFIG ========================
#define SCREEN_W   320
#define SCREEN_H   240
#define OFFSET_X   ((SCREEN_W - VIDEO_WIDTH) / 2)   // 40 (centered square)
#define OFFSET_Y   ((SCREEN_H - VIDEO_HEIGHT) / 2)  // 0  (full height!)

// 27 MHz is rock-solid on Dupont jumper wires.
// If your wires are short, try 40000000 for maximum smoothness!
#define SPI_HZ     27000000

// ===================== GLOBALS ===============================
Adafruit_ILI9341 tft = Adafruit_ILI9341(TFT_CS, TFT_DC, TFT_RST);
JPEGDEC jpeg;

// ===================== JPEG MCU CALLBACK =====================
// Called inside a single tft.startWrite()/endWrite() transaction per frame
int JPEGDraw(JPEGDRAW *pDraw) {
  if (pDraw->x >= SCREEN_W || pDraw->y >= SCREEN_H) return 1;
  tft.setAddrWindow(pDraw->x, pDraw->y, pDraw->iWidth, pDraw->iHeight);
  tft.writePixels(pDraw->pPixels, (uint32_t)pDraw->iWidth * (uint32_t)pDraw->iHeight);
  return 1;
}

// ===================== SETUP =================================
void setup() {
  Serial.begin(115200);

  // Backlight ON + keep touch controller deselected on shared SPI bus
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);
  pinMode(TOUCH_CS, OUTPUT);
  digitalWrite(TOUCH_CS, HIGH);

  // Start hardware SPI on your custom Waveshare C5 pins (SCK = 8)
  SPI.begin(TFT_SCK, TFT_MISO, TFT_MOSI, TFT_CS);
  tft.begin(SPI_HZ);
  tft.setRotation(1);  // 320x240 landscape
  tft.fillScreen(ILI9341_BLACK);

  Serial.printf("Video ready: %ux%u @ %u FPS, %u frames (%.2f MB)\n",
                VIDEO_WIDTH, VIDEO_HEIGHT, VIDEO_FPS, VIDEO_FRAMES,
                sizeof(VIDEO_DATA) / 1048576.0f);
}

// ===================== MAIN LOOP =============================
void loop() {
  uint32_t loopStartMs = millis();

  for (uint16_t i = 0; i < VIDEO_FRAMES; i++) {
    uint32_t offset = pgm_read_dword(&FRAME_OFFSETS[i]);
    uint32_t length = pgm_read_dword(&FRAME_LENGTHS[i]);

    if (jpeg.openFLASH((uint8_t *)(VIDEO_DATA + offset), (int)length, JPEGDraw)) {
      jpeg.setPixelType(RGB565_LITTLE_ENDIAN);
      tft.startWrite();
      jpeg.decode(OFFSET_X, OFFSET_Y, 0);
      tft.endWrite();
      jpeg.close();
    }

    // Lock playback to exact target FPS without cumulative drift
    uint32_t targetMs = loopStartMs + (((uint32_t)(i + 1) * 1000UL) / VIDEO_FPS);
    int32_t waitMs = (int32_t)(targetMs - millis());
    if (waitMs > 0) {
      delay(waitMs);
    }
  }

  uint32_t elapsedMs = millis() - loopStartMs;
  Serial.printf("Loop done in %.2fs (avg %.1f FPS)\n",
                elapsedMs / 1000.0f,
                (VIDEO_FRAMES * 1000.0f) / (elapsedMs > 0 ? elapsedMs : 1));
}
