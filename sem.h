#define MAX_SEMS 32
 struct semaphore {
 struct spinlock lock;
 int value;
 int used;
};
