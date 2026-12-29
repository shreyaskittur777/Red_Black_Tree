
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "rbt.h"

/* Create a new node */
tree_t *create_node(data_t item)
{
    tree_t *new = malloc(sizeof(tree_t));

    if (new == NULL)
        return NULL;

    new->data = item;
    new->colour = RED;
    new->left = NULL;
    new->right = NULL;
    new->parent = NULL;

    return new;
}

/* Get the colour of a node */
colour_t get_colour(tree_t *node)
{
    if (node == NULL)
        return BLACK;

    return node->colour;
}

/* Find a node in the tree */
tree_t *find_node(tree_t *root, data_t item)
{
    while (root != NULL)
    {
        if (item == root->data)
            return root;
        else if (item < root->data)
            root = root->left;
        else
            root = root->right;
    }

    return NULL;
}

/* Perform left rotation */
tree_t *left_rotate(tree_t *root, tree_t *x)
{
    tree_t *y = x->right;

    x->right = y->left;

    if (y->left != NULL)
        y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == NULL)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;

    return root;
}

/* Perform right rotation */
tree_t *right_rotate(tree_t *root, tree_t *y)
{
    tree_t *x = y->left;

    y->left = x->right;

    if (x->right != NULL)
        x->right->parent = y;

    x->parent = y->parent;

    if (y->parent == NULL)
        root = x;
    else if (y == y->parent->left)
        y->parent->left = x;
    else
        y->parent->right = x;

    x->right = y;
    y->parent = x;

    return root;
}

/* Balance the tree after insertion */
tree_t *fix_insertion(tree_t *root, tree_t *new)
{
    tree_t *parent;
    tree_t *grandparent;
    tree_t *uncle;

    while (new != root && get_colour(new->parent) == RED)
    {
        parent = new->parent;
        grandparent = parent->parent;

        if (parent == grandparent->left)
        {
            uncle = grandparent->right;

            if (get_colour(uncle) == RED)
            {
                parent->colour = BLACK;
                uncle->colour = BLACK;
                grandparent->colour = RED;

                new = grandparent;
            }
            else
            {
                if (new == parent->right)
                {
                    new = parent;
                    root = left_rotate(root, new);
                }

                new->parent->colour = BLACK;
                new->parent->parent->colour = RED;

                root = right_rotate(root, new->parent->parent);
            }
        }
        else
        {
            uncle = grandparent->left;

            if (get_colour(uncle) == RED)
            {
                parent->colour = BLACK;
                uncle->colour = BLACK;
                grandparent->colour = RED;

                new = grandparent;
            }
            else
            {
                if (new == parent->left)
                {
                    new = parent;
                    root = right_rotate(root, new);
                }

                new->parent->colour = BLACK;
                new->parent->parent->colour = RED;

                root = left_rotate(root, new->parent->parent);
            }
        }
    }

    root->colour = BLACK;

    return root;
}

/* Insert a new node */
int insert(tree_t **root, data_t item)
{
    tree_t *new;
    tree_t *temp;
    tree_t *parent = NULL;

    if (root == NULL)
        return FAILURE;

    temp = *root;

    while (temp != NULL)
    {
        parent = temp;

        if (item < temp->data)
            temp = temp->left;
        else if (item > temp->data)
            temp = temp->right;
        else
            return FAILURE;
    }

    new = create_node(item);

    if (new == NULL)
        return FAILURE;

    new->parent = parent;

    if (parent == NULL)
    {
        new->colour = BLACK;
        *root = new;
        return SUCCESS;
    }

    if (item < parent->data)
        parent->left = new;
    else
        parent->right = new;

    *root = fix_insertion(*root, new);

    return SUCCESS;
}

/* Search for a node */
int search(tree_t **root, data_t item)
{
    if (root == NULL || *root == NULL)
        return FAILURE;

    if (find_node(*root, item) != NULL)
        return SUCCESS;

    return FAILURE;
}

/* Find the minimum value */
int find_minimum(tree_t **root, data_t *min)
{
    tree_t *temp;

    if (root == NULL || *root == NULL || min == NULL)
        return FAILURE;

    temp = *root;

    while (temp->left != NULL)
        temp = temp->left;

    *min = temp->data;

    return SUCCESS;
}

/* Find the maximum value */
int find_maximum(tree_t **root, data_t *max)
{
    tree_t *temp;

    if (root == NULL || *root == NULL || max == NULL)
        return FAILURE;

    temp = *root;

    while (temp->right != NULL)
        temp = temp->right;

    *max = temp->data;

    return SUCCESS;
}

/* Replace one node with another */
void transplant(tree_t **root, tree_t *u, tree_t *v)
{
    if (u->parent == NULL)
        *root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;

    if (v != NULL)
        v->parent = u->parent;
}

/* Balance the tree after deletion */
void fix_deletion(tree_t **root, tree_t *x, tree_t *parent, int x_is_left)
{
    tree_t *sibling;

    while (x != *root && get_colour(x) == BLACK)
    {
        if (parent == NULL)
            break;

        if (x != NULL)
            x_is_left = (x == parent->left);

        if (x_is_left)
        {
            sibling = parent->right;

            if (get_colour(sibling) == RED)
            {
                sibling->colour = BLACK;
                parent->colour = RED;

                *root = left_rotate(*root, parent);
                sibling = parent->right;
            }

            if (sibling == NULL || (get_colour(sibling->left) == BLACK && get_colour(sibling->right) == BLACK))
            {
                if (sibling != NULL)
                    sibling->colour = RED;

                x = parent;
                parent = x->parent;

                if (parent != NULL)
                    x_is_left = (x == parent->left);
            }
            else
            {
                if (get_colour(sibling->right) == BLACK)
                {
                    if (sibling->left != NULL)
                        sibling->left->colour = BLACK;

                    sibling->colour = RED;

                    *root = right_rotate(*root, sibling);
                    sibling = parent->right;
                }

                sibling->colour = parent->colour;
                parent->colour = BLACK;

                if (sibling->right != NULL)
                    sibling->right->colour = BLACK;

                *root = left_rotate(*root, parent);

                x = *root;
                parent = NULL;
            }
        }
        else
        {
            sibling = parent->left;

            if (get_colour(sibling) == RED)
            {
                sibling->colour = BLACK;
                parent->colour = RED;

                *root = right_rotate(*root, parent);
                sibling = parent->left;
            }

            if (sibling == NULL || (get_colour(sibling->left) == BLACK && get_colour(sibling->right) == BLACK))
            {
                if (sibling != NULL)
                    sibling->colour = RED;

                x = parent;
                parent = x->parent;

                if (parent != NULL)
                    x_is_left = (x == parent->left);
            }
            else
            {
                if (get_colour(sibling->left) == BLACK)
                {
                    if (sibling->right != NULL)
                        sibling->right->colour = BLACK;

                    sibling->colour = RED;

                    *root = left_rotate(*root, sibling);
                    sibling = parent->left;
                }

                sibling->colour = parent->colour;
                parent->colour = BLACK;

                if (sibling->left != NULL)
                    sibling->left->colour = BLACK;

                *root = right_rotate(*root, parent);

                x = *root;
                parent = NULL;
            }
        }
    }

    if (x != NULL)
        x->colour = BLACK;
}

/* Delete a node */
int delete(tree_t **root, data_t item)
{
    tree_t *z;
    tree_t *y;
    tree_t *x;
    tree_t *parent;

    colour_t original_colour;
    int x_is_left = 0;

    if (root == NULL || *root == NULL)
        return FAILURE;

    z = find_node(*root, item);

    if (z == NULL)
        return FAILURE;

    y = z;
    original_colour = y->colour;

    if (z->left == NULL)
    {
        x = z->right;
        parent = z->parent;

        if (parent != NULL)
            x_is_left = (z == parent->left);

        transplant(root, z, z->right);

        if (x != NULL)
        {
            parent = x->parent;

            if (parent != NULL)
                x_is_left = (x == parent->left);
        }
    }
    else if (z->right == NULL)
    {
        x = z->left;
        parent = z->parent;

        if (parent != NULL)
            x_is_left = (z == parent->left);

        transplant(root, z, z->left);

        if (x != NULL)
        {
            parent = x->parent;

            if (parent != NULL)
                x_is_left = (x == parent->left);
        }
    }
    else
    {
        y = z->right;

        while (y->left != NULL)
            y = y->left;

        original_colour = y->colour;
        x = y->right;

        if (y->parent == z)
        {
            parent = y;
            x_is_left = 0;

            if (x != NULL)
                x->parent = y;
        }
        else
        {
            parent = y->parent;
            x_is_left = (y == parent->left);

            transplant(root, y, y->right);

            y->right = z->right;
            y->right->parent = y;
        }

        transplant(root, z, y);

        y->left = z->left;
        y->left->parent = y;

        y->colour = z->colour;
    }

    free(z);

    if (original_colour == BLACK)
        fix_deletion(root, x, parent, x_is_left);

    if (*root != NULL)
        (*root)->colour = BLACK;

    return SUCCESS;
}

/* Delete the minimum node */
int delete_minimum(tree_t **root)
{
    tree_t *temp;

    if (root == NULL || *root == NULL)
        return FAILURE;

    temp = *root;

    while (temp->left != NULL)
        temp = temp->left;

    return delete(root, temp->data);
}

/* Delete the maximum node */
int delete_maximum(tree_t **root)
{
    tree_t *temp;

    if (root == NULL || *root == NULL)
        return FAILURE;

    temp = *root;

    while (temp->right != NULL)
        temp = temp->right;

    return delete(root, temp->data);
}

/* Check BST ordering and parent links */
int validate_bst(tree_t *root, long long min, long long max)
{
    if (root == NULL)
        return SUCCESS;

    if (root->data <= min || root->data >= max)
        return FAILURE;

    if (root->left != NULL && root->left->parent != root)
        return FAILURE;

    if (root->right != NULL && root->right->parent != root)
        return FAILURE;

    if (validate_bst(root->left, min, root->data) == FAILURE)
        return FAILURE;

    if (validate_bst(root->right, root->data, max) == FAILURE)
        return FAILURE;

    return SUCCESS;
}

/* Check colours and black height */
int validate_subtree(tree_t *root)
{
    int left_height;
    int right_height;

    if (root == NULL)
        return 1;

    if (root->colour != RED && root->colour != BLACK)
        return FAILURE;

    if (root->colour == RED)
    {
        if (get_colour(root->left) == RED || get_colour(root->right) == RED)
            return FAILURE;
    }

    left_height = validate_subtree(root->left);

    if (left_height == FAILURE)
        return FAILURE;

    right_height = validate_subtree(root->right);

    if (right_height == FAILURE)
        return FAILURE;

    if (left_height != right_height)
        return FAILURE;

    if (root->colour == BLACK)
        return left_height + 1;

    return left_height;
}

/* Validate the Red-Black Tree */
int validate_rbt(tree_t *root)
{
    if (root == NULL)
        return SUCCESS;

    if (root->colour != BLACK || root->parent != NULL)
        return FAILURE;

    if (validate_bst(root, LLONG_MIN, LLONG_MAX) == FAILURE)
        return FAILURE;

    if (validate_subtree(root) == FAILURE)
        return FAILURE;

    return SUCCESS;
}

/* Print spaces for tree alignment */
void print_spaces(int count)
{
    int i;

    for (i = 0; i < count; i++)
        printf(" ");
}

/* Display nodes level by level */
void print_tree(tree_t *root, int level, int position)
{
    int i;

    if (root == NULL)
        return;

    print_spaces(position);

    if (root->colour == RED)
        printf("%d(RED)\n", root->data);
    else
        printf("%d(BLACK)\n", root->data);

    if (root->left != NULL || root->right != NULL)
    {
        print_spaces(position - 2);
        printf("    /       \\\n");
    }

    if (root->left != NULL)
        print_tree(root->left, level + 1, position - 6);

    if (root->right != NULL)
        print_tree(root->right, level + 1, position + 6);
}

/* Display the Red-Black Tree */
void display(tree_t *root)
{
    if (root == NULL)
    {
        printf("\nTree is empty\n");
        return;
    }

    printf("\n========== RED BLACK TREE ==========\n\n");

    print_tree(root, 0, 25);

    printf("\n====================================\n");
}
