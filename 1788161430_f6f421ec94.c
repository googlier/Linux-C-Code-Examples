#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char *data;
} DataHolder;

typedef struct {
    DataHolder *holder;
} Decorator;

Decorator* createDecorator(DataHolder *holder) {
    Decorator *dec = (Decorator*)malloc(sizeof(Decorator));
    dec->holder = holder;
    return dec;
}

void displayDecorator(Decorator *dec) {
    printf("Decorator data: %s\n", dec->holder->data);
}

int main() {
    srand(time(0));

    DataHolder holder;
    holder.data = (char*)malloc(MAX_STR_LEN * sizeof(char));
    snprintf(holder.data, MAX_STR_LEN, "Hello, World!");

    Decorator *decorator = createDecorator(&holder);
    displayDecorator(decorator);

    free(holder.data);
    free(decorator);

    return 0;
}