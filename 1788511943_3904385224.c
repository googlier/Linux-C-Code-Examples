#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
    void (*print)(int);
} Element;

void printInt(int value) {
    printf("%d\n", value);
}

Element* createElement(int value) {
    Element* el = (Element*)malloc(sizeof(Element));
    el->value = value;
    el->print = printInt;
    return el;
}

void freeElement(Element* el) {
    free(el);
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Element* element = createElement(value);
    element->print(element->value);
    freeElement(element);
    return 0;
}