/*
    Mutliple Tasks Handling and pre-emption.
    This challenge will control the blinking of the LED based on user input
    on the serial.
*/

// Pin all the tasks to core 1
#if CONFIG_FREERTOS_UNICORE  ///  If the ESP32 board is unicore
static const BaseType_t cpuCore = 0;
#else
static const BaseType_t cpuCore = 1;
#endif

// define LED_BUILTIN
#ifndef LED_BUILTIN
#define LED_BUILTIN 2
#endif

// delay timing definition
volatile int delayTimeInSec = 1;

// Create two task handles
static TaskHandle_t task1 = NULL;
static TaskHandle_t task2 = NULL;

// Define the two tasks
// Task1 will blink the LED every 2 second
// Task2 will blink the LED every 0.5 second

void blinkLedTask1(void* params) {
  while (1) {
    digitalWrite(LED_BUILTIN, LOW);
    vTaskDelay(delayTimeInSec * 0.5 / portTICK_PERIOD_MS);
    digitalWrite(LED_BUILTIN, HIGH);
    vTaskDelay(delayTimeInSec * 2 / portTICK_PERIOD_MS);
  }
}

void blinkLedTask2(void* params) {
  while (1) {
    int currDelay = (params == NULL) ? 1 : *((int*)params);
    digitalWrite(LED_BUILTIN, LOW);
    vTaskDelay(currDelay * 1000 / portTICK_PERIOD_MS);
    digitalWrite(LED_BUILTIN, HIGH);
    vTaskDelay(currDelay * 1000 / portTICK_PERIOD_MS);
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("Enter delay in seconds for blinking for Task2");

  // Pin LED_BUILTIN to OUTPUT
  pinMode(LED_BUILTIN, OUTPUT);

  xTaskCreatePinnedToCore(blinkLedTask1,
                          "Blink LED 1",
                          2048,
                          NULL,
                          1,
                          &task1,
                          cpuCore);

  xTaskCreatePinnedToCore(blinkLedTask2,
                          "Blink LED 2",
                          2048,
                          (void*)&delayTimeInSec,
                          5,
                          &task2,
                          cpuCore);
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.length() > 0) {
      delayTimeInSec = input.toInt();
      if (delayTimeInSec > 0) {
        Serial.print("Setting blinking delay (in sec) to: ");
        Serial.println(delayTimeInSec);
      } else {
        Serial.println("Invalid Value.\nUse positive time values");
      }
    }
  }
}
