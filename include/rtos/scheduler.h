#pragma once
#include <stdint.h>
#include "task.h"

#define SCHED_MAX_TASKS 8  // max number of tasks in scheduler

// Scheduler struct: holds an array of Task pointers
typedef struct {
  Task*    tasks[SCHED_MAX_TASKS];
  uint32_t count;     // number of registered tasks
  uint8_t  started;   // 1 if scheduler is running
} Scheduler;

// Public scheduler API
void sched_init(Scheduler* s);                  // reset scheduler
int  sched_add(Scheduler* s, Task* t);          // add a new task
void sched_start(Scheduler* s);                 // call setup() for all tasks
void sched_stop(Scheduler* s);                  // call teardown() for all tasks
void sched_tick(Scheduler* s, uint32_t now_ms); // run tasks that are "due"
