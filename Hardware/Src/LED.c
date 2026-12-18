#include "main.h"
#include "LED.h"
/**
 * @brief 这个函数是负责点亮LED的
 * @param which 这是选择LED的，可以是LED枚举的值
 */
void LED_ON(enum LED which)
{
    if (which == LED1)
    {
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, RESET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, RESET);
    }
}
/**
 * @brief 这个函数是负责熄灭LED的
 * @param which 这是选择LED的，可以是LED枚举的值
 */
void LED_OFF(enum LED which)
{
    if (which == LED1)
    {
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, SET);
    }
}
/**
 * @brief 这个函数是负责翻转LED的
 * @param which 这是选择LED的，可以是LED枚举的值
 */
void LED_Turn(enum LED which)
{
    if (which == LED1)
    {
        HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
    }
    else
    {
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_12);
    }
}