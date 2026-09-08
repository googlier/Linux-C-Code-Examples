#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char* data;
    size_t size;
} Buffer;

Buffer* create_buffer(size_t size) {
    Buffer* buffer = (Buffer*)malloc(sizeof(Buffer));
    buffer->data = (char*)malloc(size);
    buffer->size = size;
    return buffer;
}

void destroy_buffer(Buffer* buffer) {
    free(buffer->data);
    free(buffer);
}

void append_to_buffer(Buffer* buffer, const char* str) {
    size_t len = strlen(str);
    if (buffer->size - buffer->size < len) {
        buffer->data = (char*)realloc(buffer->data, buffer->size + len);
        buffer->size += len;
    }
    strcpy(buffer->data + buffer->size, str);
    buffer->size += len;
}

void print_buffer(Buffer* buffer) {
    printf("%s\n", buffer->data);
}

int main() {
    Buffer* buffer = create_buffer(10);
    append_to_buffer(buffer, "Hello");
    append_to_buffer(buffer, ", ");
    append_to_buffer(buffer, "World!");
    print_buffer(buffer);
    destroy_buffer(buffer);
    return 0;
}