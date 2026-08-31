```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory pattern
typedef struct {
    void (*create)(void);
} Shape;

void createCircle(void) {
    printf("Circle created\n");
}

void createRectangle(void) {
    printf("Rectangle created\n");
}

Shape shapes[] = {
    {createCircle},
    {createRectangle}
};

int main(void) {
    srand(time(NULL));
    int choice = rand() % 2;
    shapes[choice].create();
    return 0;
}
```