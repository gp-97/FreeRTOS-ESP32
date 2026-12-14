/*
  Multi-task creation and handling 
*/

// Pin the tasks to one core
#if CONFIG_FREERTOS_UNICORE
static const BaseType_t cpuCore = 0;
#else
static const BaseType_t cpuCore = 1;
#endif

// Create two task handles
static TaskHandle_t taskHandle1 = NULL;
static TaskHandle_t taskHandle2 = NULL;

// Message to be printed
const char msg[] = "Hello From Task 1";

// Functions to define the task to be performed by the two tasks
void startTask1(void* params) {
  while (1) {
    int len = strlen(msg);
    for (int i = 0; i < len; ++i) {
      Serial.print(msg[i]);
    }
    Serial.println();
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}
void startTask2(void* params) {
  while (1) {
    Serial.print("*");
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
  Serial.println();
}


void setup() {
  // Setup a slow baud rate to see the preemption
  // Else, the task will output whole string
  Serial.begin(300);

  // Wait a moment to start to see the serial output
  vTaskDelay(2000 / portTICK_PERIOD_MS);
  Serial.println("\n---------- FreeRTOS Demo ----------");
  Serial.print("\nUsing core: ");
  Serial.print(xPortGetCoreID());
  Serial.print(", with priority: ");
  ;
  Serial.println(uxTaskPriorityGet(NULL));

  // Tasks to run forever
  xTaskCreatePinnedToCore(startTask1,
                          "Task 1",
                          1024,
                          NULL,
                          1,
                          &taskHandle1,
                          cpuCore);

  xTaskCreatePinnedToCore(startTask2,
                          "Task 2",
                          1024,
                          NULL,
                          2,
                          &taskHandle2,
                          cpuCore);
}

void loop() {
  // Suspend higher priority tasks for some intervals
  for (int i = 0; i < 3; ++i) {
    vTaskSuspend(taskHandle2);
    vTaskDelay(2000 / portTICK_PERIOD_MS);
    vTaskResume(taskHandle2);
    vTaskDelay(2000 / portTICK_PERIOD_MS);
  }

  // Delete the lower priority task
  if (taskHandle1 != NULL) {
    vTaskDelete(taskHandle1);
    taskHandle1 = NULL;
  }
}
