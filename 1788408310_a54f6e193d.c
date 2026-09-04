#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

void swap(Point *a, Point *b) {
    Point temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Point arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].x > arr[j + 1].x) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int n = 10;
    Point points[n];
    for (int i = 0; i < n; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }
    bubbleSort(points, n);
    for (int i = 0; i < n; i++) {
        printf("Point %d: (%d, %d)\n", i, points[i].x, points[i].y);
    }
    return 0;
}