#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* Factory(const char* type, ...) {
    if (type == NULL) return NULL;
    if (strcmp(type, "INT") == 0) {
        int* ptr = (int*)malloc(sizeof(int));
        *ptr = rand() % 100;
        return (void*)ptr;
    }
    return NULL;
}

void* Singleton(const char* key, ...) {
    static void* instance = NULL;
    if (instance != NULL) return instance;
    instance = Factory(key);
    return instance;
}

void Observer(const char* message) {
    printf("Observer: %s\n", message);
}

void* ObserverFactory(const char* key, ...) {
    if (strcmp(key, "LOG") == 0) {
        return (void*)Observer;
    }
    return NULL;
}

void* ObserverSingleton(const char* key, ...) {
    static void* instance = NULL;
    if (instance != NULL) return instance;
    instance = ObserverFactory(key);
    return instance;
}

int main() {
    srand(time(NULL));
    
    int* randomInt = (int*)Singleton("INT");
    printf("Random Int: %d\n", *randomInt);
    
    void (*logObserver)(const char*) = (void (*)(const char*))ObserverSingleton("LOG");
    logObserver("Event Logged");

    return 0;
}