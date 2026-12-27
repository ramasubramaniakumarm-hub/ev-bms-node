#ifndef BMS_H
#define BMS_H
#include <stdint.h>
#include <stdbool.h>

enum { CELLS=13, OV=1, UV=2, OC=4, OT=8, MISSING=16, STATUS_ID=0x321 };
typedef struct {
    uint16_t mv[CELLS];
    int32_t ma;
    int16_t temp_c;
} Sample;
typedef struct {
    uint8_t active, latched;
    bool reset_held;
} Monitor;
typedef struct {
    uint8_t active, latched, sequence;
    uint16_t min_mv, max_mv;
} Status;

Status update(Monitor *m, const Sample *s, bool reset, uint8_t seq);
void encode(Status s, uint8_t bytes[8]);
bool decode(uint16_t id, unsigned len, const uint8_t *bytes, Status *out);
#endif
