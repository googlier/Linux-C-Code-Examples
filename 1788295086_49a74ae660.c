#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance[MAX_INSTANCES];
    int index = value % MAX_INSTANCES;

    if (instance[index].instance_count == 0) {
        instance[index].data = value;
        instance[index].instance_count = 1;
    } else {
        instance[index].data += value;
        instance[index].instance_count++;
    }

    return &instance[index];
}

int main() {
    srand(time(0));

    Singleton* s1 = getInstance(rand());
    Singleton* s2 = getInstance(rand());
    Singleton* s3 = getInstance(rand());

    printf("s1 data: %d, s1 instances: %d\n", s1->data, s1->instance_count);
    printf("s2 data: %d, s2 instances: %d\n", s2->data, s2->instance_count);
    printf("s3 data: %d, s3 instances: %d\n", s3->data, s3->instance_count);

    return 0;
}