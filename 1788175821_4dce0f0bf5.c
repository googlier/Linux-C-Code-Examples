#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

typedef struct {
    int value;
    int (*accept)(int, void*);
} Element;

typedef struct {
    int element;
    void (*action)(int);
} Visitor;

int visitor_action(int value, void* visitor) {
    Visitor* v = (Visitor*)visitor;
    v->action(v->element);
    return 0;
}

void apply_visitor(Element* element, Visitor* visitor) {
    element->accept(element->value, visitor);
}

void print_element(int value) {
    printf("Element value: %d\n", value);
}

int main() {
    srand(time(0));

    Element element = {generate_random_number(1, 100), visitor_action};
    Visitor visitor = {element.value, print_element};

    apply_visitor(&element, &visitor);

    return 0;
}