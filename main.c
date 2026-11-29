#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_SIZE 5
#define URL_LEN 100

typedef struct {
    char pages[MAX_SIZE][URL_LEN];
    int top;
} Stack;

/* Read one line.
   Returns 1 on success, 0 on EOF, and -1 if the line is too long. */
int readLine(char *buffer, size_t size) {
    size_t len;
    int ch;

    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }

    len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
        return 1;
    }

    ch = getchar();

    if (ch == '\n' || ch == EOF) {
        return 1;
    }

    while (ch != '\n' && ch != EOF) {
        ch = getchar();
    }

    return -1;
}

/* Initialize stack */
void initStack(Stack *s) {
    s->top = -1;
}

int isEmpty(const Stack *s) {
    return s->top == -1;
}

/* Push a page. If full, discard the oldest page. */
void push(Stack *s, const char *url) {
    if (s->top == MAX_SIZE - 1) {
        int i;

        for (i = 0; i < MAX_SIZE - 1; i++) {
            strcpy(s->pages[i], s->pages[i + 1]);
        }

        s->top--;
    }

    s->top++;
    strncpy(s->pages[s->top], url, URL_LEN - 1);
    s->pages[s->top][URL_LEN - 1] = '\0';
}

/* Pop the top page */
int pop(Stack *s, char *url) {
    if (isEmpty(s)) {
        return 0;
    }

    strcpy(url, s->pages[s->top]);
    s->top--;
    return 1;
}

/* Clear stack */
void clearStack(Stack *s) {
    s->top = -1;
}

/* Visit a new page */
void visitPage(Stack *backStack, Stack *forwardStack,
               char *currentPage, const char *newUrl) {
    if (newUrl[0] == '\0') {
        printf("Invalid page: name cannot be empty.\n");
        return;
    }

    push(backStack, currentPage);

    strncpy(currentPage, newUrl, URL_LEN - 1);
    currentPage[URL_LEN - 1] = '\0';

    clearStack(forwardStack);

    printf("Visited: %s\n", currentPage);
}

/* Navigate Back */
void goBack(Stack *backStack, Stack *forwardStack, char *currentPage) {
    char previousPage[URL_LEN];

    if (isEmpty(backStack)) {
        printf("No previous page available.\n");
        return;
    }

    push(forwardStack, currentPage);
    pop(backStack, previousPage);

    strcpy(currentPage, previousPage);
    printf("Moved Back -> Current Page: %s\n", currentPage);
}

/* Navigate Forward */
void goForward(Stack *backStack, Stack *forwardStack, char *currentPage) {
    char nextPage[URL_LEN];

    if (isEmpty(forwardStack)) {
        printf("No forward page available.\n");
        return;
    }

    push(backStack, currentPage);
    pop(forwardStack, nextPage);

    strcpy(currentPage, nextPage);
    printf("Moved Forward -> Current Page: %s\n", currentPage);
}

/* Display current page and both stacks */
void displayStatus(const Stack *backStack, const Stack *forwardStack,
                   const char *currentPage) {
    int i;

    printf("\n--- Browser Navigation Status ---\n");
    printf("Current Page : %s\n", currentPage);

    printf("Back Stack   : ");
    if (isEmpty(backStack)) {
        printf("[Empty]");
    } else {
        for (i = 0; i <= backStack->top; i++) {
            printf("%s%s", backStack->pages[i],
                   (i < backStack->top) ? " | " : "");
        }
    }
    printf(" (top = %d)\n", backStack->top);

    printf("Forward Stack: ");
    if (isEmpty(forwardStack)) {
        printf("[Empty]");
    } else {
        for (i = 0; i <= forwardStack->top; i++) {
            printf("%s%s", forwardStack->pages[i],
                   (i < forwardStack->top) ? " | " : "");
        }
    }
    printf(" (top = %d)\n", forwardStack->top);

    printf("---------------------------------\n");
}

int main(void) {
    Stack backStack, forwardStack;
    char currentPage[URL_LEN] = "Home";
    char input[URL_LEN];
    char newUrl[URL_LEN];
    int choice;
    char *endPtr;

    initStack(&backStack);
    initStack(&forwardStack);

    printf("=== Browser Back/Forward Simulator ===\n");
    printf("Initial Current Page: %s\n", currentPage);

    while (1) {
        printf("\n1. Visit New Page\n");
        printf("2. Back\n");
        printf("3. Forward\n");
        printf("4. Display Status\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (readLine(input, sizeof(input)) == 0) {
            printf("\nInput ended. Exiting.\n");
            break;
        }

        choice = (int)strtol(input, &endPtr, 10);

        while (isspace((unsigned char)*endPtr)) {
            endPtr++;
        }

        if (input == endPtr || *endPtr != '\0') {
            printf("Invalid input. Enter a number from 1 to 5.\n");
            continue;
        }

        switch (choice) {
            case 1: {
                int result;

                printf("Enter page URL/name: ");
                result = readLine(newUrl, sizeof(newUrl));

                if (result == 0) {
                    printf("\nInput ended. Exiting.\n");
                    return 0;
                }

                if (result == -1) {
                    printf("Page name is too long. Maximum length is %d characters.\n",
                           URL_LEN - 1);
                    break;
                }

                visitPage(&backStack, &forwardStack, currentPage, newUrl);
                break;
            }

            case 2:
                goBack(&backStack, &forwardStack, currentPage);
                break;

            case 3:
                goForward(&backStack, &forwardStack, currentPage);
                break;

            case 4:
                displayStatus(&backStack, &forwardStack, currentPage);
                break;

            case 5:
                printf("Exiting Browser Simulator.\n");
                return 0;

            default:
                printf("Invalid choice. Select between 1 and 5.\n");
        }
    }

    return 0;
}