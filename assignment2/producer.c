#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>

#include <sys/ipc.h>
#include <sys/shm.h>

#include <semaphore.h>
#include <fcntl.h>

#include "buffer.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <producer_id> <num_items>\n", argv[0]);
        exit(1);
    }

    int producer_id = atoi(argv[1]);
    int num_items = atoi(argv[2]);

    int created = 0;

    // Try to create shared memory first
    int shm_id = shmget(SHM_KEY,
                        sizeof(shared_buffer_t),
                        IPC_CREAT | IPC_EXCL | 0666);

    // If it already exists, just get it
    if (shm_id == -1) {
        if (errno == EEXIST) {
            shm_id = shmget(SHM_KEY,
                            sizeof(shared_buffer_t),
                            0666);
        } else {
            perror("shmget");
            exit(1);
        }
    } else {
        created = 1;
    }

    // Attach shared memory to this process
    shared_buffer_t *shared_buffer =
        (shared_buffer_t *)shmat(shm_id, NULL, 0);

    if (shared_buffer == (void *)-1) {
        perror("shmat");
        exit(1);
    }

    // Only initialize the buffer if this process created it
    if (created) {
        shared_buffer->head = 0;
        shared_buffer->tail = 0;
        shared_buffer->count = 0;

        // Clean old named semaphores if they exist
        sem_unlink(SEM_EMPTY);
        sem_unlink(SEM_FULL);
        sem_unlink(SEM_MUTEX);
    }

    // Open named semaphores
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

        item.value = producer_id * 1000 + i;
        item.producer_id = producer_id;

        // Wait for empty space, then lock the buffer
        sem_wait(empty);
        sem_wait(mutex);

        // Critical section: add item to circular buffer
        shared_buffer->buffer[shared_buffer->head] = item;
        shared_buffer->head =
            (shared_buffer->head + 1) % BUFFER_SIZE;
        shared_buffer->count++;

        // Unlock buffer, then signal that one full slot exists
        sem_post(mutex);
        sem_post(full);

        printf("Producer %d: Produced value %d\n",
               producer_id,
               item.value);

        fflush(stdout);
    }

    // Detach and close
    shmdt(shared_buffer);

    sem_close(empty);
    sem_close(full);
    sem_close(mutex);

    return 0;
}
