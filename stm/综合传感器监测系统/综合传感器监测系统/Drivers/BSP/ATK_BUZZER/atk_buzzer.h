#ifndef __ATK_BUZZER_H
#define __ATK_BUZZER_H

#include "./SYSTEM/sys/sys.h"

/* ·äÃùÆ÷£ºPA11£¬¸ßµçÆ½Ãù½Ð */
#define ATK_BUZZER_GPIO_PORT          GPIOA
#define ATK_BUZZER_GPIO_PIN           GPIO_PIN_11
#define ATK_BUZZER_GPIO_CLK_ENABLE()  do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)

#define ATK_BUZZER(x)   do{ x ? \
                            HAL_GPIO_WritePin(ATK_BUZZER_GPIO_PORT, ATK_BUZZER_GPIO_PIN, GPIO_PIN_SET) : \
                            HAL_GPIO_WritePin(ATK_BUZZER_GPIO_PORT, ATK_BUZZER_GPIO_PIN, GPIO_PIN_RESET); \
                        }while(0)

#define ATK_BUZZER_TOGGLE()   do{ HAL_GPIO_TogglePin(ATK_BUZZER_GPIO_PORT, ATK_BUZZER_GPIO_PIN); }while(0)

void atk_buzzer_init(void);

#endif
