#pragma once
#include "mc_touch.h"
/* Dedicated development transport, newline-delimited ASCII, <=96 bytes.
 * Invoke on the LVGL task; never feed arbitrary console text into this parser.
 * Responses acknowledge acceptance, not visual success. */
typedef enum { MC_INPUT_INVALID,MC_INPUT_READY,MC_INPUT_ACCEPTED,MC_INPUT_BUSY } mc_input_result_t;
mc_input_result_t mc_input_command(mc_touch_t *s,const char *line,size_t len,uint32_t now);
