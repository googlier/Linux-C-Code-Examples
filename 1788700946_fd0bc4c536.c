#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* factory_method(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else if (type == 2) {
        return malloc(sizeof(float));
    } else {
        return NULL;
    }
}

void* prototype_method(void* prototype, size_t size) {
    void* clone = malloc(size);
    if (clone) {
        memcpy(clone, prototype, size);
    }
    return clone;
}

void* decorator_method(void* original, void (*func)(void*)) {
    void* decorated = malloc(sizeof(void*) + sizeof(void (*)()));
    if (decorated) {
        *(void**)(decorated) = original;
        *(void*(*)())(decorated + sizeof(void*)) = func;
    }
    return decorated;
}

void execute(void* func_ptr) {
    void (*func)() = *(void*(*)())func_ptr;
    func();
}

void init_random_array(int* arr, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void print_array(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int* array = (int*)factory_method(1);
    init_random_array(array, ARRAY_SIZE);
    printf("Original Array: ");
    print_array(array, ARRAY_SIZE);

    int* cloned_array = (int*)prototype_method(array, sizeof(int) * ARRAY_SIZE);
    printf("Cloned Array: ");
    print_array(cloned_array, ARRAY_SIZE);

    void* decorated_array = decorator_method(array, execute);
    execute(decorated_array);

    free(array);
    free(cloned_array);
    free(decorated_array);

    return 0;
}