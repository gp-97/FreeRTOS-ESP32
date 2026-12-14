#include <stdlib.h>

#if CONFIG_FREERTOS_UNICORE
static const BaseType_t app_cpu = 0;
#else
static const BaseType_t app_cpu = 1;
#endif

static TaskHandle_t task_input = NULL;
static TaskHandle_t task_output = NULL;

typedef struct {
  char* msg;
  int len;
  int cap;
  int flag;
} Message;

void accept_input(void* params) {
  for (;;) {
    Message* mess = (Message*)(params);
    if (Serial.available() > 0 && mess->flag == 0) {
      char c = Serial.read();
      if (c != '\n') {
        if (mess->len < mess->cap - 1) {
          *(mess->msg + mess->len) = c;
          mess->len++;
          *(mess->msg + mess->len) = '\0';
        } else {
          mess->cap *= 2;
          mess->msg = (char*)realloc(mess->msg, mess->cap);
          if (mess->msg != NULL) {
            *(mess->msg + mess->len) = c;
            mess->msg[++mess->len] = '\0';
          } else {
            Serial.println("Not enough heap memory to store message");
            configASSERT(mess->msg);
          }
        }
      } else {
        mess->flag = 1;
      }
    }
    vTaskDelay(5 / portTICK_PERIOD_MS);
  }
}

void display_input(void* params) {
  while (1) {
    Message* mess = (Message*)params;
    if (mess->flag == 1 && mess->msg != NULL) {
      Serial.println(mess->msg);
      vPortFree(mess->msg);
      mess->msg = NULL;
      mess->len = 0;
      mess->cap = 1;
      mess->flag = 0;
    }
    vTaskDelay(5 / portTICK_PERIOD_MS);
  }
}


void setup() {
  Serial.begin(115200);
  vTaskDelay(1000 / portTICK_PERIOD_MS);

  Serial.println();
  Serial.println("Enter a message");
  Message* mess = (Message*)pvPortMalloc(sizeof(Message));
  if (mess == NULL) {
    Serial.println("Not enough heap memory for Message");
    configASSERT(mess);
  } else {
    mess->len = 0;
    mess->cap = 1;
    mess->msg = (char*)pvPortMalloc(mess->cap);
    mess->flag = 0;
    if (mess->msg != NULL) {
      xTaskCreatePinnedToCore(accept_input,
                              "Accept Input",
                              4096,
                              (void*)mess,
                              2,
                              &task_input,
                              app_cpu);

      xTaskCreatePinnedToCore(display_input,
                              "Display Input",
                              4096,
                              (void*)mess,
                              1,
                              &task_output,
                              app_cpu);
    }
  }
  vTaskDelete(NULL);
}

void loop() {
}
