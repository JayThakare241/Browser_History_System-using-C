#include <stdio.h>
#include <string.h>

#define MAX 100

// Stack structure
typedef struct {
    char pages[MAX][50];
    int top;
} Stack;

// Initialize stack
void init(Stack *s) {
    s->top = -1;
}

// Check if stack is empty
int isEmpty(Stack *s) {
    return s->top == -1;
}

// Check if stack is full
int isFull(Stack *s) {
    return s->top == MAX - 1;
}

// Push page to stack
void push(Stack *s, char page[]) {
    if (!isFull(s)) {
        s->top++;
        strcpy(s->pages[s->top], page);
    }
}

// Pop page from stack
char* pop(Stack *s) {
    if (!isEmpty(s)) {
        return s->pages[s->top--];
    }
    return NULL;
}

int main() {
    Stack backStack, forwardStack;
    char current[50] = "Home";
    int choice;
    char page[50];

    init(&backStack);
    init(&forwardStack);

    while (1) {
        printf("\n--- Browser History System ---\n");
        printf("Current Page: %s\n", current);
        printf("1. Visit New Page\n");
        printf("2. Back\n");
        printf("3. Forward\n");
        printf("4. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

        case 1:
            printf("Enter page name: ");
            scanf("%s", page);
            push(&backStack, current);
            strcpy(current, page);
            init(&forwardStack);   // clear forward history
            break;

        case 2:
            if (!isEmpty(&backStack)) {
                push(&forwardStack, current);
                strcpy(current, pop(&backStack));
            } else {
                printf("No previous page.\n");
            }
            break;

        case 3:
            if (!isEmpty(&forwardStack)) {
                push(&backStack, current);
                strcpy(current, pop(&forwardStack));
            } else {
                printf("No forward page.\n");
            }
            break;

        case 4:
            printf("Exiting Browser...\n");
            return 0;

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}
