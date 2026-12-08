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

static void send_text(mc_input_send_t send,void *context,const char *text){
 if(send)send(text,strlen(text),context);
}
void mc_input_dispatch(mc_touch_t *s,const char *line,size_t len,uint32_t now,mc_input_send_t send,void *context){
 if(!s||!s->width||!s->height||!line||!send||len>96||!len)return;
 if(line[len-1]=='\n')len--;
 if(len&&line[len-1]=='\r')len--;
 if(len==42&&!memcmp(line,"MC1 HELLO ",10)){
  for(size_t i=10;i<len;i++)if(!((line[i]>='0'&&line[i]<='9')||(line[i]>='a'&&line[i]<='f'))){send_text(send,context,"MC1 INVALID\n");return;}
  char response[43];memcpy(response,"MC1 READY ",10);memcpy(response+10,line+10,32);response[42]='\n';send(response,sizeof(response),context);return;
 }
 mc_input_result_t result=mc_input_command(s,line,len,now);
 switch(result){
 case MC_INPUT_ACCEPTED:send_text(send,context,"MC1 ACCEPTED\n");break;
 case MC_INPUT_BUSY:send_text(send,context,"MC1 BUSY\n");break;
 default:send_text(send,context,"MC1 INVALID\n");break;
 }
}
bool mc_input_read(mc_touch_t *s,uint32_t now,mc_touch_sample_t *out,mc_input_send_t send,void *context){
 if(!mc_touch_sample(s,now,out))return false;
 if(!out->pressed)send_text(send,context,"MC1 COMPLETE\n");
 return true;
}
