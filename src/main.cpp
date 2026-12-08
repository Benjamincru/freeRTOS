#include <Arduino.h>
#include <STM32FreeRTOS.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN   PB0
#define NUM_LEDS  30

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

void TaskAnimacion(void *pvParameters) {
  uint16_t hue = 0;
  for (;;) {
    strip.rainbow(hue, 1, 255, 60);
    strip.show();
    hue += 256;
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void TaskLatido(void *pvParameters) {
  pinMode(LED_BUILTIN, OUTPUT);
  for (;;) {
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void setup() {
  strip.begin();
  strip.show();

  xTaskCreate(TaskAnimacion, "Animacion", 256, NULL, 2, NULL);
  xTaskCreate(TaskLatido,    "Latido",    128, NULL, 1, NULL);

  vTaskStartScheduler();
}

void loop() {}