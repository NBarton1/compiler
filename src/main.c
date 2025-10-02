#include <stdio.h>
#include <stdlib.h>

#include "../include/lexer.h"
#include "../include/token.h"
#include "../include/queue.h"
#include "../include/file.h"

int main(int argc, char **argv) {
	char *filename = argc > 1 ? argv[1] : "../test/test0.nate";
	char *file = read_file(filename);
	Queue q = tokenize(file);
	free(file);

	while (!queue_is_empty(q)) {
		Token t = dequeue(q);
		token_print(t);
		token_free(t);
	}

	queue_free(q);
}
