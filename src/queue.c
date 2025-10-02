#include "../include/queue.h"

#include <stdio.h>
#include <stdlib.h>

struct Node_s {
	void *value;
	struct Node_s *next;
};

typedef struct Node_s *Node;

Node new_node(void *v) {
	Node n = malloc(sizeof(struct Node_s));
	n->value = v;
	n->next = NULL;
	return n;
}

struct Queue_s {
	Node head;
	Node tail;
};

Queue new_queue() {
	Queue q = malloc(sizeof(struct Queue_s));
	Node dummy = new_node(NULL);
	q->head = dummy;
	q->tail = dummy;
	return q;
}

bool queue_is_empty(Queue q) {
	return q->head->next == NULL;
}

void enqueue(Queue q, void *v) {
	q->tail->next = new_node(v);
	q->tail = q->tail->next;
}

void *queue_peek(Queue q) {
	return q->head->next ? q->head->next->value : NULL;
}

void *dequeue(Queue q) {
	if (queue_is_empty(q)) return NULL;

	Node n = q->head->next;
	q->head->next = n->next;
	if (queue_is_empty(q)) q->tail = q->head;

	void *value = n->value;
	free(n);
	return value;
}

void queue_print(Queue q, void (*print)(void *)) {
	Node curr = q->head->next;
	while (curr) {
		print(curr->value);
		curr = curr->next;
	}
	printf("\n");
}

void queue_free(Queue q) {
	Node curr = q->head;
	while (curr) {
		Node tmp = curr;
		curr = curr->next;
		free(tmp);
	}
	free(q);
}
