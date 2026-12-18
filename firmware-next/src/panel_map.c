#include "panel_map.h"
bool esl_panel_byte(const uint8_t *frame,uint16_t length,esl_panel_map map,
                    unsigned plane,unsigned index,uint8_t *value) {
    if(!frame||!value||(length!=ESL_FRAME && length!=ESL_PLANE)||plane>1||
       (plane==1 && length!=ESL_FRAME))return false;
    unsigned w=map.transpose?ESL_H:ESL_W,h=map.transpose?ESL_W:ESL_H;
    unsigned stride=(h+7u)/8u;
    if(index>=w*stride)return false;
    unsigned col=index/stride,b=index%stride;
    uint8_t out=0;
    for(unsigned bit=0;bit<8;bit++){
        unsigned row=b*8+bit;bool set=plane==0; /* white in padded area */
        if(row<h){
            unsigned x=map.transpose?row:col,y=map.transpose?col:row;
            if(map.mirror_x)x=ESL_W-1-x;
            if(map.mirror_y)y=ESL_H-1-y;
            set=(frame[plane*ESL_PLANE+x*13+y/8] & (0x80u>>(y%8)))!=0;
        }
        if(plane?map.invert_red:map.invert_black)set=!set;
        if(set)out|=(uint8_t)(map.lsb_first?(1u<<bit):(0x80u>>bit));
    }
    *value=out;return true;
}
