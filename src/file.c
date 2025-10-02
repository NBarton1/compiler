#include "../include/file.h"

#include <stdio.h>
#include <stdlib.h>

char *read_file(char *filename) {
	FILE *file = fopen(filename, "rb");
	if (!file) {
		perror("Failed to open file");
		return NULL;
	}

	fseek(file, 0, SEEK_END);
	size_t fileSize = ftell(file);
	rewind(file);
	char *buffer = malloc(fileSize + 1);
	if (!buffer) {
		perror("Memory allocation failed");
		fclose(file);
		return NULL;
	}

	size_t bytesRead = fread(buffer, 1, fileSize, file);
	if (bytesRead != fileSize) {
		perror("Failed to read the complete file");
		free(buffer);
		fclose(file);
		return NULL;
	}

	buffer[fileSize] = '\0';
	fclose(file);
	return buffer;
}
