#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* Factory(void* arg) {
    int* num = (int*)malloc(sizeof(int));
    *num = rand() % MAX_NUM + 1;
    return (void*)num;
}

int main() {
    srand(time(NULL));
    void* result = Factory(NULL);
    int num = *(int*)result;
    printf("Random number: %d\n", num);
    free(result);
    return 0;
}