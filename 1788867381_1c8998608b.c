#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 10

void* Singleton(void* (*constructor)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = constructor();
    }
    return instance;
}

void* create_logger() {
    void* logger = malloc(SIZE * sizeof(char));
    strcpy((char*)logger, "Logger instance created\n");
    return logger;
}

int main() {
    void* logger1 = Singleton(create_logger);
    void* logger2 = Singleton(create_logger);

    printf("%s", (char*)logger1);
    printf("%s", (char*)logger2);

    return 0;
}