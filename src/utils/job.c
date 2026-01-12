

#include <stdio.h>
#include <stdlib.h>
#define NICE_0_LOAD 1024
#include "../utils/crypto.h"
#include "../utils/job.h"

void get_weight_from_nice(Job *CurrentJob) {
  if (!CurrentJob)
    return;
  u32 index = (u32)CurrentJob->Nice + 20;
  CurrentJob->Weight = weight_lookup[index];
}

void change_nice_level(Job *CurrentJob, i8 NewLevel) {
  if (!CurrentJob)
    return;
  if (NewLevel < -20)
    NewLevel = -20;
  if (NewLevel > 19)
    NewLevel = 19;
  CurrentJob->Nice = NewLevel;
  get_weight_from_nice(CurrentJob);
}

int create_job(const u8 Nice, const u32 Weight) {
  if (!(Nice || Weight))
    return -1;
  Job *NewJob = (Job *)malloc(sizeof(Job));
  if (!NewJob)
    return -1;
  unsigned char MutableString[32];
  if (generate_id(MutableString, sizeof(MutableString)) != 0)
    return -1;
  NewJob->ID = to_u32((unsigned char *)MutableString);
  NewJob->Nice = Nice;
  get_weight_from_nice(NewJob);
  NewJob->vruntime = 0;
}
