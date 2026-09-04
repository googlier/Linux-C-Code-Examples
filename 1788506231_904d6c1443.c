#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    int size;
} Buffer;

Buffer* create_buffer(int size) {
    Buffer *buf = (Buffer*)malloc(sizeof(Buffer));
    buf->data = (char*)malloc(size);
    buf->size = size;
    return buf;
}

void destroy_buffer(Buffer *buf) {
    free(buf->data);
    free(buf);
}

Buffer* clone_buffer(Buffer *src) {
    Buffer *dest = create_buffer(src->size);
    memcpy(dest->data, src->data, src->size);
    return dest;
}

int compare_buffers(Buffer *buf1, Buffer *buf2) {
    return strcmp(buf1->data, buf2->data);
}

int main() {
    Buffer *buf1 = create_buffer(10);
    strcpy(buf1->data, "Hello");

    Buffer *buf2 = clone_buffer(buf1);

    int result = compare_buffers(buf1, buf2);

    if (result == 0) {
        printf("Buffers are equal\n");
    } else {
        printf("Buffers are not equal\n");
    }

    destroy_buffer(buf1);
    destroy_buffer(buf2);

    return 0;
}