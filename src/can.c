#include "bms.h"

void encode(Status s, uint8_t b[8])
{
    b[0]=s.active;
    b[1]=s.latched;
    b[2]=s.latched!=0;
    b[3]=s.sequence;
    b[4]=(uint8_t)s.min_mv;
    b[5]=(uint8_t)(s.min_mv>>8);
    b[6]=(uint8_t)s.max_mv;
    b[7]=(uint8_t)(s.max_mv>>8);
}

bool decode(uint16_t id, unsigned len, const uint8_t *b, Status *out)
{
    if (!b || !out || id!=STATUS_ID || len!=8) return false;
    if ((b[0]&~b[1]) || (b[1]&~31u) || b[2]!=(b[1]!=0)) return false;
    uint16_t lo=b[4] | ((uint16_t)b[5]<<8);
    uint16_t hi=b[6] | ((uint16_t)b[7]<<8);
    if (lo>hi) return false;
    *out=(Status){b[0],b[1],b[3],lo,hi};
    return true;
}
