#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

static Singleton* instances[MAX_INSTANCES] = { NULL };
static int instance_count = 0;

Singleton* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instances[instance_count] = (Singleton*)malloc(sizeof(Singleton));
        instances[instance_count]->data = rand() % 100;
        instance_count++;
        return instances[instance_count - 1];
    } else {
        printf("Max instances reached\n");
        return NULL;
    }
}

void freeInstance() {
    for (int i = 0; i < instance_count; i++) {
        free(instances[i]);
    }
    instance_count = 0;
}

int main() {
    srand(time(NULL));

    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();
    Singleton* s3 = getInstance();

    if (s1 && s2 && s3) {
        printf("s1 data: %d\n", s1->data);
        printf("s2 data: %d\n", s2->data);
        printf("s3 data: %d\n", s3->data);
    }

    freeInstance();

    return 0;
}