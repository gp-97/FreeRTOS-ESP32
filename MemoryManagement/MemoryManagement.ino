/*
    ESP32 based program to show the memory config and management.
    Includes static and heap memory related implementation.
*/

// Pin the tasks to one core
#if CONFIG_FREERTOS_UNICORE
static const BaseType_t app_cpu = 0;
#else
static const BaseType_t app_cpu = 1;
#endif

// Setup a task whose sole function to allocation some memory,
// store some data, manipulate the data, and then display it.
// This dynamic allocation function does not free the heap allocation.
void dynamic_allocation_NO_FREE(void* params) {
  for (;;) {
    int mem_len = 10;
    int scale = 5;
    // Use the thread safe malloc -> pvPortMalloc(;)
    int* ptr = (int*)pvPortMalloc(mem_len * sizeof(int));
    for (int i = 0; i < mem_len; ++i) {
      *(ptr + i) = (i % mem_len) * 5;
    }

    // Do not free the pointer to see the heap usage grow
    // and the heap size decrease
    Serial.printf("Current remaining heap size: %d\n", xPortGetFreeHeapSize());
  }
}

// Setup a task whose sole function to allocation some memory,
// store some data, manipulate the data, and then display it.
// This dynamic allocation function frees the heap allocation.
void dynamic_allocation_FREE(void* params) {
  for (;;) {
    int mem_len = 10;
    int scale = 5;
    // Use the thread safe malloc -> pvPortMalloc(;)
    int* ptr = (int*)pvPortMalloc(mem_len * sizeof(int));
    for (int i = 0; i < mem_len; ++i) {
      *(ptr + i) = (i % mem_len) * 5;
    }

    // Fee the pointer to see the heap size remain at a constant level.
    vPortFree(ptr);
    Serial.printf("Current remaining heap size: %d\n", xPortGetFreeHeapSize());
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

void setup() {
  // Setup the serial to a rate of 115200 baud and wait
  // for a second for the serial to be up and running.
  Serial.begin(115200);
  vTaskDelay(1000 / portTICK_PERIOD_MS);

  Serial.println("Display the heap size growth overtime and eventual ESP32 crash");
  Serial.printf("Starting heap size: %d\n", xPortGetFreeHeapSize());

  xTaskCreatePinnedToCore(dynamic_allocation_NO_FREE,
                          "Growing Heap Allocation",
                          2048,
                          NULL,
                          1,
                          NULL,
                          app_cpu);

  Serial.println("Display the heap size growth overtime and eventual ESP32 crash");
  Serial.printf("Starting heap size: %d\n", xPortGetFreeHeapSize());

  xTaskCreatePinnedToCore(dynamic_allocation_FREE,
                          "Constant Heap Allocation",
                          2048,
                          NULL,
                          2,
                          NULL,
                          app_cpu);

  vTaskDelete(NULL);
}

void loop() {
}


