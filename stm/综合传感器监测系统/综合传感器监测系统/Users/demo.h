#ifndef __DEMO_H
#define __DEMO_H

#include "./SYSTEM/sys/sys.h"

/* ---------------- 阈值：改这里就行 ---------------- */
#define TEMP_ON_TH      24      /* 温度高于 24 度，风扇转 */
#define LIGHT_DARK_TH   5       /* 亮度低于 5，流水灯跑起来 */
#define SMOKE_PPM_TH    40     /* 烟雾浓度高于 100ppm，报警 */
#define FAN_SPEED       60      /* 风扇转速 0~100，数值越大转得越快 */

void demo_run(void);

#endif
