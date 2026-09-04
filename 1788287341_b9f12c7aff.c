#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point points[4];
} Rectangle;

typedef struct {
    int length;
    int breadth;
} RectangleData;

typedef struct {
    RectangleData* data;
} RectangleContext;

typedef struct {
    void (*draw)(RectangleContext*);
} DrawingStrategy;

void drawRectangle(RectangleContext* context) {
    printf("Drawing Rectangle at (%d, %d), (%d, %d), (%d, %d), (%d, %d)\n",
           context->data->points[0].x, context->data->points[0].y,
           context->data->points[1].x, context->data->points[1].y,
           context->data->points[2].x, context->data->points[2].y,
           context->data->points[3].x, context->data->points[3].y);
}

DrawingStrategy drawingStrategy = { drawRectangle };

void initializeRectangle(RectangleContext* context, int x, int y, int width, int height) {
    context->data = (RectangleData*)malloc(sizeof(RectangleData));
    context->data->points[0] = (Point){x, y};
    context->data->points[1] = (Point){x + width, y};
    context->data->points[2] = (Point){x + width, y + height};
    context->data->points[3] = (Point){x, y + height};
}

int main() {
    srand(time(NULL));
    int x = rand() % 10;
    int y = rand() % 10;
    int width = rand() % 10;
    int height = rand() % 10;

    RectangleContext context;
    initializeRectangle(&context, x, y, width, height);

    drawingStrategy.draw(&context);

    free(context.data);
    return 0;
}