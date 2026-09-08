#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char *data;
    int size;
    int capacity;
} Buffer;

Buffer* create_buffer(int initial_capacity) {
    Buffer *buf = (Buffer*)malloc(sizeof(Buffer));
    buf->data = (char*)malloc(initial_capacity * sizeof(char));
    buf->size = 0;
    buf->capacity = initial_capacity;
    return buf;
}

void resize_buffer(Buffer *buf, int new_capacity) {
    buf->data = (char*)realloc(buf->data, new_capacity * sizeof(char));
    buf->capacity = new_capacity;
}

void append_buffer(Buffer *buf, char *str) {
    int len = strlen(str);
    if (buf->size + len > buf->capacity) {
        resize_buffer(buf, buf->capacity * 2);
    }
    strcpy(buf->data + buf->size, str);
    buf->size += len;
}

void free_buffer(Buffer *buf) {
    free(buf->data);
    free(buf);
}

Buffer* process_input(Buffer *input) {
    Buffer *output = create_buffer(1);
    char *token = strtok(input->data, " ");
    while (token != NULL) {
        append_buffer(output, token);
        append_buffer(output, "\n");
        token = strtok(NULL, " ");
    }
    return output;
}

int main() {
    srand(time(0));
    int length = rand() % MAX_LENGTH + 1;
    char input[length];
    for (int i = 0; i < length; i++) {
        input[i] = 'a' + rand() % 26;
    }
    input[length] = '\0';

    Buffer *input_buffer = create_buffer(length + 1);
    input_buffer->data = input;
    input_buffer->size = length;
    input_buffer->capacity = length + 1;

    Buffer *output_buffer = process_input(input_buffer);

    printf("Input:\n%s", input_buffer->data);
    printf("Output:\n%s", output_buffer->data);

    free_buffer(input_buffer);
    free_buffer(output_buffer);

    return 0;
}