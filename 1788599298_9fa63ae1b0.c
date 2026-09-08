#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 20

typedef struct {
    char *data;
} StringContainer;

StringContainer* createStringContainer(const char *initData) {
    StringContainer *container = (StringContainer*)malloc(sizeof(StringContainer));
    container->data = strdup(initData);
    return container;
}

void destroyStringContainer(StringContainer *container) {
    free(container->data);
    free(container);
}

void printStringContainer(StringContainer *container) {
    printf("%s\n", container->data);
}

typedef struct {
    void (*create)(const char *);
    void (*destroy)(StringContainer *);
    void (*print)(StringContainer *);
} StringInterface;

StringInterface stringInterface = {
    .create = createStringContainer,
    .destroy = destroyStringContainer,
    .print = printStringContainer
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    StringContainer *container = NULL;

    if (choice == 0) {
        container = stringInterface.create("Hello, World!");
    } else {
        container = stringInterface.create("Programming is fun!");
    }

    stringInterface.print(container);
    stringInterface.destroy(container);

    return 0;
}