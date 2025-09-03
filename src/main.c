#include "rtos/scheduler.h"
#include <stdio.h>
#include <windows.h> // for Sleep() on Windows

// Context struct for tasks (can hold state/data)
typedef struct { int counter; } Ctx;

// Producer task: increments a counter
void producer_step(void* ctx) {
  Ctx* c = (Ctx*)ctx;
  c->counter++;
}

// Consumer task: prints the current counter
void consumer_step(void* ctx) {
  Ctx* c = (Ctx*)ctx;
  printf("count=%d\n", c->counter);
}

int main(void) {
  Scheduler sch; sched_init(&sch);
  Ctx shared = {0};

  // Create two tasks: producer (10ms) and consumer (50ms)
  Task t_prod, t_cons;
  task_init(&t_prod, "producer", 10, &shared, 0, producer_step, 0);
  task_init(&t_cons, "consumer", 50, &shared, 0, consumer_step, 0);

  // Register tasks with the scheduler
  sched_add(&sch, &t_prod);
  sched_add(&sch, &t_cons);
  sched_start(&sch);

  // Main loop: simulate time with Sleep() and tick every 10ms
  uint32_t now = 0;
  for (int i=0; i<30; i++){
    sched_tick(&sch, now);
    Sleep(10); // wait 10 ms
    now += 10;
  }

  sched_stop(&sch);
  return 0;
}
