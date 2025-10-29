#include <stdio.h>
#include <stdlib.h>

// Structure to represent each character node in the text buffer
struct Node {
    char ch;                // character stored in the node
    struct Node *next;      // pointer to the next node
};

// Pointers to manage the text buffer
struct Node *head = NULL;   // points to the beginning of the text
struct Node *cursor = NULL; // points to the current cursor position

// Function to create a new node for a character
struct Node* createNode(char c) {
    struct Node *newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->ch = c;
    newNode->next = NULL;
    return newNode;
}

// Function to insert a character at the current cursor position
void insertChar(char c) {
    struct Node *newNode = createNode(c);

    // Case 1: Empty list
    if (head == NULL) {
        head = newNode;
        cursor = newNode;
        return;
    }

    // Case 2: Insert after cursor
    if (cursor == NULL) {
        // Insert at the beginning if cursor is NULL
        newNode->next = head;
        head = cursor = newNode;
    } else {
        newNode->next = cursor->next;
        cursor->next = newNode;
        cursor = newNode; // Move cursor to the new character
    }
    printf("Inserted '%c' successfully.\n", c);
}

// Function to delete the character before the cursor (Backspace simulation)
void deleteChar() {
    if (head == NULL) {
        printf("Buffer is empty. Nothing to delete.\n");
        return;
    }

    // Case 1: Deleting the first character
    if (cursor == head) {
        struct Node *temp = head;
        head = head->next;
        free(temp);
        cursor = head;
        printf("Deleted first character.\n");
        return;
    }

    // Case 2: Deleting character before cursor
    struct Node *temp = head;
    struct Node *prev = NULL;

    // Find the node before cursor
    while (temp != NULL && temp->next != cursor) {
        temp = temp->next;
    }

    // If cursor is NULL, delete the last node
    if (cursor == NULL && temp != NULL) {
        while (temp->next != NULL) {
            prev = temp;
            temp = temp->next;
        }
        if (prev != NULL)
            prev->next = NULL;
        else
            head = NULL;
        free(temp);
        printf("Deleted last character.\n");
        return;
    }

    // Delete the node at cursor
    if (temp != NULL && temp->next == cursor) {
        struct Node *delNode = cursor;
        temp->next = cursor->next;
        free(delNode);
        cursor = temp;
        printf("Deleted character before cursor.\n");
    }
}

// Function to move cursor one position to the left
void moveCursorLeft() {
    if (cursor == head) {
        printf("Cursor is already at the beginning.\n");
        return;
    }

    struct Node *temp = head;
    while (temp != NULL && temp->next != cursor)
        temp = temp->next;

    if (temp != NULL)
        cursor = temp;

    printf("Cursor moved left.\n");
}

// Function to move cursor one position to the right
void moveCursorRight() {
    if (cursor == NULL || cursor->next == NULL) {
        printf("Cursor is at the end. Cannot move right.\n");
        return;
    }

    cursor = cursor->next;
    printf("Cursor moved right.\n");
}

// Function to display the entire buffer content
void displayText() {
    struct Node *temp = head;
    printf("\nCurrent Text: ");
    while (temp != NULL) {
        printf("%c", temp->ch);
        temp = temp->next;
    }
    printf("\n");
}

// Function to clear the entire buffer
void clearBuffer() {
    struct Node *temp = head;
    while (temp != NULL) {
        struct Node *next = temp->next;
        free(temp);
        temp = next;
    }
    head = cursor = NULL;
    printf("Buffer cleared successfully.\n");
}

// Main menu-driven program
int main() {
    int choice;
    char c;

    printf("==============================================\n");
    printf("     TEXT EDITOR BUFFER SIMULATION (Linked List)\n");
    printf("==============================================\n");

    while (1) {
        printf("\n----------- MENU -----------\n");
        printf("1. Insert Character\n");
        printf("2. Delete Character (Backspace)\n");
        printf("3. Move Cursor Left\n");
        printf("4. Move Cursor Right\n");
        printf("5. Display Current Text\n");
        printf("6. Clear Buffer\n");
        printf("7. Exit\n");
        printf("-----------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter a character to insert: ");
            scanf(" %c", &c);
            insertChar(c);
            break;

        case 2:
            deleteChar();
            break;

        case 3:
            moveCursorLeft();
            break;

        case 4:
            moveCursorRight();
            break;

        case 5:
            displayText();
            break;

        case 6:
            clearBuffer();
            break;

        case 7:
            clearBuffer();
            printf("Exiting program... Goodbye!\n");
            exit(0);
            break;

        default:
            printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
