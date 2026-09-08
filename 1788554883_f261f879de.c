#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

#define BUFFER_SIZE 100

typedef struct {
    int data[BUFFER_SIZE];
    int count;
    int (*append)(struct Buffer*, int);
    int (*get_count)(struct Buffer*);
} Buffer;

int append(Buffer *b, int value) {
    if (b->count < BUFFER_SIZE) {
        b->data[b->count++] = value;
        return 0;
    }
    return -1;
}

int get_count(Buffer *b) {
    return b->count;
}

Buffer* get_buffer() {
    static Buffer b = {{0}, 0, append, get_count};
    return &b;
}

int main() {
    srand(time(0));
    Buffer *buffer = get_buffer();

    for (int i = 0; i < 15; i++) {
        int value = rand() % 100;
        if (append(buffer, value) == 0) {
            printf("Appended %d\n", value);
        } else {
            printf("Buffer full, cannot append %d\n", value);
        }
    }

    printf("Total appended: %d\n", get_count(buffer));

    return 0;
}