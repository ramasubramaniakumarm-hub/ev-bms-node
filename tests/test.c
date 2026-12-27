#include "bms.h"
#include <assert.h>
#include <stdio.h>

int main(void)
{
    Monitor m={0};
    Sample s={0};
    for(int i=0;i<CELLS;i++) s.mv[i]=3700;
    assert(!update(&m,&s,false,0).latched);
    s.mv[12]=4200;
    Status st=update(&m,&s,false,255);
    assert(st.active==OV && st.latched==OV);
    uint8_t b[8];
    encode(st,b);
    const uint8_t expected[]={1,1,1,255,0x74,0x0e,0x68,0x10};
    for(int i=0;i<8;i++) assert(b[i]==expected[i]);
    Status out;
    assert(decode(STATUS_ID,8,b,&out));
    assert(out.min_mv==3700 && out.max_mv==4200 && out.sequence==255);
    assert(!decode(0,8,b,&out));
    assert(!decode(STATUS_ID,7,b,&out));
    b[2]=0;
    assert(!decode(STATUS_ID,8,b,&out));
    s.mv[12]=4150;
    assert(update(&m,&s,true,0).active==OV);
    s.mv[12]=4100;
    assert(update(&m,&s,true,0).latched==OV);
    update(&m,&s,false,0);
    assert(!update(&m,&s,true,0).latched);
    s.mv[12]=4150;
    assert(!update(&m,&s,false,0).active);
    s.mv[0]=3000;
    assert(update(&m,&s,false,0).active==UV);
    s.ma=-30000;
    s.temp_c=60;
    s.mv[12]=4200;
    assert(update(&m,&s,false,0).active==(UV|OV|OC|OT));
    assert(update(&m,NULL,true,0).latched==31);
    s.mv[0]=3200; s.mv[12]=4100; s.temp_c=55; s.ma=-25000;
    assert(!update(&m,&s,false,0).active);
    assert(!update(&m,&s,true,0).latched);
    s.ma=30000;
    assert(update(&m,&s,false,0).active==OC);
    puts("PASS: protection, recovery, missing data and CAN codec");
}
