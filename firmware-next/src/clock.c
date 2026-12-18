#include "esl.h"
#include <string.h>
/* Original 5x7 numeric glyphs, row-major; no font library. */
static const uint8_t digits[10][7]={
 {14,17,17,17,17,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
 {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
 {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
 {14,17,17,15,1,1,14}};
static void pixel(uint8_t *f,unsigned x,unsigned y,bool red) {
 if(x>=ESL_W || y>=ESL_H)return;
 unsigned i=x*13+y/8;uint8_t m=(uint8_t)(0x80u>>(y%8));
 if(red) {f[i]|=m;f[ESL_PLANE+i]|=m;}
 else {f[i]&=(uint8_t)~m;f[ESL_PLANE+i]&=(uint8_t)~m;}
}
static void box(uint8_t *f,unsigned x,unsigned y,unsigned w,unsigned h,bool red) {
 for(unsigned i=0;i<w;i++)for(unsigned j=0;j<h;j++)pixel(f,x+i,y+j,red);
}
static void digit(uint8_t *f,unsigned x,unsigned y,unsigned d,unsigned k,bool red) {
 for(unsigned j=0;j<7;j++)for(unsigned i=0;i<5;i++)
  if(digits[d][j]&(16u>>i))box(f,x+i*k,y+j*k,k,k,red);
}
static void two(uint8_t *f,unsigned x,unsigned y,unsigned n,unsigned k,bool red) {
 digit(f,x,y,n/10,k,red);digit(f,x+6*k,y,n%10,k,red);
}
static bool leap(unsigned y){return (y%4==0 && y%100!=0)||y%400==0;}
static void date(uint32_t days,unsigned *year,unsigned *month,unsigned *day){
 unsigned y=1970,m=1;static const unsigned lens[]={31,28,31,30,31,30,31,31,30,31,30,31};
 while(days>=365u+(unsigned)leap(y)){days-=365u+(unsigned)leap(y);y++;}
 while(m<12){unsigned n=lens[m-1]+(m==2 && leap(y));if(days<n)break;days-=n;m++;}
 *year=y;*month=m;*day=days+1;
}
void esl_clock_frame(uint8_t f[ESL_FRAME],uint32_t epoch,int8_t temp,bool red){
 memset(f,255,ESL_PLANE);memset(f+ESL_PLANE,0,ESL_PLANE);
 uint32_t local=epoch+28800u,t=local%86400u;unsigned y,m,d;
 date(local/86400u,&y,&m,&d);
 two(f,8,3,y/100,3,red);two(f,44,3,y%100,3,red);box(f,81,12,7,3,red);
 two(f,91,3,m,3,red);box(f,128,12,7,3,red);two(f,138,3,d,3,red);
 two(f,7,29,t/3600u,7,false);box(f,94,40,7,7,false);box(f,94,61,7,7,false);
 two(f,111,29,(t/60u)%60u,7,false);
 box(f,7,82,198,1,false);
 unsigned v=(unsigned)(temp<0?-(int)temp:temp);
 if(temp<0)box(f,8,93,5,2,false);
 if(v>=100)digit(f,16,87,v/100,2,false);
 two(f,28,87,v%100,2,false);
 box(f,54,87,4,2,false);box(f,54,87,2,4,false);box(f,56,89,2,2,false);
 /* C shape */
 box(f,62,87,8,2,false);box(f,62,87,2,12,false);box(f,62,97,8,2,false);
}
