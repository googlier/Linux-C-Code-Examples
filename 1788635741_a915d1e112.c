#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static FILE* instance = NULL;

FILE* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance = fopen("log.txt", "a");
        instance_count++;
    }
    return instance;
}

void releaseInstance() {
    if (instance != NULL) {
        fclose(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Singleton Pattern End

int main() {
    srand(time(NULL));

    FILE* file = getInstance();
    if (file == NULL) {
        printf("Failed to get instance\n");
        return 1;
    }

    int num = rand() % 100;
    fprintf(file, "Random number: %d\n", num);

    releaseInstance();
    return 0;
}