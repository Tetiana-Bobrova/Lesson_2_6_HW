#include <stdint.h>
#include <stdbool.h>
#include "driver/gpio.h"        // для роботи з gpio
#include "esp_log.h"            // Для виведення log
#include "freertos/FreeRTOS.h"  // базові типи та макроси
#include "freertos/task.h"      

// Завдання 1 ********************************************************************************************
/*#define BUTTON_GPIO GPIO_NUM_5      // номер gpio кнопки

static volatile int counter = 0; 

// переривння , де лише лічильник
static void IRAM_ATTR button_handler(void *arg)
{
    counter++;
}

void app_main(void)
{
    gpio_set_direction(BUTTON_GPIO, GPIO_MODE_INPUT); // Налаштування GPIO як INPUT 
    gpio_set_pull_mode(BUTTON_GPIO, GPIO_PULLUP_ONLY);  // вмикаємо внутрішню підтяжку
    gpio_set_intr_type(BUTTON_GPIO, GPIO_INTR_ANYEDGE); // налаштування переривання на обидва фронти сигналу

    gpio_install_isr_service(0);  // сервіс обробки переривань
    gpio_isr_handler_add(BUTTON_GPIO, button_handler, NULL); // функція для обробки переривань

    while (1)
    {
        ESP_LOGI("BUTTON", "Counter: %d", counter);
        vTaskDelay(pdMS_TO_TICKS(500));  
    }
}*/
// Завдання 2 **************************************************************************

/*#define BUTTON_GPIO GPIO_NUM_5      // номер gpio кнопки
#define DEBOUNCE_TIME_MS 50         // затримка

static volatile uint32_t interrupt_count = 0; // лічильник переривань

static uint32_t accepted_count = 0;
static uint32_t last_event_time = 0;
static uint32_t previous_interrupt_count = 0;

static bool first_event = true;

// переривання
static void IRAM_ATTR button_handler(void *arg)
{
    interrupt_count++;
}


void app_main(void)

{

    // Налаштування кнопки
    gpio_set_direction(BUTTON_GPIO, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BUTTON_GPIO, GPIO_PULLUP_ONLY);
    gpio_set_intr_type(BUTTON_GPIO, GPIO_INTR_ANYEDGE);

    // Реєстрація обробника переривання
    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(gpio_isr_handler_add(BUTTON_GPIO, button_handler, NULL));

    while (1)
    {
        if(interrupt_count != previous_interrupt_count){

            previous_interrupt_count = interrupt_count;
            uint32_t current_time = xTaskGetTickCount() * portTICK_PERIOD_MS;

            if(first_event || (current_time - last_event_time >= DEBOUNCE_TIME_MS)){

                accepted_count++;
                last_event_time = current_time;
                first_event = false;
                ESP_LOGI("BUTTON", "Accepted events: %lu", (unsigned long)accepted_count);
            }
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}*/
// Завдання 3 **********************************************************************************
#define BUTTON_GPIO GPIO_NUM_5      // номер gpio кнопки
#define DEBOUNCE_TIME_MS 50         // затримка

static volatile uint32_t interrupt_count = 0; // лічильник переривань

static uint32_t accepted_count = 0;
static uint32_t previous_interrupt_count = 0;

static bool button_pressed = false; // останній підтверджений стан кнопки

// переривання
static void IRAM_ATTR button_handler(void *arg)
{
    interrupt_count++;
}


void app_main(void)

{// Налаштування кнопки
    gpio_set_direction(BUTTON_GPIO, GPIO_MODE_INPUT);
    //gpio_set_pull_mode(BUTTON_GPIO, GPIO_PULLUP_ONLY);
    gpio_set_intr_type(BUTTON_GPIO, GPIO_INTR_ANYEDGE);

    // Реєстрація обробника переривання
    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(gpio_isr_handler_add(BUTTON_GPIO, button_handler, NULL));

   while (1)
{
    uint32_t detected_count = interrupt_count;

    if(detected_count != previous_interrupt_count){
        vTaskDelay(pdMS_TO_TICKS(DEBOUNCE_TIME_MS));
        uint32_t stable_count = interrupt_count;

        if(stable_count == detected_count){
            
            bool current_state = (gpio_get_level(BUTTON_GPIO) == 0);

            if(current_state != button_pressed){
                button_pressed = current_state;

                if(button_pressed){
                    accepted_count++;
                    ESP_LOGI("BUTTON", "Accepted presses: %lu", (unsigned long)accepted_count);
                }
            }
             previous_interrupt_count = stable_count;
        }
    }

    vTaskDelay(pdMS_TO_TICKS(10));
}
}
// Завдання 4 *****************************************************************************************
/*#define BUTTON_GPIO GPIO_NUM_5      // номер gpio кнопки
#define DEBOUNCE_TIME_MS 50         // затримка
#define POLL_INTERVAL_MS 10

static uint32_t accepted_count = 0;     // кількість підтверджених натискань
static bool button_pressed = false;     // останні підтверджений стан
static bool last_reading = false;       // останній прочитаний стан
static uint32_t last_change_time = 0;   // час останньої зміни




void app_main(void)
{
    // Налаштування кнопки
    gpio_set_direction(BUTTON_GPIO, GPIO_MODE_INPUT);
    // gpio_set_pull_mode(BUTTON_GPIO, GPIO_PULLUP_ONLY);  // !!!!!! розкоментувати для завдання 4 !!!!

    // Початковий стан кнопки
    last_reading = (gpio_get_level(BUTTON_GPIO) == 0);
    button_pressed = last_reading;

    last_change_time = xTaskGetTickCount() * portTICK_PERIOD_MS;

    while (1)
{
    // Поточний час
    uint32_t current_time =
        xTaskGetTickCount() * portTICK_PERIOD_MS;

    // Читаємо стан кнопки
    bool current_reading = (gpio_get_level(BUTTON_GPIO) == 0);

    // Виявили зміну сигналу
    if (current_reading != last_reading)
    {
        last_reading = current_reading;
        last_change_time = current_time;
    }

    // Перевіряємо, чи стан стабільний 50 мс
    if ((current_time - last_change_time >= DEBOUNCE_TIME_MS) &&
        (last_reading != button_pressed))
    {
        button_pressed = last_reading;

        // Реагуємо тільки на натискання
        if (button_pressed)
        {
            accepted_count++;

            ESP_LOGI("BUTTON", "Accepted presses: %lu",
                     (unsigned long)accepted_count);
        }
    }

    // Наступне опитування через 10 мс
    vTaskDelay(pdMS_TO_TICKS(POLL_INTERVAL_MS));
}
}*/