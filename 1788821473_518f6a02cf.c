#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;
static int* shared_data = NULL;

int* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        if (shared_data == NULL) {
            shared_data = (int*)malloc(sizeof(int));
            *shared_data = rand() % 100;
            instance_count++;
        }
    }
    return shared_data;
}

int main() {
    srand(time(NULL));

    int* instance1 = getInstance();
    int* instance2 = getInstance();

    printf("Instance 1 Data: %d\n", *instance1);
    printf("Instance 2 Data: %d\n", *instance2);

    if (instance1 == instance2) {
        printf("Both instances point to the same memory location\n");
    } else {
        printf("Instances point to different memory locations\n");
    }

    free(shared_data);

    return 0;
}