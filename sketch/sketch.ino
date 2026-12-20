// ESP32-S3: по нажатию кнопки BOOT (GPIO0) плата представляется
// USB-клавиатурой, открывает "Выполнить", запускает cmd и вводит команды.
//
// ВАЖНО: подключать к компьютеру нужно НЕ тем USB-C, что рядом с чипом
// CH343 (он для прошивки и обычного Serial), а ВТОРЫМ USB-C — он идёт
// напрямую в ESP32-S3 и только через него работает USB-клавиатура.
//
// Настройки Arduino IDE (Tools):
//   Board: ESP32S3 Dev Module
//   USB Mode: USB-OTG (TinyUSB)
//   USB CDC On Boot: Enabled (можно Disabled, на HID не влияет)

#include "USB.h"
#include "USBHIDKeyboard.h"

USBHIDKeyboard Keyboard;

const int BUTTON_PIN = 0; // BOOT
bool lastState = HIGH;

void tapKey(uint8_t key) {
  Keyboard.press(key);
  delay(50);
  Keyboard.releaseAll();
  delay(100);
}

void runSequence() {
  // Win+R — окно "Выполнить"
  Keyboard.press(KEY_LEFT_GUI);
  Keyboard.press('r');
  delay(100);
  Keyboard.releaseAll();
  delay(500);

  Keyboard.print("cmd");
  tapKey(KEY_RETURN);
  delay(800); // ждём, пока откроется консоль

  Keyboard.print("color 2");
  tapKey(KEY_RETURN);
  delay(200);

  Keyboard.print("dir /c");
  tapKey(KEY_RETURN);
}

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  USB.begin();
  Keyboard.begin();
}

void loop() {
  bool state = digitalRead(BUTTON_PIN);
  if (lastState == HIGH && state == LOW) {
    delay(50); // антидребезг
    runSequence();
    while (digitalRead(BUTTON_PIN) == LOW) delay(10); // ждём отпускания
  }
  lastState = state;
  delay(10);
}
