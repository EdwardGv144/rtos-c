#pragma once
#include <stdint.h>

// Function pointer types for task behavior
typedef void (*task_setup_fn)(void *ctx);     // called once at start
typedef void (*task_step_fn)(void *ctx);      // called every scheduler tick
typedef void (*task_teardown_fn)(void *ctx);  // called once at stop

// Struct that represents a single cooperative task
typedef struct {
  const char* name;         // task name (for debugging/ID)
  uint32_t    period_ms;    // how often to run (period)
  uint32_t    last_run_ms;  // last time this task was executed
  void*       ctx;          // user-defined context (task state)
  task_setup_fn     setup;  // optional init function
  task_step_fn      step;   // mandatory "do work" function
  task_teardown_fn  teardown; // optional cleanup
  uint8_t     active;       // 1 if enabled, 0 if disabled
} Task;

// Inline initializer: fills the Task struct fields
static inline void task_init(Task* t, const char* name, uint32_t period_ms,
                             void* ctx, task_setup_fn setup,
                             task_step_fn step, task_teardown_fn teardown) {
  t->name = name;
  t->period_ms = period_ms;
  t->last_run_ms = 0u;
  t->ctx = ctx;
  t->setup = setup;
  t->step = step;
  t->teardown = teardown;
  t->active = 1u;
}
