#include "mc_input_protocol.h"
#include <string.h>
static bool number(const char **p,const char *end,uint32_t *out){
 if(*p==end||**p<'0'||**p>'9')return false;
 uint32_t n=0;
 while(*p<end&&**p>='0'&&**p<='9'){if(n>6553)return false;n=n*10+(uint32_t)(*(*p)++-'0');if(n>65535)return false;}
 *out=n;return true;
}
mc_input_result_t mc_input_command(mc_touch_t *s,const char *line,size_t len,uint32_t now){
 if(!s||!s->width||!s->height||!line||len==0||len>96)return MC_INPUT_INVALID;
 if(line[len-1]=='\n')len--;
 if(len&&line[len-1]=='\r')len--;
 if(len==9&&!memcmp(line,"MC1 HELLO",9))return MC_INPUT_READY;
 if(len==10&&!memcmp(line,"MC1 CANCEL",10)){mc_touch_cancel(s);return MC_INPUT_ACCEPTED;}
 if(len<10||memcmp(line,"MC1 TOUCH ",10))return MC_INPUT_INVALID;
 const char *p=line+10,*end=line+len;uint32_t a[5];
 for(unsigned i=0;i<5;i++){if(!number(&p,end,&a[i]))return MC_INPUT_INVALID;if(i<4&&(p==end||*p++!=' '))return MC_INPUT_INVALID;}
 if(p!=end||a[0]>=s->width||a[2]>=s->width||a[1]>=s->height||a[3]>=s->height||a[4]<30||a[4]>5000)return MC_INPUT_INVALID;
 if(s->active||s->release_pending)return MC_INPUT_BUSY;
 return mc_touch_begin(s,a[0],a[1],a[2],a[3],a[4],now)?MC_INPUT_ACCEPTED:MC_INPUT_INVALID;
}
