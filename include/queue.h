#pragma once
#include <stdbool.h>

typedef struct Queue_s *Queue;

Queue new_queue();
bool queue_is_empty(Queue q);
void enqueue(Queue q, void *value);
void *queue_peek(Queue q);
void *dequeue(Queue q);
void queue_free(Queue q);
