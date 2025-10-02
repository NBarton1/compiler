#include "../include/lexer.h"
#include "../include/token.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define EQUALS         "=="
#define NOT_EQUAL      "!="
#define LESS_EQUAL     "<="
#define GREATER_EQUAL  ">="
#define DECREMENT      "--"
#define INCREMENT      "++"
#define AND            "&&"
#define OR             "||"

#define COMMENT        "//"
#define COMMENT_START  "/*"
#define COMMENT_END    "*/"

#define COMMENT_LEN        strlen(COMMENT)
#define COMMENT_START_LEN  strlen(COMMENT_START)
#define COMMENT_END_LEN    strlen(COMMENT_END)

int multichar_symbol(char *src) {
	static const char *symbols[] = {
		EQUALS, NOT_EQUAL, LESS_EQUAL, GREATER_EQUAL, DECREMENT, INCREMENT, AND, OR
	};
	static int num_symbols = sizeof(symbols) / sizeof(symbols[0]);

	for (int i=0; i < num_symbols; i++) {
		int size = strlen(symbols[i]);
		if (strncmp(src, symbols[i], size) == 0)
			return size;
	}

	return 0;
}

void find_next_token(char **src_p) {
	char *src = *src_p;
	while (isspace(*src)) src++;
	while (strncmp(src, COMMENT, COMMENT_LEN) == 0
		|| strncmp(src, COMMENT_START, COMMENT_START_LEN) == 0)
	{
		if (strncmp(src, COMMENT, COMMENT_LEN) == 0) {
			src += COMMENT_LEN;
			while (*src != '\n' && *src != '\0') src++;
		} else if (strncmp(src, COMMENT_START, COMMENT_START_LEN) == 0) {
			src += COMMENT_START_LEN;
			while (strncmp(src, COMMENT_END, COMMENT_END_LEN) != 0 && *src != '\0') src++;
			if (strncmp(src, COMMENT_END, COMMENT_END_LEN) == 0) src += COMMENT_END_LEN;
		}
		while (isspace(*src)) src++;
	}
	*src_p = src;
}

Token next_token(char **src_p) {
	find_next_token(src_p);
	char *src = *src_p;

	if (*src == '\0')
		return NULL;

	int bytes = 1;
	if (isdigit(*src))
		while (isdigit(src[bytes])) bytes++;
	else if (isalpha(*src) || *src == '_')
		while(isalnum(src[bytes]) || src[bytes] == '_') bytes++;
	else {
		int size = multichar_symbol(src);
		if (size > 0) bytes = size;
	}

	char *lexeme = malloc(bytes+1);
	memcpy(lexeme, src, bytes);
	lexeme[bytes] = '\0';
	*src_p = src + bytes;
	return new_token(lexeme);
}

Queue tokenize(char *src) {
	Queue q = new_queue();
	Token curr = next_token(&src);
	while (curr) {
		enqueue(q, curr);
		curr = next_token(&src);
	}
	enqueue(q, new_token(strdup("")));
	return q;
}
