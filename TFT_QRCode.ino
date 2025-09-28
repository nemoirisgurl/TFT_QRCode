#include <TFT_eSPI.h>
#include "qrcode.h"   

TFT_eSPI tft = TFT_eSPI();
QRCode qrcode = qrcode;

const char *url = "https://qr-maze.vercel.app/";

void draw_qrcode() {
  uint8_t qrcodeData[qrcode_getBufferSize(3)];  
  qrcode_initText(&qrcode, qrcodeData, 3, 0, url);

  int scale = 8;
  int qr_size = qrcode.size * scale;
  int x_offset = (tft.width() - qr_size) / 2;
  int y_offset = (tft.height() - qr_size) / 2;

  for (int y = 0; y < qrcode.size; y++) {
    for (int x = 0; x < qrcode.size; x++) {
      if (qrcode_getModule(&qrcode, x, y)) {
        tft.fillRect(x_offset + x * scale, y_offset + y * scale, scale, scale, TFT_BLACK);
      } 
    }
  }
  Serial.println(qr_size);
}

void setup() {
  Serial.begin(115200);
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_WHITE);
}

void loop() {
  draw_qrcode();
}
