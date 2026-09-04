#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton(void* instance) {
    static void* instance_ptr = NULL;
    if (instance_ptr == NULL) {
        instance_ptr = instance;
    }
    return instance_ptr;
}

int* getInstance() {
    static int value = 0;
    value++;
    return &value;
}

int main() {
    srand(time(NULL));
    int* instance = getInstance();
    void* singletonInstance = Singleton(instance);

    if (instance == singletonInstance) {
        printf("Singleton instance returned correctly\n");
    } else {
        printf("Singleton instance returned incorrectly\n");
    }

    int* anotherInstance = getInstance();
    if (instance == anotherInstance) {
        printf("Same instance returned as singleton\n");
    } else {
        printf("Different instance returned\n");
    }

    printf("Instance value: %d\n", *instance);

    return 0;
}