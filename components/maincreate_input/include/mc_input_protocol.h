#pragma once
#include "mc_touch.h"
/* Dedicated development transport, newline-delimited ASCII, <=96 bytes.
 * Invoke on the LVGL task; never feed arbitrary console text into this parser.
 * Responses acknowledge acceptance, not visual success. */
typedef enum { MC_INPUT_INVALID,MC_INPUT_READY,MC_INPUT_ACCEPTED,MC_INPUT_BUSY } mc_input_result_t;
mc_input_result_t mc_input_command(mc_touch_t *s,const char *line,size_t len,uint32_t now);
/* A development transport can pass a complete line to this helper. It writes
 * exactly one response to the supplied sink, serialized with pointer reads. */
typedef void (*mc_input_send_t)(const char *message, size_t len, void *context);
void mc_input_dispatch(mc_touch_t *s,const char *line,size_t len,uint32_t now,mc_input_send_t send,void *context);
/* Invoke from the input read path. COMPLETE means release was emitted, not
 * that the application accepted the gesture or rendered a specific screen. */
bool mc_input_read(mc_touch_t *s,uint32_t now,mc_touch_sample_t *out,mc_input_send_t send,void *context);
