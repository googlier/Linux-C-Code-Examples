#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char str[MAX_STR_LEN];
} StringContainer;

void* CopyStrategy(void* source, void* destination) {
    StringContainer* src = (StringContainer*)source;
    StringContainer* dest = (StringContainer*)destination;
    strcpy(dest->str, src->str);
    return destination;
}

void* MoveStrategy(void* source, void* destination) {
    StringContainer* src = (StringContainer*)source;
    StringContainer* dest = (StringContainer*)destination;
    strcpy(dest->str, src->str);
    src->str[0] = '\0';
    return destination;
}

void* (*strategy)(void*, void*);

int main() {
    srand(time(NULL));

    StringContainer source, destination;
    strcpy(source.str, "Hello, World!");

    if (rand() % 2 == 0) {
        strategy = CopyStrategy;
    } else {
        strategy = MoveStrategy;
    }

    strategy(&source, &destination);

    printf("Source: %s\n", source.str);
    printf("Destination: %s\n", destination.str);

    return 0;
}