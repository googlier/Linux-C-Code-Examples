#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Data;

typedef struct {
    Data *data;
    int size;
} Bag;

typedef struct {
    void (*add)(Bag *, Data);
    void (*remove)(Bag *, int);
    void (*print)(Bag *);
} BagInterface;

void add(Bag *bag, Data data) {
    bag->data = realloc(bag->data, (bag->size + 1) * sizeof(Data));
    bag->data[bag->size++] = data;
}

void remove(Bag *bag, int index) {
    if (index >= 0 && index < bag->size) {
        for (int i = index; i < bag->size - 1; i++) {
            bag->data[i] = bag->data[i + 1];
        }
        bag->data = realloc(bag->data, (bag->size - 1) * sizeof(Data));
        bag->size--;
    }
}

void print(Bag *bag) {
    for (int i = 0; i < bag->size; i++) {
        printf("%d ", bag->data[i].value);
    }
    printf("\n");
}

int main() {
    Bag bag = { .data = NULL, .size = 0 };
    BagInterface *bagInterface = (BagInterface *)malloc(sizeof(BagInterface));
    bagInterface->add = add;
    bagInterface->remove = remove;
    bagInterface->print = print;

    Data data1 = { .value = 10 };
    Data data2 = { .value = 20 };
    Data data3 = { .value = 30 };

    bagInterface->add(&bag, data1);
    bagInterface->add(&bag, data2);
    bagInterface->add(&bag, data3);

    bagInterface->print(&bag);

    bagInterface->remove(&bag, 1);

    bagInterface->print(&bag);

    free(bagInterface);
    free(bag.data);

    return 0;
}