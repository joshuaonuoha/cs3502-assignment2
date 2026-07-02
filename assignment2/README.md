# Assignment 2: Bounded Buffer

## Course
CS 3502 - Operating Systems  
Kennesaw State University  
Summer 2026

## Author
Joshua Onuoha

## Description
This assignment implements the bounded buffer producer-consumer problem using shared memory and named semaphores.

The producer creates items and places them into a shared circular buffer.  
The consumer removes items from the shared circular buffer.

Synchronization is handled with three semaphores:

- `sem_empty` tracks empty buffer slots
- `sem_full` tracks full buffer slots
- `sem_mutex` protects the critical section

## Files

- `buffer.h` - Defines the shared buffer structure, item structure, shared memory key, and semaphore names
- `producer.c` - Produces items and writes them into the shared buffer
- `consumer.c` - Consumes items from the shared buffer
- `README.md` - Project explanation and run instructions

## Compile

```bash
gcc -Wall -o producer producer.c -pthread -lrt
gcc -Wall -o consumer consumer.c -pthread -lrt
