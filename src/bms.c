#include "bms.h"

// In the deadband, preserve the previous value of this bit.
static void check(Monitor *m, uint8_t bit, bool trip, bool clear)
{
    if (trip) m->active |= bit;
    else if (clear) m->active &= ~bit;
}

Status update(Monitor *m, const Sample *s, bool reset, uint8_t seq)
{
    uint16_t lo=0, hi=0;
    if (!s) {
        m->active |= MISSING; // no evidence that an earlier fault cleared
    } else {
        m->active &= ~MISSING;
        lo=hi=s->mv[0];
        for (unsigned i=1; i<CELLS; ++i) {
            if (s->mv[i]<lo) lo=s->mv[i];
            if (s->mv[i]>hi) hi=s->mv[i];
        }
        // Fictional test boundaries for a desktop exercise only.
        check(m, OV, hi>=4200, hi<=4100);
        check(m, UV, lo<=3000, lo>=3200);
        check(m, OC, s->ma>=30000 || s->ma<=-30000,
                     s->ma>=-25000 && s->ma<=25000);
        check(m, OT, s->temp_c>=60, s->temp_c<=55);
    }
    m->latched |= m->active;
    // Holding reset through a fault must not automatically rearm.
    if (reset && !m->reset_held && !m->active) m->latched=0;
    m->reset_held=reset;
    return (Status){m->active,m->latched,seq,lo,hi};
}
