#include "queue.h"

IntQueue IntQueue_new(int max_length) {
    return (IntQueue){
        GrowableArrayInt_new(),
        max_length,
        0,
    };
}

void IntQueue_free(IntQueue *queue) {
    queue->head       = 0;
    queue->max_length = 0;
    GrowableArrayInt_free(&queue->store);
}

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

void IntQueue_enqueue(IntQueue *queue, unsigned int value) {
    if (value <= 0 || value >= queue->head) {
        return;
    }
    GrowableArrayInt_push(&queue->store, value);
}
