#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 10

void* FactoryMethod(const char* type) {
    if (strcmp(type, "Array") == 0) {
        return malloc(SIZE * sizeof(int));
    } else if (strcmp(type, "List") == 0) {
        return malloc(SIZE * sizeof(char*));
    }
    return NULL;
}

void* SingletonInstance;
void* SingletonFactory(const char* type) {
    if (SingletonInstance == NULL) {
        SingletonInstance = FactoryMethod(type);
    }
    return SingletonInstance;
}

void* AbstractProduct;
typedef void (*ProductMethod)(void*);
typedef struct {
    ProductMethod method;
} AbstractFactory;

void ConcreteProduct(void* product) {
    if (strcmp((char*)product, "Array") == 0) {
        int* arr = (int*)product;
        for (int i = 0; i < SIZE; i++) {
            arr[i] = rand() % 100;
        }
    } else if (strcmp((char*)product, "List") == 0) {
        char** list = (char**)product;
        for (int i = 0; i < SIZE; i++) {
            list[i] = malloc(20 * sizeof(char));
            sprintf(list[i], "Item %d", i);
        }
    }
}

AbstractFactory* ConcreteFactory(const char* type) {
    AbstractFactory* factory = malloc(sizeof(AbstractFactory));
    factory->method = ConcreteProduct;
    factory->method((void*)type);
    return factory;
}

int main() {
    srand(time(NULL));
    char type[10];
    printf("Enter 'Array' or 'List': ");
    scanf("%s", type);

    AbstractFactory* factory = ConcreteFactory(type);
    void* product = SingletonFactory(type);

    if (strcmp(type, "Array") == 0) {
        int* arr = (int*)product;
        for (int i = 0; i < SIZE; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");
    } else if (strcmp(type, "List") == 0) {
        char** list = (char**)product;
        for (int i = 0; i < SIZE; i++) {
            printf("%s\n", list[i]);
            free(list[i]);
        }
        free(product);
    }

    free(factory);
    return 0;
}