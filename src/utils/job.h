#include "../utils/types.h"
#include <stdint.h>
#include <stdio.h>

static const u32 weight_lookup[40] = {
    /* -20 */ 88761, 71755, 56483, 46273, 36291,
    /* -15 */ 29154, 23254, 18705, 14949, 11916,
    /* -10 */ 9548,  7620,  6100,  4904,  3906,
    /*  -5 */ 3121,  2501,  1991,  1586,  1277,
    /*   0 */ 1024,  820,   655,   526,   423,
    /*   5 */ 335,   272,   215,   172,   137,
    /*  10 */ 110,   87,    70,    56,    45,
    /*  15 */ 36,    29,    23,    18,    15};

typedef struct {
  u32 ID; // 32 bytes
  i8 Nice = 0;
  u32 Weight;
  f64 vruntime; // we set to min
} Job;

void get_weight_from_nice(Job *CurrentJob);

void change_nice_level(Job *CurrentJob, i8 NewLevel);

int create_job(const u8 Nice, const u32 Weight);
