#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    struct Singleton *next;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCE] = {NULL};
    int index = rand() % MAX_INSTANCE;
    if (instance[index] == NULL) {
        instance[index] = (Singleton*)malloc(sizeof(Singleton));
        instance[index]->data = 0;
        instance[index]->next = NULL;
        instance[index]->instance_count = 1;
    } else {
        instance[index]->instance_count++;
    }
    return instance[index];
}

int getData() {
    Singleton* s = getInstance();
    return s->data;
}

void setData(int value) {
    Singleton* s = getInstance();
    s->data = value;
}

void deleteInstance() {
    Singleton* s = getInstance();
    if (s->instance_count == 1) {
        free(s);
        s = NULL;
    } else {
        s->instance_count--;
    }
}

int main() {
    srand(time(NULL));
    setData(42);
    printf("Data: %d\n", getData());
    deleteInstance();
    return 0;
}