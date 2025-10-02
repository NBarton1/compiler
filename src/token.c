#include "../include/token.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
	IDENT, NUMBER,

	// keywords
	INT, LONG,
	// FLOAT, DOUBLE,
	// IF, ELSE,
	// DO, WHILE, FOR,
	// SWITCH, CASE, DEFAULT,
	RETURN,

	// symbols
	ASSIGN,
	EQUALS, NOT_EQUAL,
	LESS_THAN, GREATER_THAN,
	LESS_EQUAL, GREATER_EQUAL,

	PLUS, MINUS, TIMES, DIVIDE,
	INCREMENT, DECREMENT,
	AND, OR, NOT,
	BIT_AND, BIT_OR, BIT_XOR,

	LPAREN, RPAREN,
	LBRACKET, RBRACKET,
	LBRACE, RBRACE,

	COLON, SEMICOLON,

	END,
	INVALID
} TokenType;

struct Token_s {
	TokenType type;
	char *lexeme;
};

TokenType char_token(char c) {
	switch (c) {
		case '=': return ASSIGN;

		case '+': return PLUS;
		case '-': return MINUS;
		case '*': return TIMES;
		case '/': return DIVIDE;

		case '<': return LESS_THAN;
		case '>': return GREATER_THAN;
		case '!': return NOT;
		case '&': return BIT_AND;
		case '|': return BIT_OR;
		case '^': return BIT_XOR;

		case '(': return LPAREN;
		case ')': return RPAREN;
		case '[': return LBRACKET;
		case ']': return RBRACKET;
		case '{': return LBRACE;
		case '}': return RBRACE;

		case ':': return COLON;
		case ';': return SEMICOLON;
		case '\0': return END;
		default: return INVALID;
	}
}

TokenType multichar_token(char *s) {
	if (strncmp(s, "==", 2) == 0) return EQUALS;
	if (strncmp(s, "!=", 2) == 0) return NOT_EQUAL;
	if (strncmp(s, "<=", 2) == 0) return LESS_EQUAL;
	if (strncmp(s, ">=", 2) == 0) return GREATER_EQUAL;
	if (strncmp(s, "++", 2) == 0) return INCREMENT;
	if (strncmp(s, "--", 2) == 0) return DECREMENT;
	if (strncmp(s, "&&", 2) == 0) return AND;
	if (strncmp(s, "||", 2) == 0) return OR;
	return INVALID;
}

Token new_token(char *lexeme) {
	Token t = malloc(sizeof(struct Token_s));

	if (isdigit(*lexeme)) t->type = NUMBER;

	else if (strcmp(lexeme, "int") == 0) t->type = INT;
	else if (strcmp(lexeme, "long") == 0) t->type = LONG;
	else if (strcmp(lexeme, "return") == 0) t->type = RETURN;

	else if (isalpha(*lexeme) || *lexeme == '_') t->type = IDENT;

	else if (strlen(lexeme) > 1) t->type = multichar_token(lexeme);
	else t->type = char_token(*lexeme);

	t->lexeme = lexeme;
	return t;
}

void token_free(Token t) {
	free(t->lexeme);
	free(t);
}

void token_print(Token t) {
    const char *name;
    switch (t->type) {
        case IDENT:          name = "IDENT"; break;
        case NUMBER:         name = "NUMBER"; break;

        case INT:            name = "INT"; break;
        case LONG:           name = "LONG"; break;
        case RETURN:         name = "RETURN"; break;

        case ASSIGN:         name = "ASSIGN"; break;
        case EQUALS:         name = "EQUALS"; break;
        case NOT_EQUAL:      name = "NOT_EQUAL"; break;
        case LESS_THAN:      name = "LESS_THAN"; break;
        case GREATER_THAN:   name = "GREATER_THAN"; break;
        case LESS_EQUAL:     name = "LESS_EQUAL"; break;
        case GREATER_EQUAL:  name = "GREATER_EQUAL"; break;

        case PLUS:           name = "PLUS"; break;
        case MINUS:          name = "MINUS"; break;
        case TIMES:          name = "TIMES"; break;
        case DIVIDE:         name = "DIVIDE"; break;
        case INCREMENT:      name = "INCREMENT"; break;
        case DECREMENT:      name = "DECREMENT"; break;
        case AND:            name = "AND"; break;
        case OR:             name = "OR"; break;
        case NOT:            name = "NOT"; break;
        case BIT_AND:        name = "BIT_AND"; break;
        case BIT_OR:         name = "BIT_OR"; break;
        case BIT_XOR:        name = "BIT_XOR"; break;

        case LPAREN:         name = "LPAREN"; break;
        case RPAREN:         name = "RPAREN"; break;
        case LBRACKET:       name = "LBRACKET"; break;
        case RBRACKET:       name = "RBRACKET"; break;
        case LBRACE:         name = "LBRACE"; break;
        case RBRACE:         name = "RBRACE"; break;

        case COLON:          name = "COLON"; break;
        case SEMICOLON:      name = "SEMICOLON"; break;

        case END:            name = "END_OF_FILE"; break;
        case INVALID:        name = "INVALID"; break;

        default:             name = "UNKNOWN"; break;
    }

    int width = 13;
    int pad = width - strlen(name);
    for (int i = 0; i < pad; i++) putchar(' ');

    printf("%s:  %s\n", name, t->lexeme);
}
