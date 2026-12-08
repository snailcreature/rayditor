#ifndef QUEUE_H
#define QUEUE_H
#include "int_array.h"
#include <raylib.h>

/*
 * LIFO queue structure for integers.
 */
typedef struct IntQueue {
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
IntQueue IntQueue_new(int max_length);

/*
 * Free the allocated memory of the given queue.
 */
void IntQueue_free(IntQueue *queue);

/*
 * Pop the value at the front of the queue. It will provide the
 * last-enqueued value, or a new value if the queue has nothing stored.
 * 
 * If the queue is empty or the maximum length has been reached, returns -1.
 */
int IntQueue_dequeue(IntQueue *queue);

/*
 * Push a value onto the queue, marking it as available for use.
 */
void IntQueue_enqueue(IntQueue *queue, unsigned int value);

#endif // !QUEUE_H
