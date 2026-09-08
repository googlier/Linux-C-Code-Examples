#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* (*factory(int type))() {
    if (type == 1) {
        return (void*)malloc;
    } else if (type == 2) {
        return (void*)calloc;
    } else if (type == 3) {
        return (void*)realloc;
    } else {
        return (void*)free;
    }
}

int main() {
    srand(time(0));
    int type = rand() % 4 + 1;
    void* (*func)(...) = factory(type);

    if (type == 1) {
        int* ptr = (int*)func(10, sizeof(int));
        for (int i = 0; i < 10; i++) {
            ptr[i] = i + 1;
        }
        for (int i = 0; i < 10; i++) {
            printf("%d ", ptr[i]);
        }
        func(ptr, 0);
    } else if (type == 2) {
        int* ptr = (int*)func(5, sizeof(int));
        for (int i = 0; i < 5; i++) {
            ptr[i] = i * 2;
        }
        for (int i = 0; i < 5; i++) {
            printf("%d ", ptr[i]);
        }
        func(ptr, 0);
    } else if (type == 3) {
        int* ptr = (int*)func(3, sizeof(int));
        for (int i = 0; i < 3; i++) {
            ptr[i] = i * 3;
        }
        int* new_ptr = (int*)func(ptr, 6, sizeof(int));
        for (int i = 3; i < 6; i++) {
            new_ptr[i] = i * 4;
        }
        for (int i = 0; i < 6; i++) {
            printf("%d ", new_ptr[i]);
        }
        func(new_ptr, 0);
    } else {
        int* ptr = (int*)malloc(2, sizeof(int));
        ptr[0] = 100;
        ptr[1] = 200;
        func(ptr, 0);
    }

    return 0;
}