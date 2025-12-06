#ifndef LED_EFFECT_H
#define LED_EFFECT_H

#include "main.h"
extern uint32_t led_delay;
extern int cur_duty;
extern int step;

typedef enum
{
	LED_OFF,
	LED_ON,
	LED_BLINK,
	LED_GRAD
} led_mode;
extern led_mode currentMode;


void led_handle(void);
void led_breathing_effect(void);

#endif
