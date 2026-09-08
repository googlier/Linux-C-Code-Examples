#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Factory(void* param) {
    int type = *(int*)param;
    if (type == 1) {
        printf("Creating a Singleton object\n");
        static int instance = 0;
        return &instance;
    } else if (type == 2) {
        printf("Creating a Factory object\n");
        static int count = 0;
        return &count;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1;
    void* obj = Factory((void*)&type);
    printf("Object created of type %d\n", type);
    return 0;
}