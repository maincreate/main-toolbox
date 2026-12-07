#include "mc_touch.h"
bool mc_touch_init(mc_touch_t *s,uint16_t w,uint16_t h){
 if(!s||!w||!h)return false;
 *s=(mc_touch_t){.width=w,.height=h};return true;
}
bool mc_touch_begin(mc_touch_t *s,uint16_t x0,uint16_t y0,uint16_t x1,uint16_t y1,uint32_t d,uint32_t now){
 if(!s||s->active||s->release_pending||!s->width||!s->height||x0>=s->width||x1>=s->width||y0>=s->height||y1>=s->height||d<30||d>5000)return false;
 s->x0=x0;s->y0=y0;s->x1=x1;s->y1=y1;s->duration=d;s->started=now;s->active=true;return true;
}
bool mc_touch_sample(mc_touch_t *s,uint32_t now,mc_touch_sample_t *out){
 if(!s||!out)return false;
 if(s->release_pending){*out=(mc_touch_sample_t){s->x1,s->y1,false};s->release_pending=false;return true;}
 if(!s->active)return false;
 uint32_t elapsed=now-s->started;
 if(elapsed>=s->duration){*out=(mc_touch_sample_t){s->x1,s->y1,false};s->active=false;return true;}
 out->x=(uint16_t)((int64_t)s->x0+((int64_t)s->x1-s->x0)*elapsed/s->duration);
 out->y=(uint16_t)((int64_t)s->y0+((int64_t)s->y1-s->y0)*elapsed/s->duration);
 out->pressed=true;return true;
}
void mc_touch_cancel(mc_touch_t *s){if(s&&s->active){s->active=false;s->release_pending=true;}}
