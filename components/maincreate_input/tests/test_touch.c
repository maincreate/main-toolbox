#include <assert.h>
#include <string.h>
#include "mc_input_protocol.h"
#define CMD(s,t) mc_input_command(&state,s,strlen(s),t)
static char response[128];static unsigned responses;
static void sink(const char *line,size_t len,void *context){(void)context;assert(len<sizeof(response));memcpy(response,line,len);response[len]='\0';responses++;}
#define DISPATCH(s,t) mc_input_dispatch(&state,s,strlen(s),t,sink,0)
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
 DISPATCH("MC1 HELLO 0123456789abcdef0123456789abcdef\n",0);
 assert(!strcmp(response,"MC1 READY 0123456789abcdef0123456789abcdef\n"));
 DISPATCH("MC1 HELLO x123456789abcdef0123456789abcdef",0);
 assert(!strcmp(response,"MC1 INVALID\n"));
 DISPATCH("MC1 TOUCH 1 1 1 1 100",100);
 assert(!strcmp(response,"MC1 ACCEPTED\n"));
 unsigned before=responses;
 assert(mc_input_read(&state,100,&sample,sink,0)&&sample.pressed&&responses==before);
 assert(mc_input_read(&state,200,&sample,sink,0)&&!sample.pressed&&!strcmp(response,"MC1 COMPLETE\n"));
 assert(!mc_input_read(&state,201,&sample,sink,0)&&responses==before+1);
 return 0;
}
