#ifndef _LED_H_
#define _LED_H_
enum LED
{
    LED1 = 0,
    LED2
};
void LED_ON(enum LED which);
void LED_OFF(enum LED which);
void LED_Turn(enum LED which);
#endif