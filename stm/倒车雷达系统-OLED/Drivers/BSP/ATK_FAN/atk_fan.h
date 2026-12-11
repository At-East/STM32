#ifndef __ATK_FAN_H
#define __ATK_FAN_H

#include "./SYSTEM/sys/sys.h"

void atk_fan_init(void);
void atk_fan_set(uint8_t percent);      /* 0 ~ 100 百分比调速 */
void atk_fan_stop(void);
void atk_fan_dir(uint8_t rev);          /* 0 正转 / 1 反转 */

#endif
