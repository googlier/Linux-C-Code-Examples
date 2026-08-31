```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static int* data[MAX_INSTANCES];

int* getInstance(int value) {
    if (instance_count < MAX_INSTANCES) {
        data[instance_count++] = malloc(sizeof(int));
        *data[instance_count - 1] = value;
        return data[instance_count - 1];
    } else {
        return NULL;
    }
}

void freeInstance() {
    if (instance_count > 0) {
        free(data[--instance_count]);
    }
}

int main() {
    srand(time(0));
    int random_value = rand() % 100;

    int* instance = getInstance(random_value);
    if (instance) {
        printf("Singleton instance created with value: %d\n", *instance);
    } else {
        printf("Cannot create more instances\n");
    }

    freeInstance();
    printf("Instance freed\n");

    return 0;
}
```