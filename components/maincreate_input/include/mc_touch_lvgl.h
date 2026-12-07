#pragma once
#include "lvgl.h"
#include "mc_touch.h"
/* Call from the project's existing LVGL pointer read callback, before reading
 * physical touch. Preserve display rotation/coordinate mapping in the project.
 * Returns false when the physical driver should supply the sample. */
static inline bool mc_touch_lvgl_read(mc_touch_t *s,uint32_t now,lv_indev_data_t *data){
 mc_touch_sample_t sample;
 if(!mc_touch_sample(s,now,&sample))return false;
 data->point.x=sample.x;data->point.y=sample.y;
 data->state=sample.pressed?LV_INDEV_STATE_PRESSED:LV_INDEV_STATE_RELEASED;
 return true;
}
