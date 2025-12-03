#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define STR 50

// Stack structure
struct Stack {
    char items[MAX][STR];
    int top;
};

// Initialize stack
void init(struct Stack *s) {
    s->top = -1;
}

// Push
void push(struct Stack *s, char page[]) {
    if (s->top == MAX - 1) {
        printf("Stack Overflow!\n");
        return;
    }
    strcpy(s->items[++(s->top)], page);
}

// Pop
int pop(struct Stack *s, char page[]) {
    if (s->top == -1) {
        return 0;
    }
    strcpy(page, s->items[(s->top)--]);
    return 1;
}

// Main Simulation Variables
struct Stack backStack, forwardStack;
char currentPage[STR] = "Home";

// Visit new page
void visitPage() {
    char newPage[STR];

    printf("Enter page to visit: ");
    scanf("%s", newPage);

    push(&backStack, currentPage);
    strcpy(currentPage, newPage);
    init(&forwardStack);

    printf("Now on: %s\n", currentPage);
}

// Back
void goBack() {
    char temp[STR];

    if (!pop(&backStack, temp)) {
        printf("No Back History!\n");
        return;
    }

    push(&forwardStack, currentPage);
    strcpy(currentPage, temp);

    printf("Went Back → %s\n", currentPage);
}

// Forward
void goForward() {
    char temp[STR];

    if (!pop(&forwardStack, temp)) {
        printf("No Forward History!\n");
        return;
    }

    push(&backStack, currentPage);
    strcpy(currentPage, temp);

    printf("Went Forward → %s\n", currentPage);
}

// Show Current Page
void showCurrent() {
    printf("Current Page: %s\n", currentPage);
}

// Main Menu
int main() {
    int choice;

    init(&backStack);
    init(&forwardStack);

    while (1) {
        printf("\n===== STACK BROWSER SIMULATION =====\n");
        printf("1. Visit New Page\n");
        printf("2. Back\n");
        printf("3. Forward\n");
        printf("4. Show Current Page\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: visitPage(); break;
            case 2: goBack(); break;
            case 3: goForward(); break;
            case 4: showCurrent(); break;
            case 5: exit(0);
            default: printf("Invalid choice!\n");
        }
    }

    return 0;
}

