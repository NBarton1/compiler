#pragma once

typedef struct Token_s *Token;

Token new_token(char *lexeme);
void token_print(Token t);
void token_free(Token t);
