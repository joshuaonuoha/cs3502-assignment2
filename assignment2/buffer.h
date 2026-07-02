#ifndef BUFFER_H
#define BUFFER_H

#define BUFFER_SIZE 10
#define SHM_KEY 0x1234

#define SEM_EMPTY "/sem_empty"
#define SEM_FULL  "/sem_full"
#define SEM_MUTEX "/sem_mutex"

typedef struct {
    int value;        // The data
    int producer_id;  // Which producer created this item
} item_t;

typedef struct {
    item_t buffer[BUFFER_SIZE];

    int head;   // Next write position, used by producer
    int tail;   // Next read position, used by consumer
    int count;  // Current number of items in the buffer

} shared_buffer_t;

#endif
