#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <math.h>

#define MAX_ID 9999  // Maximum possible ID for an expense
#define MAX_DATE_LENGTH 11  // Maximum length of the date string (DD-MM-YYYY)
#define MAX_CATEGORY_LENGTH 50  // Maximum length of the category name
#define MAX_DESCRIPTION_LENGTH 100  // Maximum length of the description

// Prototypes declaration for AVL tree operations
struct AVLNode;
struct AVLNode *rightRotate(struct AVLNode *y);
struct AVLNode *leftRotate(struct AVLNode *x);
int getBalance(struct AVLNode *node);
int height(struct AVLNode *node);
struct AVLNode *newNode(int id, char *date, char *category, float amount, char *description);
void getCurrentDate(char *date);
struct AVLNode *insertNode(struct AVLNode *node, bool usedIDs[], char *date, char *category, float amount, char *description);
void printExpenses(struct AVLNode *root);
void searchAndPrintExpenses(struct AVLNode *root, char *date, char *category);
int generateUniqueID(bool usedIDs[]);
struct AVLNode *searchExpenseById(struct AVLNode *root, int id);
struct AVLNode *deleteNode(struct AVLNode *root, bool usedIDs[], int idToDelete);
struct AVLNode *minValueNode(struct AVLNode *node);
struct AVLNode *loadExpensesFromFile(FILE *fp, int *idCounter);
void saveExpensesToFile(struct AVLNode *root, FILE *fp);
void freeAVLTree(struct AVLNode *root);

// Structure Node of AVL tree
struct AVLNode {
    int id;  // Unique identifier for the expense
    char date[MAX_DATE_LENGTH];  // Date of the expense (DD-MM-YYYY)
    char category[MAX_CATEGORY_LENGTH];  // Category of the expense
    float amount;  // Amount of the expense
    char description[MAX_DESCRIPTION_LENGTH];  // Description of the expense
    struct AVLNode *left;  // Left child pointer
    struct AVLNode *right;  // Right child pointer
    int height;  // Height of the node in the AVL tree
};

int main() {
    struct AVLNode *root = NULL;  // Root of the AVL tree
    int idCounter = 0;  // ID counter to generate unique IDs
    int choice;  // Menu choice
    char date[MAX_DATE_LENGTH];  // Date for expense
    char category[MAX_CATEGORY_LENGTH];  // Category for expense
    float amount;  // Amount for expense
    char description[MAX_DESCRIPTION_LENGTH];  // Description for expense
    int idToDelete;  // ID of the expense to delete

    bool usedIDs[MAX_ID + 1] = {false};  // Array to track used IDs
    FILE *fp;  // File pointer for reading/saving expenses
    
    fp = fopen("expenses.txt", "r");  // Open the expenses file for reading
    if (fp != NULL) {
        root = loadExpensesFromFile(fp, &idCounter);  // Load expenses from file into AVL tree
        fclose(fp);  // Close the file after reading
    }

    printf("********* Smart Expense Tracker using AVL tree *********\n");

    do {
        // Display the menu options
        printf("\nExpense Tracker Menu:\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Delete Expense\n");
        printf("4. Save Expenses\n");
        printf("5. Search Expenses\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Add Expense
                printf("Enter expense category: ");
                scanf("%s", category);  // Get expense category from user
                printf("Enter expense amount: ");
                scanf("%f", &amount);  // Get expense amount from user
                printf("Enter expense description: ");
                getchar();  // Consume newline left by previous input
                fgets(description, sizeof(description), stdin);  // Get expense description from user
                description[strcspn(description, "\n")] = '\0';  // Remove newline from description
                
                int dateChoice;
                printf("Do you want to enter the current date (1) or a specific date (2)? ");
                scanf("%d", &dateChoice);  // Ask user for date choice
                if (dateChoice == 1) {
                    getCurrentDate(date);  // Get the current date
                } else if (dateChoice == 2) {
                    printf("Enter expense date (DD-MM-YYYY): ");
                    scanf("%s", date);  // Get specific date from user
                } else {
                    printf("Invalid choice. Current date will be used.\n");
                    getCurrentDate(date);  // Default to current date
                }
                // Insert the new expense node into AVL tree
                root = insertNode(root, usedIDs, date, category, amount, description);
                // Save the updated tree to file
                fp = fopen("expenses.txt", "w");
                if (fp != NULL) {
                    saveExpensesToFile(root, fp);  // Save the AVL tree to file
                    fclose(fp);
                    printf("Expenses saved to file.\n");
                } else {
                    printf("Error: Unable to save expenses to file.\n");
                }
                break;
                
            case 2:
                // View Expenses
                printf("Expenses:\n");
                printf("ID\t\tDate\t\t\tCategory\t\tAmount\t\tDescription\n");
                printf("\n");
                printExpenses(root);  // Print all expenses in inorder
                break;
                
            case 3:
                // Delete Expense
                printf("Enter expense ID to delete: ");
                scanf("%d", &idToDelete);  // Get ID of expense to delete
                struct AVLNode *deletedNode = searchExpenseById(root, idToDelete);  // Search for the expense by ID
                if (deletedNode == NULL) {
                    printf("No expense found with ID %d.\n", idToDelete);  // If not found, print error
                } else {
                    root = deleteNode(root, usedIDs, idToDelete);  // Delete the node with the specified ID
                    printf("Expense with ID %d deleted successfully.\n", idToDelete);
                }
                // Save the updated tree to file
                fp = fopen("expenses.txt", "w");
                if (fp != NULL) {
                    saveExpensesToFile(root, fp);  // Save the AVL tree to file
                    fclose(fp);
                    printf("Expenses saved to file.\n");
                } else {
                    printf("Error: Unable to save expenses to file.\n");
                }
                break;

            case 4:
                // Save Expenses
                fp = fopen("expenses.txt", "w");
                if (fp != NULL) {
                    saveExpensesToFile(root, fp);  // Save the AVL tree to file
                    fclose(fp);
                    printf("Expenses saved to file.\n");
                } else {
                    printf("Error: Unable to save expenses to file.\n");
                }
                break;

            case 5:
                // Search Expenses
                printf("Enter expense date (DD-MM-YYYY): ");
                scanf("%s", date);  // Get date to search
                printf("Enter expense category: ");
                scanf("%s", category);  // Get category to search
                printf("ID\t\tDate\t\t\tCategory\tAmount\t\tDescription\n");
                searchAndPrintExpenses(root, date, category);  // Search and print matching expenses
                break;

            case 6:
                // Exit
                fp = fopen("expenses.txt", "w");
                if (fp != NULL) {
                    saveExpensesToFile(root, fp);  // Save the AVL tree to file
                    fclose(fp);
                    printf("Expenses saved to file.\n");
                } else {
                    printf("Error: Unable to save expenses to file.\n");
                }
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);  // Repeat menu until exit

    // Free memory resources allocated for AVL tree nodes
    printf("Before freeing AVL tree\n");
    freeAVLTree(root);  // Free all allocated memory for AVL tree
    printf("Press Enter to exit...\n");
    getchar();  // Wait for user to press Enter before exiting
    return 0;
}

// Function to perform right rotation (anticlockwise rotation) on the AVL tree
struct AVLNode *rightRotate(struct AVLNode *y) {
    if (y == NULL)
        return y;  // If the node is NULL, return it (base case)
    struct AVLNode *x = y->left;  // Set x as the left child of y
    struct AVLNode *T2 = x->right;  // Set T2 as the right child of x
    x->right = y;  // Perform the rotation
    y->left = T2;  // Set T2 as the left child of y
    y->height = max(height(y->left), height(y->right)) + 1;  // Update the height of y
    x->height = max(height(x->left), height(x->right)) + 1;  // Update the height of x
    return x;  // Return the new root after rotation
}

// Function to perform left rotation (clockwise rotation) on the AVL tree
struct AVLNode *leftRotate(struct AVLNode *x) {
    if (x == NULL)
        return x;  // If the node is NULL, return it (base case)
    struct AVLNode *y = x->right;  // Set y as the right child of x
    struct AVLNode *T2 = y->left;  // Set T2 as the left child of y
    y->left = x;  // Perform the rotation
    x->right = T2;  // Set T2 as the right child of x
    x->height = max(height(x->left), height(x->right)) + 1;  // Update the height of x
    y->height = max(height(y->left), height(y->right)) + 1;  // Update the height of y
    return y;  // Return the new root after rotation
}

// Function to get the balance factor of a node (difference in height of left and right subtrees)
int getBalance(struct AVLNode *node) {
    if (node == NULL)
        return 0;  // Return 0 for NULL node
    return height(node->left) - height(node->right);  // Return balance factor
}

// Function to get the height of a node (max of height of left and right subtrees + 1)
int height(struct AVLNode *node) {
    if (node == NULL)
        return 0;  // Return 0 for NULL node
    return node->height;  // Return the height of the node
}

// Function to create a new node with the provided data
struct AVLNode *newNode(int id, char *date, char *category, float amount, char *description) {
    struct AVLNode *node = (struct AVLNode *)malloc(sizeof(struct AVLNode));  // Allocate memory for new node
    node->id = id;  // Set the ID for the node
    strncpy(node->date, date, MAX_DATE_LENGTH);  // Set the date for the node
    strncpy(node->category, category, MAX_CATEGORY_LENGTH);  // Set the category for the node
    node->amount = amount;  // Set the amount for the node
    strncpy(node->description, description, MAX_DESCRIPTION_LENGTH);  // Set the description for the node
    node->left = node->right = NULL;  // Set left and right children to NULL
    node->height = 1;  // Set the height of the new node to 1 (as it is a leaf node)
    return node;  // Return the new node
}

// Function to get the current date as a string in the format DD-MM-YYYY
void getCurrentDate(char *date) {
    time_t t;
    struct tm *tm_info;
    time(&t);
    tm_info = localtime(&t);
    strftime(date, MAX_DATE_LENGTH, "%d-%m-%Y", tm_info);  // Format the date
}

// Function to insert a new expense into the AVL tree
struct AVLNode *insertNode(struct AVLNode *node, bool usedIDs[], char *date, char *category, float amount, char *description) {
    if (node == NULL) {
        // If the tree is empty, create a new node
        int id = generateUniqueID(usedIDs);  // Generate a unique ID
        node = newNode(id, date, category, amount, description);  // Create the new node
        return node;  // Return the new node as root
    }
    if (amount < node->amount) {
        // If the new expense's amount is smaller, insert into the left subtree
        node->left = insertNode(node->left, usedIDs, date, category, amount, description);
    } else {
        // If the new expense's amount is larger or equal, insert into the right subtree
        node->right = insertNode(node->right, usedIDs, date, category, amount, description);
    }

    // Update the height of the current node
    node->height = 1 + max(height(node->left), height(node->right));
    
    // Perform rotation if needed to balance the AVL tree
    int balance = getBalance(node);

    if (balance > 1 && amount < node->left->amount) {
        return rightRotate(node);  // Left-Left case
    }
    if (balance < -1 && amount >= node->right->amount) {
        return leftRotate(node);  // Right-Right case
    }
    if (balance > 1 && amount >= node->left->amount) {
        node->left = leftRotate(node->left);  // Left-Right case
        return rightRotate(node);
    }
    if (balance < -1 && amount < node->right->amount) {
        node->right = rightRotate(node->right);  // Right-Left case
        return leftRotate(node);
    }

    return node;  // Return the unchanged node if no rotation is needed
}

// Function to print all expenses in inorder
void printExpenses(struct AVLNode *root) {
    if (root != NULL) {
        printExpenses(root->left);  // Visit the left subtree
        printf("%d\t%s\t\t%s\t%.2f\t\t%s\n", root->id, root->date, root->category, root->amount, root->description);
        printExpenses(root->right);  // Visit the right subtree
    }
}

// Function to search and print expenses by date and category
void searchAndPrintExpenses(struct AVLNode *root, char *date, char *category) {
    if (root == NULL)
        return;

    // If the current node matches the date and category, print it
    if (strncmp(root->date, date, MAX_DATE_LENGTH) == 0 &&
        strncmp(root->category, category, MAX_CATEGORY_LENGTH) == 0) {
        printf("%d\t%s\t\t%s\t%.2f\t\t%s\n", root->id, root->date, root->category, root->amount, root->description);
    }

    // Search left and right subtrees
    searchAndPrintExpenses(root->left, date, category);
    searchAndPrintExpenses(root->right, date, category);
}

// Function to generate a unique ID for each expense
int generateUniqueID(bool usedIDs[]) {
    int id = rand() % MAX_ID + 1;
    while (usedIDs[id]) {
        id = rand() % MAX_ID + 1;
    }
    usedIDs[id] = true;
    return id;
}

// Function to search for an expense by ID
struct AVLNode *searchExpenseById(struct AVLNode *root, int id) {
    if (root == NULL || root->id == id)
        return root;  // If the node is NULL or the ID matches, return the node
    if (id < root->id)
        return searchExpenseById(root->left, id);  // Search in left subtree
    return searchExpenseById(root->right, id);  // Search in right subtree
}

// Function to delete a node with a specific ID
struct AVLNode *deleteNode(struct AVLNode *root, bool usedIDs[], int idToDelete) {
    if (root == NULL) {
        return root;  // If the node is NULL, return it (base case)
    }

    // If the ID to delete is smaller, it lies in the left subtree
    if (idToDelete < root->id)
        root->left = deleteNode(root->left, usedIDs, idToDelete);

    // If the ID to delete is larger, it lies in the right subtree
    else if (idToDelete > root->id)
        root->right = deleteNode(root->right, usedIDs, idToDelete);

    // If the ID matches the current node, delete this node
    else {
        if (root->left == NULL || root->right == NULL) {
            // Node with one child or no child
            struct AVLNode *temp = root->left ? root->left : root->right;
            if (temp == NULL) {
                // Node with no children
                temp = root;
                root = NULL;
            } else {
                *root = *temp;  // Copy the contents of the child node
            }
            free(temp);  // Free the node
        } else {
            // Node with two children, get the inorder successor (smallest in the right subtree)
            struct AVLNode *temp = minValueNode(root->right);
            root->id = temp->id;  // Copy the inorder successor's ID
            root->right = deleteNode(root->right, usedIDs, temp->id);  // Delete the inorder successor
        }
    }

    // If the tree has only one node, return it
    if (root == NULL)
        return root;

    // Update the height of the current node
    root->height = max(height(root->left), height(root->right)) + 1;

    // Balance the node
    int balance = getBalance(root);

    // Perform rotations to balance the tree if necessary
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);  // Left-Left case

    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);  // Left-Right case
        return rightRotate(root);
    }

    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);  // Right-Right case

    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);  // Right-Left case
        return leftRotate(root);
    }

    return root;  // Return the (potentially balanced) root
}

// Function to get the inorder successor (smallest node in the right subtree)
struct AVLNode *minValueNode(struct AVLNode *node) {
    struct AVLNode *current = node;
    while (current->left != NULL)
        current = current->left;  // Go to the leftmost leaf node
    return current;
}

// Function to load expenses from file into the AVL tree
struct AVLNode *loadExpensesFromFile(FILE *fp, int *idCounter) {
    struct AVLNode *root = NULL;
    char date[MAX_DATE_LENGTH];
    char category[MAX_CATEGORY_LENGTH];
    float amount;
    char description[MAX_DESCRIPTION_LENGTH];
    
    while (fscanf(fp, "%d %s %s %f %[^\n]", idCounter, date, category, &amount, description) == 5) {
        root = insertNode(root, usedIDs, date, category, amount, description);  // Insert each expense into the AVL tree
    }
    return root;
}

// Function to save expenses from AVL tree to file
void saveExpensesToFile(struct AVLNode *root, FILE *fp) {
    if (root != NULL) {
        fprintf(fp, "%d %s %s %.2f %s\n", root->id, root->date, root->category, root->amount, root->description);
        saveExpensesToFile(root->left, fp);  // Save left subtree
        saveExpensesToFile(root->right, fp);  // Save right subtree
    }
}

// Function to free all memory allocated for the AVL tree
void freeAVLTree(struct AVLNode *root) {
    if (root != NULL) {
        freeAVLTree(root->left);  // Free left subtree
        freeAVLTree(root->right);  // Free right subtree
        free(root);  // Free the current node
    }
}
