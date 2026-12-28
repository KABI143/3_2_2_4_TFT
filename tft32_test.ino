// 3.2" bare panel test (ESP32 + ST7789)
// Libraries: "Adafruit ST7735 and ST7789" and "Adafruit GFX Library"
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

#define TFT_CS   5
#define TFT_DC   2
#define TFT_RST  4
// Hardware SPI: SCK=18, MOSI=23

Adafruit_ST7789 tft(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  Serial.begin(115200);
  tft.init(240, 320);
  tft.setSPISpeed(10000000);   // slow and safe for hand wiring
  tft.invertDisplay(false);    // colours look negative? change to true
  tft.setRotation(0);
}

void loop() {
  const uint16_t colors[] = {ST77XX_RED, ST77XX_GREEN, ST77XX_BLUE,
                             ST77XX_WHITE, ST77XX_BLACK};
  const char *names[] = {"RED", "GREEN", "BLUE", "WHITE", "BLACK"};
  for (int i = 0; i < 5; i++) {
    tft.fillScreen(colors[i]);
    tft.setTextSize(3);
    tft.setTextColor(i == 3 ? ST77XX_BLACK : ST77XX_WHITE);
    tft.setCursor(20, 20);
    tft.print(names[i]);
    Serial.println(names[i]);
    delay(2000);
  }
}
