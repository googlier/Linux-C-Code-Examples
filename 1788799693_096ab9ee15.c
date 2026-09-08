#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static int instance = 0;
int* getInstance() {
    if (instance == 0) {
        instance = 1;
        int *num = (int *)malloc(sizeof(int));
        *num = rand() % 100;
        return num;
    } else {
        return (int *)malloc(sizeof(int));
    }
}

int main() {
    srand(time(NULL));
    int *num = getInstance();
    printf("Random number: %d\n", *num);
    free(num);
    return 0;
}