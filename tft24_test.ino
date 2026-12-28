// 2.4" SPI module test (ESP32 + ILI9341)
// Libraries: "Adafruit ILI9341" and "Adafruit GFX Library"
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>

#define TFT_CS   5
#define TFT_DC   2
#define TFT_RST  4
// Hardware SPI: SCK=18, MOSI=23, MISO=19

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  Serial.begin(115200);
  tft.begin();
  delay(200);
  // ILI9341 should print: 93 41
  Serial.printf("ID: %02X %02X\n",
                tft.readcommand8(0xD3, 2), tft.readcommand8(0xD3, 3));
  tft.setRotation(0);
}

void loop() {
  const uint16_t colors[] = {ILI9341_RED, ILI9341_GREEN, ILI9341_BLUE,
                             ILI9341_WHITE, ILI9341_BLACK};
  const char *names[] = {"RED", "GREEN", "BLUE", "WHITE", "BLACK"};
  for (int i = 0; i < 5; i++) {
    tft.fillScreen(colors[i]);
    tft.setTextSize(3);
    tft.setTextColor(i == 3 ? ILI9341_BLACK : ILI9341_WHITE);
    tft.setCursor(20, 20);
    tft.print(names[i]);
    Serial.println(names[i]);
    delay(2000);
  }
}
