#ifndef QUEUE_C
#define QUEUE_C
#include "int_array.c"
#include <raylib.h>

/*
 * LIFO queue structure for integers.
 */
typedef struct {
    GrowableArrayInt store;
    unsigned int     max_length;
    unsigned int     head;
} IntQueue;

/*
 * Create a new queue structure.
 *
 * - `max_length` - Maximum number of items in the queue. Provide 0 for an
 *   unlimited queue
 */
IntQueue IntQueue_new(int max_length) {
    return (IntQueue){
        GrowableArrayInt_new(),
        max_length,
        0,
    };
}

/*
 * Free the allocated memory of the given queue.
 */
void IntQueue_free(IntQueue *queue) {
    queue->head       = 0;
    queue->max_length = 0;
    GrowableArrayInt_free(&queue->store);
}

/*
 * Pop the value at the front of the queue. It will provide the
 * last-enqueued value, or a new value if the queue has nothing stored.
 * 
 * If the queue is empty or the maximum length has been reached, returns -1.
 */
int IntQueue_dequeue(IntQueue *queue) {
    if (queue->store.length > 0) {
        return GrowableArrayInt_pop(&queue->store);
    }

    if (queue->max_length <= 0 || queue->head < queue->max_length) {
        queue->head++;
        return queue->head - 1;
    }

    return -1;
}

/*
 * Push a value onto the queue, marking it as available for use.
 */
void IntQueue_enqueue(IntQueue *queue, int value) {
    if (value <= 0 || value >= queue->head) {
        return;
    }
    GrowableArrayInt_push(&queue->store, value);
}

#endif /* ifndef QUEUE_C */
