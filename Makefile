CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude

SRC = src/main.c src/lexer.c src/token.c src/queue.c src/file.c
OBJDIR = obj
OBJ = $(SRC:src/%.c=$(OBJDIR)/%.o)

TARGET = compiler

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

$(OBJDIR)/%.o: src/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

clean:
	rm -rf $(OBJDIR) $(TARGET)
