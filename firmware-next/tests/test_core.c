#include "esl.h"
#include "esl_link.h"
#include "panel_map.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct {unsigned starts;uint16_t len;bool allow;const uint8_t *ptr;} mock;
static bool display(void *v,const uint8_t *p,uint16_t n){mock *m=v;if(!m->allow)return false;m->starts++;m->len=n;m->ptr=p;return true;}
static bool temperature(void *v,int8_t *n){(void)v;*n=17;return true;}
static esl s;static mock m;
static void init(uint8_t flags){m=(mock){0,0,true,NULL};esl_init(&s,(esl_hal){&m,display,temperature,flags});}
static esl_reply req(const uint8_t *p,size_t n,uint32_t t){return esl_request(&s,p,n,t);}
#define REQ(t,...) req((const uint8_t[]){__VA_ARGS__},sizeof((const uint8_t[]){__VA_ARGS__}),t)
static void ok(esl_reply r,uint8_t op){assert(r.len==5 && r.bytes[0]==0x10 && r.bytes[1]==0 && r.bytes[2]==op);}
static void test_info(void){
 init(31);esl_reply r=REQ(0,0x22);assert(r.len==3&&r.bytes[1]==0x57&&r.bytes[2]==0x71);
 r=REQ(0,0x10,0x5b);assert(r.len==10&&r.bytes[5]==9&&r.bytes[6]==212&&r.bytes[7]==104&&r.bytes[8]==31);
 assert(REQ(0,0x10,0x56).bytes[1]!=0);assert(REQ(0,0x10,0x52).bytes[1]!=0);
 assert(esl_crc32((const uint8_t *)"123456789",9)==0xcbf43926u);
}
static void test_clock(void){
 init(31);uint32_t epoch=1765944000u; /* local noon, 2025-12-17 */
 esl_reply r=REQ(100,0x10,0x43,(uint8_t)epoch,(uint8_t)(epoch>>8),(uint8_t)(epoch>>16),(uint8_t)(epoch>>24));
 assert(r.len==0 && m.starts==1 && m.len==ESL_FRAME && s.mode==0 && !s.synced);
 esl_battery b={3000,2800,14,2,false};
 r=esl_complete(&s,ESL_OK,&b,114);assert(r.len==2&&r.bytes[1]==0 && s.mode==1);
 r=REQ(114,0x10,0x52);assert(r.len==7&&r.bytes[6]==17&&s.last_shown==epoch);
 r=REQ(114,0x10,0x56);assert(r.len==10 && r.bytes[8]==2 && r.bytes[6]==14);
 uint32_t due=s.refresh_at;uint32_t t=100+due-epoch;
 esl_tick(&s,t-1);assert(m.starts==1);esl_tick(&s,t);assert(m.starts==2&&s.pending==3);
 assert(esl_complete(&s,ESL_OK,&b,t+14).len==0);
 assert(s.last_shown==due);
 assert(esl_next_refresh(86400u-28800u+8u*3600u-1u)==86400u-28800u+8u*3600u);
 assert(esl_next_refresh(86400u-28800u+8u*3600u)==86400u-28800u+8u*3600u+120u);
 assert(esl_next_refresh(86400u-28800u+22u*3600u)==86400u-28800u+22u*3600u+300u);
}
static void send_frame(uint8_t mode,uint16_t len){
 uint8_t packet[20]={0x10,0x44};
 uint8_t expected[ESL_FRAME];
 for(unsigned i=0;i<len;i++)expected[i]=(uint8_t)(i*29u);
 ok(REQ(0,0x10,0x42,mode),0x42);
 assert(REQ(0,0x10,0x44,1,0,42).bytes[1]==ESL_BAD);
 assert(REQ(0,0x10,0x46,0,0,0,0).bytes[1]==ESL_STATE);
 for(uint16_t off=0;off<len;){unsigned count=(unsigned)(len-off);if(count>16)count=16;
 packet[2]=(uint8_t)off;packet[3]=(uint8_t)(off>>8);memcpy(packet+4,expected+off,count);
 esl_reply r=req(packet,4+count,1);ok(r,0x44);off+=(uint16_t)count;assert(((unsigned)r.bytes[3]|((unsigned)r.bytes[4]<<8))==off);}
 uint32_t c=esl_crc32(expected,len);uint32_t bad=c^1u;
 assert(REQ(2,0x10,0x46,(uint8_t)bad,(uint8_t)(bad>>8),(uint8_t)(bad>>16),(uint8_t)(bad>>24)).bytes[1]==ESL_BAD);
 assert(m.starts==0);
 assert(REQ(2,0x10,0x46,(uint8_t)c,(uint8_t)(c>>8),(uint8_t)(c>>16),(uint8_t)(c>>24)).len==0);
 assert(m.starts==1 && m.len==ESL_FRAME && memcmp(m.ptr,expected,len)==0);
 if(len==ESL_PLANE)for(unsigned i=ESL_PLANE;i<ESL_FRAME;i++)assert(m.ptr[i]==0);
 assert(REQ(3,0x10,0x42,5).bytes[1]==ESL_STATE);
 esl_reply r=esl_complete(&s,ESL_OK,NULL,20);ok(r,0x46);assert(r.bytes[3]==(mode>3?mode-2:mode));
}
static void test_frame(void){init(31);send_frame(5,ESL_FRAME);assert(s.mode==3);init(31);send_frame(2,ESL_PLANE);assert(s.mode==2);}
static void test_abort_bounds(void){
 init(31);ok(REQ(0,0x10,0x42,4),0x42);esl_tick(&s,60);assert(!s.upload);
 assert(REQ(61,0x10,0x44,0,0,1).bytes[1]==ESL_STATE);
 ok(REQ(61,0x10,0x42,3),0x42);esl_disconnect(&s);assert(!s.upload);
 ok(REQ(62,0x10,0x42,3),0x42);ok(REQ(63,0x10,0x58),0x58);assert(!s.upload);
 assert(REQ(0,0x10,0x43,0,0,0,0).bytes[1]==ESL_BAD);
 init(ESL_LABEL);assert(REQ(0,0x10,0x42,5).bytes[1]==ESL_STATE);
 assert(REQ(0,0x10,0x42,3).bytes[1]==ESL_STATE);
}
static void test_fail(void){
 init(31);m.allow=false;
 assert(REQ(0,0x10,0x43,0x00,0x00,0x88,0x69).bytes[1]==ESL_IO);
 assert(!s.pending && !s.synced && s.mode==0);
 m.allow=true;assert(REQ(0,0x10,0x43,0x00,0x00,0x88,0x69).len==0);
 assert(esl_complete(&s,ESL_TIMEOUT,NULL,60).bytes[1]==ESL_TIMEOUT);assert(!s.synced&&s.mode==0);
}
static void test_render(void){
 static uint8_t f[ESL_FRAME];esl_clock_frame(f,1765944000u,17,true);
 size_t black=0,red=0;for(unsigned i=0;i<ESL_PLANE;i++){if(f[i]!=255)black++;if(f[i+ESL_PLANE])red++;assert((f[i+ESL_PLANE]&~f[i])==0);}
 assert(black>50&&red>10);esl_clock_frame(f,1765944000u,-5,false);for(unsigned i=ESL_PLANE;i<ESL_FRAME;i++)assert(f[i]==0);
}
static esl_link link;
typedef struct {unsigned n;bool allow;uint16_t peer;uint8_t last[10];} transport;
static bool notify(void *v,uint16_t peer,const uint8_t *p,uint8_t n){
 transport *t=v;if(!t->allow)return false;t->peer=peer;t->n++;memcpy(t->last,p,n);return true;
}
static void test_link(void){
 transport t={0,false,0,{0}};m=(mock){0,0,true,NULL};
 esl_link_init(&link,(esl_hal){&m,display,temperature,31},notify,&t);
 assert(esl_link_connect(&link,1));assert(!esl_link_connect(&link,2));
 uint8_t identify[]={0x22};assert(!esl_link_write(&link,1,identify,1,0));
 esl_link_subscribe(&link,1,true);assert(esl_link_write(&link,1,identify,1,0));
 assert(link.queued.len==3 && !esl_link_write(&link,1,identify,1,0));
 t.allow=true;esl_link_poll(&link,0);assert(t.n==1&&t.last[1]==0x57);
 uint8_t sync[]={0x10,0x43,0,0,0x88,0x69};
 assert(esl_link_write(&link,1,sync,sizeof sync,1));assert(link.core.pending==1);
 esl_link_disconnect(&link,1);assert(esl_link_connect(&link,2));esl_link_subscribe(&link,2,true);
 esl_link_display_done(&link,ESL_OK,NULL,15);
 assert(t.n==1 && link.core.mode==1);
 assert(esl_link_write(&link,2,identify,1,15));assert(t.n==2&&t.peer==2);
}
static void test_panel_map(void){
 static uint8_t frame[ESL_FRAME];memset(frame,255,ESL_PLANE);memset(frame+ESL_PLANE,0,ESL_PLANE);
 frame[0]=0x7f;frame[ESL_PLANE]=0x40;
 uint8_t v=0;esl_panel_map map={0};
 assert(esl_panel_byte(frame,ESL_FRAME,map,0,0,&v)&&v==0x7f);
 assert(esl_panel_byte(frame,ESL_FRAME,map,1,0,&v)&&v==0x40);
 map.invert_red=true;assert(esl_panel_byte(frame,ESL_FRAME,map,1,0,&v)&&v==0xbf);
 map.lsb_first=true;assert(esl_panel_byte(frame,ESL_FRAME,map,0,0,&v)&&v==0xfe);
 map=(esl_panel_map){.transpose=true};assert(esl_panel_byte(frame,ESL_FRAME,map,0,0,&v)&&v==0x7f);
 assert(!esl_panel_byte(frame,ESL_PLANE,map,1,0,&v));assert(!esl_panel_byte(frame,ESL_FRAME,map,0,2808,&v));
}
int main(void){
 test_info();test_clock();test_frame();test_abort_bounds();test_fail();test_render();test_link();test_panel_map();
 printf("PASS: 8 test groups; core state %zu bytes; frame %u bytes\n",sizeof(esl),(unsigned)ESL_FRAME);
 return 0;
}
