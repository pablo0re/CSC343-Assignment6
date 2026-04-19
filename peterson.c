#include <stdio.h>
#include <stdatomic.h>
#include <pthread.h>

#define ITERATIONS 100000

atomic_int turn;
atomic_bool flag[2];
int counter = 0;

void enter_section(int self) {
    int other = 1 - self;

    atomic_store(&flag[self], true);
    atomic_store(&turn, other);

    while (atomic_load(&flag[other]) && atomic_load(&turn) == other) {
        // busy wait
    }
}

void leave_section(int self) {
    atomic_store(&flag[self], false);
}

void *process(void *arg) {
    int id = *(int *)arg;

    for (int i = 0; i < ITERATIONS; i++) {
        enter_section(id);

        counter++;

        leave_section(id);
    }

    return NULL;
}

int main() {
    pthread_t t1, t2;
    int id1 = 0;
    int id2 = 1;

    atomic_init(&flag[0], false);
    atomic_init(&flag[1], false);
    atomic_init(&turn, 0);

    pthread_create(&t1, NULL, process, &id1);
    pthread_create(&t2, NULL, process, &id2);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    printf("Final counter value: %d\n", counter);
    return 0;
}
