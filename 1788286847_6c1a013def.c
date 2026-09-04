#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    int length;
} String;

String *create_string(const char *str) {
    String *new_string = (String *)malloc(sizeof(String));
    new_string->length = strlen(str);
    new_string->data = (char *)malloc((new_string->length + 1) * sizeof(char));
    strcpy(new_string->data, str);
    return new_string;
}

void destroy_string(String *str) {
    free(str->data);
    free(str);
}

typedef struct {
    String *strings[10];
    int count;
} StringCollection;

void add_string(StringCollection *collection, String *str) {
    if (collection->count < 10) {
        collection->strings[collection->count++] = str;
    }
}

void print_collection(StringCollection *collection) {
    for (int i = 0; i < collection->count; i++) {
        printf("%s\n", collection->strings[i]->data);
    }
}

int main() {
    StringCollection collection = {0};
    add_string(&collection, create_string("Hello"));
    add_string(&collection, create_string("World"));
    add_string(&collection, create_string("This"));
    add_string(&collection, create_string("Is"));
    add_string(&collection, create_string("A"));
    add_string(&collection, create_string("Test"));
    add_string(&collection, create_string("Design"));
    add_string(&collection, create_string("Pattern"));
    print_collection(&collection);
    for (int i = 0; i < collection.count; i++) {
        destroy_string(collection.strings[i]);
    }
    return 0;
}