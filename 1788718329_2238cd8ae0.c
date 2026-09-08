#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

void* FactoryMethod(int type) {
    if (type == 1) {
        return malloc(sizeof(Box));
    } else if (type == 2) {
        return malloc(sizeof(Box));
    }
    return NULL;
}

void Initialize(void* object, int value) {
    ((Box*)object)->value = value;
}

void Display(void* object) {
    printf("Value: %d\n", ((Box*)object)->value);
}

int main() {
    srand(time(NULL));
    int type = rand() % 2 + 1;
    void* box = FactoryMethod(type);
    if (box != NULL) {
        Initialize(box, rand() % 100);
        Display(box);
        free(box);
    }
    return 0;
}