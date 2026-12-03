#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#define BIRDS 8
#define PERCHES 2

int
main(int argc, char *argv[])
{
  int sem = sem_init_create(PERCHES);
  if(sem < 0) {
     printf("Unable to create the bird feeder\n");
      exit(1);
}

 printf("Bird feeder is availble, there's only %d perches for the %d birds.\n", PERCHES, BIRDS);

 for(int i = 1; i < BIRDS; i++) {
   int pid = fork();
   if(pid < 0) {
      printf("fork failed\n");
      exit(1);
}

  if(pid == 0) {
     printf("[Bird %d] Patienly waiting for a perch to open up.\n", i);
     sem_wait(sem);

     printf("[Bird %d] Has found an opening to land on perch and has started eating.\n", i);
     pause(10);
     printf("[Bird %d] Has now finished eating and flys away.\n", i);

     sem_signal(sem);
     exit(0);
   }
}

for(int i = 0; i < BIRDS; i++) {
    wait(0);
}

printf("All %d brids are successfully full.\n", BIRDS);
    exit(0);
}
