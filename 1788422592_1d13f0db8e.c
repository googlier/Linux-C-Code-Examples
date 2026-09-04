#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory_method(int type) {
    if (type == 0)
        return malloc(sizeof(int));
    else if (type == 1)
        return malloc(sizeof(char));
    return NULL;
}

void* prototype_method(void* prototype, int type) {
    void* new_obj = factory_method(type);
    if (type == 0) {
        *(int*)new_obj = *(int*)prototype;
    } else if (type == 1) {
        *(char*)new_obj = *(char*)prototype;
    }
    return new_obj;
}

void* singleton_method(void) {
    static void* instance = NULL;
    if (instance == NULL)
        instance = malloc(sizeof(int));
    return instance;
}

int main() {
    srand(time(NULL));
    int type = rand() % 3;
    void* prototype = factory_method(type);
    if (type == 0) {
        *(int*)prototype = rand() % 100;
    } else if (type == 1) {
        *(char*)prototype = 'a' + rand() % 26;
    }

    for (int i = 0; i < 5; i++) {
        void* obj = prototype_method(prototype, type);
        if (type == 0)
            printf("Random int: %d\n", *(int*)obj);
        else if (type == 1)
            printf("Random char: %c\n", *(char*)obj);
        free(obj);
    }

    void* singleton = singleton_method();
    printf("Singleton instance: %p\n", singleton);
    free(singleton);

    free(prototype);
    return 0;
}