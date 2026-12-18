#include "esl.h"
#include <string.h>
#define MIN_EPOCH UINT32_C(1735660800)
#define MAX_EPOCH UINT32_C(2114352000)
#define UPLOAD_TIMEOUT 60u
static esl_reply short_reply(uint8_t command, uint8_t status) {
    esl_reply r={{command,status},2}; return r;
}
static esl_reply ack(uint8_t op, uint8_t status, uint16_t value) {
    esl_reply r={{0x10,status,op,(uint8_t)value,(uint8_t)(value>>8)},5}; return r;
}
static esl_reply empty(void) { esl_reply r={{0},0}; return r; }
static uint32_t le32(const uint8_t *p) {
    return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);
}
static void put16(uint8_t *p, uint16_t n) { p[0]=(uint8_t)n; p[1]=(uint8_t)(n>>8); }
static void put32(uint8_t *p, uint32_t n) { put16(p,(uint16_t)n); put16(p+2,(uint16_t)(n>>16)); }
uint32_t esl_crc32(const uint8_t *p, size_t n) {
    uint32_t c=UINT32_MAX;
    while(n--) { c^=*p++; for(unsigned k=0;k<8;k++) c=(c>>1)^((c&1u)?UINT32_C(0xedb88320):0u); }
    return ~c;
}
uint32_t esl_next_refresh(uint32_t epoch) {
    uint32_t t=(epoch+28800u)%86400u;
    uint32_t period=(t>=28800u && t<79200u)?120u:300u;
    return epoch+period-t%period;
}
static uint32_t now_epoch(const esl *s,uint32_t uptime) {
    return s->base_epoch+(uptime-s->base_uptime);
}
static void clear_upload(esl *s) { s->upload=false; s->received=0; s->expected=0; }
void esl_init(esl *s, esl_hal hal) {
    memset(s,0,sizeof(*s)); s->hal=hal;
    s->hal.flags &= (ESL_CLOCK|ESL_LABEL|ESL_CAP_IMAGE|ESL_RED|ESL_BATTERY);
    if(!hal.display) s->hal.flags=0;
    if(!hal.temperature) s->hal.flags &= (uint8_t)~ESL_CLOCK;
}
static bool start_clock(esl *s,uint32_t epoch,uint8_t pending) {
    if(!s->hal.temperature || !s->hal.temperature(s->hal.ctx,&s->render_temp)) return false;
    s->render_epoch=epoch;
    esl_clock_frame(s->frame,epoch,s->render_temp,(s->hal.flags&ESL_RED)!=0);
    s->pending=pending;
    if(!s->hal.display(s->hal.ctx,s->frame,(s->hal.flags&ESL_RED)?ESL_FRAME:ESL_PLANE)) {
        s->pending=0; return false;
    }
    return true;
}
static bool valid_battery(const esl_battery *b) {
    return b && b->before_mv && b->min_mv && b->samples &&
        b->bars<=3 && b->min_mv<=b->before_mv;
}
esl_reply esl_request(esl *s,const uint8_t *p,size_t n,uint32_t uptime) {
    if(!p || !n) return empty();
    if(p[0]==0x22) {
        if(n!=1) return short_reply(0x22,ESL_BAD);
        esl_reply r={{0x22,0x57,0x71},3}; return r;
    }
    if(p[0]!=0x10 || n<2) return short_reply(p[0],ESL_BAD);
    uint8_t op=p[1];
    if(n==2 && op==0x5b) {
        esl_reply r={{0x10,0,op,1,0x57,9,ESL_W,ESL_H,s->hal.flags,s->mode},10}; return r;
    }
    if(n==2 && op==0x4d) return ack(op,ESL_OK,s->mode);
    if(n==2 && op==0x5a) return ack(op,ESL_OK,s->battery_valid?s->battery.bars:0);
    if(n==2 && op==0x52) {
        if(!s->clock_record) return short_reply(0x10,ESL_STATE);
        esl_reply r={{0x10,0},7}; put32(r.bytes+2,s->last_shown);r.bytes[6]=(uint8_t)s->last_temp;return r;
    }
    if(n==2 && op==0x56) {
        if(!s->battery_valid) return short_reply(0x10,ESL_STATE);
        esl_reply r={{0x10,0},10};put16(r.bytes+2,s->battery.before_mv);
        put16(r.bytes+4,s->battery.min_mv);put16(r.bytes+6,s->battery.samples);
        r.bytes[8]=s->battery.bars;r.bytes[9]=s->battery.timeout?1:0;return r;
    }
    if(s->pending) return ack(op,ESL_STATE,0);
    switch(op) {
    case 0x43: {
        if(n!=6) return short_reply(0x10,ESL_BAD);
        if(!(s->hal.flags&ESL_CLOCK) || s->upload) return short_reply(0x10,ESL_STATE);
        uint32_t epoch=le32(p+2);
        if(epoch<MIN_EPOCH || epoch>=MAX_EPOCH) return short_reply(0x10,ESL_BAD);
        if(!start_clock(s,epoch,1)) return short_reply(0x10,ESL_IO);
        s->render_uptime=uptime;
        return empty();
    }
    case 0x42: {
        if(n!=3 || p[2]<2 || p[2]>5) return ack(op,ESL_BAD,0);
        uint8_t mode=(uint8_t)(p[2]>3?p[2]-2:p[2]);bool color=p[2]>3;
        if(mode==ESL_LABEL && !(s->hal.flags&ESL_LABEL)) return ack(op,ESL_STATE,0);
        if(mode==ESL_IMAGE && !(s->hal.flags&ESL_CAP_IMAGE)) return ack(op,ESL_STATE,0);
        if(color && !(s->hal.flags&ESL_RED)) return ack(op,ESL_STATE,0);
        if(s->upload) return ack(op,ESL_STATE,0);
        s->expected=color?ESL_FRAME:ESL_PLANE;s->received=0;s->target_mode=mode;
        s->upload=true;s->upload_at=uptime;return ack(op,ESL_OK,0);
    }
    case 0x44: {
        if(n<5 || n>20) return ack(op,ESL_BAD,0);
        if(!s->upload) return ack(op,ESL_STATE,0);
        uint16_t off=(uint16_t)((uint16_t)p[2]|((uint16_t)p[3]<<8));
        size_t count=n-4;
        if(off!=s->received || count>(size_t)(s->expected-s->received)) return ack(op,ESL_BAD,s->received);
        memcpy(s->frame+off,p+4,count); s->received+=(uint16_t)count;s->upload_at=uptime;
        return ack(op,ESL_OK,s->received);
    }
    case 0x46: {
        if(n!=6) return ack(op,ESL_BAD,0);
        if(!s->upload || s->received!=s->expected) return ack(op,ESL_STATE,0);
        if(le32(p+2)!=esl_crc32(s->frame,s->expected)) return ack(op,ESL_BAD,0);
        uint16_t length=s->expected;
        if(length==ESL_PLANE && (s->hal.flags&ESL_RED)) {
            memset(s->frame+ESL_PLANE,0,ESL_PLANE);length=ESL_FRAME;
        }
        clear_upload(s);s->pending=2;
        if(!s->hal.display(s->hal.ctx,s->frame,length)) {s->pending=0;return ack(op,ESL_IO,0);}
        return empty();
    }
    case 0x58:
        if(n!=2) return ack(op,ESL_BAD,0);
        clear_upload(s);return ack(op,ESL_OK,0);
    default: return ack(op,ESL_BAD,0);
    }
}
esl_reply esl_complete(esl *s,esl_status result,const esl_battery *b,uint32_t uptime) {
    uint8_t pending=s->pending;
    if(!pending) return empty();
    s->pending=0;
    if((s->hal.flags&ESL_BATTERY) && valid_battery(b)) {s->battery=*b;s->battery_valid=true;}
    else s->battery_valid=false;
    if(result==ESL_OK) {
        if(pending==1 || pending==3) {
            if(pending==1) {s->synced=true;s->base_epoch=s->render_epoch;s->base_uptime=s->render_uptime;}
            s->mode=ESL_CLOCK;s->clock_record=true;s->last_shown=s->render_epoch;s->last_temp=s->render_temp;
        } else s->mode=s->target_mode;
    }
    if(s->synced) s->refresh_at=esl_next_refresh(now_epoch(s,uptime));
    if(pending==1) return short_reply(0x10,result);
    if(pending==2) return ack(0x46,result,result==ESL_OK?s->mode:0);
    return empty();
}
void esl_tick(esl *s,uint32_t uptime) {
    if(s->upload && uptime-s->upload_at>=UPLOAD_TIMEOUT) clear_upload(s);
    if(s->pending || s->upload || !s->synced || s->mode!=ESL_CLOCK) return;
    uint32_t t=now_epoch(s,uptime);
    if(t>=MAX_EPOCH || t<MIN_EPOCH || t<s->refresh_at) return;
    s->refresh_at=esl_next_refresh(t);
    (void)start_clock(s,t,3);
}
void esl_disconnect(esl *s) { if(!s->pending) clear_upload(s); }
