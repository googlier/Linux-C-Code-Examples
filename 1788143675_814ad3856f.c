```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* sharedData = NULL;

int* getInstance() {
    if (sharedData == NULL) {
        sharedData = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedData[i] = rand() % 100;
        }
    }
    return sharedData;
}

// Factory Design Pattern
typedef struct {
    void (*useData)(int*);
} DataUser;

void printData(int* data) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");
}

DataUser getUser() {
    DataUser user = {printData};
    return user;
}

int main() {
    srand(time(NULL));
    int* data = getInstance();
    DataUser user = getUser();
    user.useData(data);
    free(data);
    return 0;
}
```