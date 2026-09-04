#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX 100

typedef struct {
    int data[MAX];
    int count;
} Buffer;

Buffer* getInstance() {
    static Buffer *instance = NULL;
    if (instance == NULL) {
        instance = (Buffer*)malloc(sizeof(Buffer));
        instance->count = 0;
    }
    return instance;
}

void addData(int value) {
    Buffer* instance = getInstance();
    if (instance->count < MAX) {
        instance->data[instance->count++] = value;
    }
}

void displayData() {
    Buffer* instance = getInstance();
    printf("Buffer Data: ");
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        addData(rand() % 100);
    }
    displayData();
    return 0;
}