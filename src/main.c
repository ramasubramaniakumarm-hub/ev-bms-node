#include "bms.h"
#include <stdio.h>

int main(void)
{
    Sample s={.ma=8000,.temp_c=30};
    for (int i=0;i<CELLS;i++) s.mv[i]=3700;
    Monitor m={0};
    puts("ms   last_mV reset active latched state    CAN");
    for (unsigned t=0;t<=500;t+=10) {
        s.mv[12]=t<100?3700:t<200?4200:t<300?4150:4100;
        bool reset=(t>=200 && t<=300) || t==500;
        Status st=update(&m,&s,reset,t/100);
        if (t%100) continue;
        uint8_t b[8];
        encode(st,b);
        printf("%3u  %7u %5d %6u %7u %-8s %03X#",t,(unsigned)s.mv[12],
               reset,(unsigned)st.active,(unsigned)st.latched,
               st.latched?"TRIPPED":"RUN",(unsigned)STATUS_ID);
        for (unsigned i=0;i<8;i++) printf("%02X",(unsigned)b[i]);
        puts("");
    }
}
