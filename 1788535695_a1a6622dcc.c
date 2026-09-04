#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char *data;
    int size;
} Buffer;

Buffer* create_buffer(int size) {
    Buffer *buf = (Buffer *)malloc(sizeof(Buffer));
    buf->data = (char *)malloc(size * sizeof(char));
    buf->size = size;
    return buf;
}

void free_buffer(Buffer *buf) {
    free(buf->data);
    free(buf);
}

void append(Buffer *buf, char *str) {
    int len = strlen(str);
    if (buf->size < buf->size + len + 1) {
        buf->data = (char *)realloc(buf->data, (buf->size + len + 1) * sizeof(char));
        buf->size = buf->size + len + 1;
    }
    strcat(buf->data, str);
}

void prepend(Buffer *buf, char *str) {
    int len = strlen(str);
    if (buf->size < buf->size + len + 1) {
        buf->data = (char *)realloc(buf->data, (buf->size + len + 1) * sizeof(char));
        buf->size = buf->size + len + 1;
    }
    memmove(buf->data + len, buf->data, buf->size);
    memcpy(buf->data, str, len);
}

int main() {
    Buffer *buf = create_buffer(10);
    append(buf, "Hello");
    prepend(buf, " World");
    printf("%s\n", buf->data);
    free_buffer(buf);
    return 0;
}