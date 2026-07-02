#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <semaphore.h>
#include <fcntl.h>

#include "buffer.h"



int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <consumer_id> <num_items>\n", argv[0]);
        exit(1);
    }

    int consumer_id = atoi(argv[1]);
    int num_items = atoi(argv[2]);



    // Get existing shared memory
    int shm_id = shmget(SHM_KEY,
                        sizeof(shared_buffer_t),
                        0666);

    if (shm_id == -1) {
        perror("shmget");
        fprintf(stderr, "Shared memory does not exist. Run producer first.\n");
        exit(1);
    }

    // Attach shared memory
    shared_buffer_t *shared_buffer =
        (shared_buffer_t *)shmat(shm_id, NULL, 0);

    if (shared_buffer == (void *)-1) {
        perror("shmat");
        exit(1);
    }

    // Open semaphores
    sem_t *empty = sem_open(SEM_EMPTY, O_CREAT, 0644, BUFFER_SIZE);
    sem_t *full  = sem_open(SEM_FULL,  O_CREAT, 0644, 0);
    sem_t *mutex = sem_open(SEM_MUTEX, O_CREAT, 0644, 1);

    if (empty == SEM_FAILED || full == SEM_FAILED || mutex == SEM_FAILED) {
        perror("sem_open");
        shmdt(shared_buffer);
        exit(1);
    }
    for (int i = 0; i < num_items; i++) {
        item_t item;



        // Wait for an item, then lock the buffer
        sem_wait(full);
        sem_wait(mutex);



        // Critical section: remove item from circular buffer
        item = shared_buffer->buffer[shared_buffer->tail];
        shared_buffer->tail =
            (shared_buffer->tail + 1) % BUFFER_SIZE;
        shared_buffer->count--;



        // Unlock buffer, then signal that one empty slot exists
        sem_post(mutex);
        sem_post(empty);
        printf("Consumer %d: Consumed value %d from Producer %d\n",
               consumer_id,
               item.value,
               item.producer_id);

        fflush(stdout);
    }
    // Detach and close
    shmdt(shared_buffer);

    sem_close(empty);
    sem_close(full);
    sem_close(mutex);

    return 0;
}
