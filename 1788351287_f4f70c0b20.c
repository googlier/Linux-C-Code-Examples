#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

#define BUFFER_SIZE 1024

typedef struct {
    char buffer[BUFFER_SIZE];
} Buffer;

Buffer* get_buffer() {
    static Buffer* instance = NULL;
    if (instance == NULL) {
        instance = (Buffer*)malloc(sizeof(Buffer));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        memset(instance->buffer, 0, BUFFER_SIZE);
    }
    return instance;
}

void write_to_buffer(const char* data) {
    Buffer* buffer = get_buffer();
    int len = strlen(data);
    if (len >= BUFFER_SIZE) {
        printf("Data too large for buffer\n");
        return;
    }
    strcat(buffer->buffer, data);
}

void read_from_buffer() {
    Buffer* buffer = get_buffer();
    printf("Buffer contents: %s\n", buffer->buffer);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        int data_size = rand() % (BUFFER_SIZE - 1);
        char* data = (char*)malloc(data_size + 1);
        for (int j = 0; j < data_size; j++) {
            data[j] = 'a' + rand() % 26;
        }
        data[data_size] = '\0';
        write_to_buffer(data);
        free(data);
    }
    read_from_buffer();
    return 0;
}