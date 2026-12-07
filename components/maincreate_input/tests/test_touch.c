#include <assert.h>
#include <string.h>
#include "mc_input_protocol.h"
#define CMD(s,t) mc_input_command(&state,s,strlen(s),t)
int main(void){
 mc_touch_t state;mc_touch_sample_t sample;
 assert(mc_touch_init(&state,480,480));
 assert(CMD("MC1 HELLO",0)==MC_INPUT_READY);
 assert(CMD("MC1 TOUCH 479 0 0 479 100",100)==MC_INPUT_ACCEPTED);
 assert(CMD("MC1 TOUCH 0 0 1 1 100",100)==MC_INPUT_BUSY);
 assert(mc_touch_sample(&state,100,&sample)&&sample.pressed&&sample.x==479);
 assert(mc_touch_sample(&state,150,&sample)&&sample.pressed&&sample.x==240&&sample.y==239);
 assert(mc_touch_sample(&state,200,&sample)&&!sample.pressed&&sample.x==0&&sample.y==479);
 assert(!mc_touch_sample(&state,201,&sample));
 assert(CMD("MC1 TOUCH 480 0 0 0 100",0)==MC_INPUT_INVALID);
 assert(CMD("MC1 TOUCH 0 0 0 0 65536",0)==MC_INPUT_INVALID);
 assert(CMD("MC1 TOUCH 0 0 0 0 100 junk",0)==MC_INPUT_INVALID);
 assert(CMD("MC1 TOUCH 0 0 0 0 20",0)==MC_INPUT_INVALID);
 assert(CMD("MC1 TOUCH 0 0 0 0 100",UINT32_MAX-50)==MC_INPUT_ACCEPTED);
 assert(mc_touch_sample(&state,0,&sample)&&sample.pressed);
 assert(CMD("MC1 CANCEL",0)==MC_INPUT_ACCEPTED);
 assert(mc_touch_sample(&state,0,&sample)&&!sample.pressed);
 assert(!mc_touch_sample(&state,1,&sample));
 return 0;
}
