#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* Singleton(void* (*create_instance)(void), void* (*get_instance)(void)) {
    static void* instance = NULL;
    if (!instance) {
        instance = create_instance();
    }
    return get_instance(instance);
}

void* SingletonCreate(void) {
    int* data = (int*)malloc(sizeof(int));
    *data = rand() % MAX_NUM;
    return data;
}

void* SingletonGetInstance(void* instance) {
    return instance;
}

void DisplayValue(void* instance) {
    int* data = (int*)instance;
    printf("Value: %d\n", *data);
}

int main() {
    srand(time(0));
    void* singleton_instance = Singleton(SingletonCreate, SingletonGetInstance);
    DisplayValue(singleton_instance);
    return 0;
}