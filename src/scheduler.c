#include "rtos/scheduler.h"

// Reset scheduler state
void sched_init(Scheduler* s){ s->count=0; s->started=0; }

// Add a task to the scheduler (returns -1 if full)
int sched_add(Scheduler* s, Task* t){
  if (s->count >= SCHED_MAX_TASKS) return -1;
  s->tasks[s->count++] = t;
  return 0;
}

// Start scheduler: call setup() for all tasks
void sched_start(Scheduler* s){
  if (s->started) return;
  for (uint32_t i=0;i<s->count;i++){
    Task* t = s->tasks[i];
    t->last_run_ms = 0u;
    if (t->setup) t->setup(t->ctx);
  }
  s->started = 1;
}

// Stop scheduler: call teardown() for all tasks
void sched_stop(Scheduler* s){
  if (!s->started) return;
  for (uint32_t i=0;i<s->count;i++){
    Task* t = s->tasks[i];
    if (t->teardown) t->teardown(t->ctx);
  }
  s->started = 0;
}

// Tick scheduler: run any task whose period has elapsed
void sched_tick(Scheduler* s, uint32_t now_ms){
  if (!s->started) return;
  for (uint32_t i=0;i<s->count;i++){
    Task* t = s->tasks[i];
    if (!t->active) continue;
    if ((uint32_t)(now_ms - t->last_run_ms) >= t->period_ms){
      t->last_run_ms = now_ms;
      if (t->step) t->step(t->ctx);
    }
  }
}
