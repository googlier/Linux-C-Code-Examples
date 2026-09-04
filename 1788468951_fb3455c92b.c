#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

void* CreateBox(int value) {
    Box* box = (Box*)malloc(sizeof(Box));
    box->value = value;
    return box;
}

void DestroyBox(void* box) {
    free(box);
}

void* CloneBox(void* box) {
    Box* original = (Box*)box;
    Box* copy = (Box*)malloc(sizeof(Box));
    copy->value = original->value;
    return copy;
}

void* AddBox(void* box1, void* box2) {
    Box* b1 = (Box*)box1;
    Box* b2 = (Box*)box2;
    Box* result = (Box*)malloc(sizeof(Box));
    result->value = b1->value + b2->value;
    return result;
}

int main() {
    srand(time(NULL));

    int value1 = rand() % 100;
    int value2 = rand() % 100;

    void* box1 = CreateBox(value1);
    void* box2 = CreateBox(value2);

    void* box3 = AddBox(box1, box2);
    void* box4 = CloneBox(box1);

    printf("Box1: %d\n", ((Box*)box1)->value);
    printf("Box2: %d\n", ((Box*)box2)->value);
    printf("Box3 (sum): %d\n", ((Box*)box3)->value);
    printf("Box4 (clone): %d\n", ((Box*)box4)->value);

    DestroyBox(box1);
    DestroyBox(box2);
    DestroyBox(box3);
    DestroyBox(box4);

    return 0;
}