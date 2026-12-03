#include "types.h"
#include "param.h"
#include "riscv.h"
#include "spinlock.h"
#include "defs.h"
#include "sem.h"

struct{
 struct spinlock lock;
 struct semaphore sem[MAX_SEMS];
} semtable;

void
 sem_init_table(void)
{
initlock(&semtable.lock, "semtable");
for(int i =0; i < MAX_SEMS; i++){
   initlock(&semtable.sem[i].lock, "sem");
   semtable.sem[i].used = 0;
   semtable.sem[i].value = 0;
  }
}

int
sem_init_create(int val)
{
 if(val < 0)
 return -1;

 acquire(&semtable.lock);
 for(int i = 0; i < MAX_SEMS; i++) {
    if(semtable.sem[i].used == 0) {
       semtable.sem[i].used = 1;
       semtable.sem[i].value = val;
       release(&semtable.lock);
       return i;
  }
}
 release(&semtable.lock);
 return -1;
}

int
sem_wait(int id)
{
if(id < 0 || id >= MAX_SEMS)
    return -1;

struct semaphore *s = &semtable.sem[id];
   acquire(&s->lock);
     if(!s->used) {
       release(&s->lock);
       return -1;
}
 while(s->value <= 0) {
 sleep_prepare(s);
 release(&s->lock);
 sleep();
 acquire(&s->lock);
}
 s->value--;

 release(&s->lock);
 return 0;
}

int
sem_signal(int id)
{
if (id < 0 || id >= MAX_SEMS)
  return -1;

struct semaphore *s = &semtable.sem[id];
acquire(&s->lock);
if(!s->used) {
   release(&s->lock);
   return -1;
}
 s->value++;
 wakeup(s);

 release(&s->lock);
 return 0;
}
