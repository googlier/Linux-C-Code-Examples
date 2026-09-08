#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Box;

Box* createBox(int value) {
    Box* box = (Box*)malloc(sizeof(Box));
    box->value = value;
    return box;
}

void printBox(Box* box) {
    if (box) {
        printf("Box contains: %d\n", box->value);
    } else {
        printf("Box is empty\n");
    }
}

void destroyBox(Box* box) {
    if (box) {
        free(box);
    }
}

int main() {
    srand(time(NULL));
    int num = rand() % MAX_NUM;
    Box* myBox = createBox(num);
    printBox(myBox);
    destroyBox(myBox);
    return 0;
}