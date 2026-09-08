#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_BUFFER_SIZE 1024

typedef struct {
    char buffer[MAX_BUFFER_SIZE];
    int used;
} SingletonBuffer;

SingletonBuffer* getSingletonBuffer() {
    static SingletonBuffer instance;
    return &instance;
}

// Function to simulate reading from a file
void readFile(const char* filename, SingletonBuffer* buffer) {
    FILE* file = fopen(filename, "r");
    if (file) {
        buffer->used = fread(buffer->buffer, 1, MAX_BUFFER_SIZE, file);
        fclose(file);
    } else {
        buffer->used = 0;
    }
}

// Function to simulate writing to a file
void writeFile(const char* filename, const SingletonBuffer* buffer) {
    FILE* file = fopen(filename, "w");
    if (file) {
        fwrite(buffer->buffer, 1, buffer->used, file);
        fclose(file);
    }
}

int main() {
    srand(time(NULL));
    int fileNumber = rand() % 10 + 1;
    char filename[20];
    snprintf(filename, sizeof(filename), "file%d.txt", fileNumber);

    SingletonBuffer* buffer = getSingletonBuffer();
    readFile(filename, buffer);
    printf("Read %d bytes from %s\n", buffer->used, filename);

    buffer->buffer[0] = 'X'; // Modify buffer
    writeFile(filename, buffer);
    printf("Written 'X' to %s\n", filename);

    return 0;
}