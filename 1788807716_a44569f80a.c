#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char *data;
    int length;
} Buffer;

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

Buffer* create_buffer(int length) {
    Buffer* buf = allocate_memory(sizeof(Buffer));
    buf->data = allocate_memory(length + 1);
    buf->length = length;
    return buf;
}

void free_buffer(Buffer* buf) {
    free(buf->data);
    free(buf);
}

void copy_string(Buffer* buf, const char* str) {
    strncpy(buf->data, str, buf->length);
    buf->data[buf->length] = '\0';
}

void print_buffer(Buffer* buf) {
    printf("Buffer data: %s\n", buf->data);
}

int main() {
    Buffer* buffer = create_buffer(MAX_LEN);
    copy_string(buffer, "Hello, World!");
    print_buffer(buffer);
    free_buffer(buffer);
    return 0;
}