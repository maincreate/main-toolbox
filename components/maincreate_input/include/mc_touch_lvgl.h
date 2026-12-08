#pragma once
#include "lvgl.h"
#include "mc_input_protocol.h"
/* Invoke in the project's existing LVGL pointer callback, before reading
 * physical touch. The sink must enqueue nonblocking serial output. */
static inline bool mc_touch_lvgl_read(mc_touch_t *s,uint32_t now,lv_indev_data_t *data,mc_input_send_t send,void *context){
 mc_touch_sample_t sample;
 if(!mc_input_read(s,now,&sample,send,context))return false;
 data->point.x=sample.x;data->point.y=sample.y;
 data->state=sample.pressed?LV_INDEV_STATE_PRESSED:LV_INDEV_STATE_RELEASED;
 return true;
}
