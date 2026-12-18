#include "esl_link.h"
#include <string.h>
static void flush(esl_link *l) {
    if(l->queued.len && l->connected && l->subscribed && l->notify &&
       l->notify(l->notify_ctx,l->peer,l->queued.bytes,l->queued.len)) l->queued.len=0;
}
void esl_link_init(esl_link *l,esl_hal hal,esl_notify_fn notify,void *ctx) {
    memset(l,0,sizeof(*l));esl_init(&l->core,hal);l->notify=notify;l->notify_ctx=ctx;
}
bool esl_link_connect(esl_link *l,uint16_t peer) {
    if(l->connected)return false;
    l->generation++;if(!l->generation)l->generation++;
    l->peer=peer;l->connected=true;l->subscribed=false;l->queued.len=0;return true;
}
void esl_link_subscribe(esl_link *l,uint16_t peer,bool enabled) {
    if(l->connected && l->peer==peer) {l->subscribed=enabled;if(!enabled) {l->queued.len=0;esl_disconnect(&l->core);l->display_owner=0;} }
}
void esl_link_disconnect(esl_link *l,uint16_t peer) {
    if(!l->connected||l->peer!=peer)return;
    l->connected=false;l->subscribed=false;l->queued.len=0;l->display_owner=0;
    esl_disconnect(&l->core);
}
bool esl_link_write(esl_link *l,uint16_t peer,const uint8_t *p,size_t n,uint32_t uptime) {
    if(!l->connected||!l->subscribed||l->peer!=peer||l->queued.len||!p||!n||n>20||
       l->core.pending==1||l->core.pending==2)return false;
    uint8_t prior=l->core.pending;
    l->queued=esl_request(&l->core,p,n,uptime);
    if(!prior && (l->core.pending==1||l->core.pending==2))l->display_owner=l->generation;
    flush(l);return true;
}
void esl_link_poll(esl_link *l,uint32_t uptime) {flush(l);esl_tick(&l->core,uptime);}
void esl_link_display_done(esl_link *l,esl_status status,const esl_battery *battery,uint32_t uptime) {
    esl_reply r=esl_complete(&l->core,status,battery,uptime);
    if(r.len && l->connected && l->subscribed && l->display_owner==l->generation && !l->queued.len) {
        l->queued=r;flush(l);
    }
    l->display_owner=0;
}
