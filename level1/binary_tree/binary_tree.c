#include <stdlib.h>
#include <stdio.h>

// The struct definition (this should match the exam)
typedef struct binary_s
{
    int value;
    struct binary_s *left;
    struct binary_s *right;
} binary_t;

// ========== SOLUTION FOR THE EXAM ==========
int binary_tree(binary_t *root, int value)
{
    if (root == NULL)
        return (0);
    if (root->value == value)
        return (1);
    
    
    return (binary_tree(root->left, value) || binary_tree(root->right, value));
}


int binary_tree(binary_t *root, int value)
{
    if (root->value == NULL)
        return (0);
    if (root->value == value)
        return (1);
    return(binary_tree(root->left, value) || binary_tree(root->right, value));
}
// ============================================

// ========== HELPER FUNCTIONS FOR TESTING ==========

// Create a new node - QUICK WAY TO BUILD TREES
binary_t *new_node(int value)
{
    binary_t *node = malloc(sizeof(binary_t));
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Free the entire tree
void free_tree(binary_t *root)
{
    if (root == NULL)
        return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

// Print tree structure (for visualization)
void print_tree(binary_t *root, int space)
{
    if (root == NULL)
        return;
    space += 5;
    print_tree(root->right, space);
    printf("\n");
    for (int i = 5; i < space; i++)
        printf(" ");
    printf("%d\n", root->value);
    print_tree(root->left, space);
}

// ========== TEST CASES ==========
int main(void)
{
    // EASY WAY TO CREATE TEST TREE #1
    // Tree structure:
    //        10
    //       /  \
    //      5    15
    //     / \   / \
    //    3   7 12  20
    
    binary_t *root = new_node(10);
    root->left = new_node(5);
    root->right = new_node(15);
    root->left->left = new_node(3);
    root->left->right = new_node(7);
    root->right->left = new_node(12);
    root->right->right = new_node(20);

    printf("=== TEST TREE #1 ===\n");
    print_tree(root, 0);
    printf("\n");

    // Test cases
    printf("Search for 7: %d (expected: 1)\n", binary_tree(root, 7));
    printf("Search for 15: %d (expected: 1)\n", binary_tree(root, 15));
    printf("Search for 10: %d (expected: 1)\n", binary_tree(root, 10));
    printf("Search for 99: %d (expected: 0)\n", binary_tree(root, 99));
    printf("Search for 0: %d (expected: 0)\n", binary_tree(root, 0));

    free_tree(root);

    // EASY TEST TREE #2 - Simple small tree
    printf("\n=== TEST TREE #2 (Simple) ===\n");
    binary_t *root2 = new_node(1);
    root2->left = new_node(2);
    root2->right = new_node(3);

    print_tree(root2, 0);
    printf("\n");
    printf("Search for 2: %d (expected: 1)\n", binary_tree(root2, 2));
    printf("Search for 5: %d (expected: 0)\n", binary_tree(root2, 5));

    free_tree(root2);

    // EDGE CASE: Empty tree
    printf("\n=== TEST TREE #3 (Empty) ===\n");
    printf("Search in NULL tree: %d (expected: 0)\n", binary_tree(NULL, 5));

    // EDGE CASE: Single node
    printf("\n=== TEST TREE #4 (Single Node) ===\n");
    binary_t *root3 = new_node(42);
    printf("Search for 42: %d (expected: 1)\n", binary_tree(root3, 42));
    printf("Search for 41: %d (expected: 0)\n", binary_tree(root3, 41));
    free_tree(root3);

    return (0);
}