
#ifndef RBT_H
#define RBT_H

#define SUCCESS 0
#define FAILURE -1
#define MAX_NODES 100

typedef int data_t;

typedef enum
{
    RED,
    BLACK
} colour_t;

typedef struct node
{
    data_t data;
    colour_t colour;

    struct node *left;
    struct node *right;
    struct node *parent;

} tree_t;

/* Tree operation prototypes */
int insert(tree_t **root, data_t item);
int delete(tree_t **root, data_t item);
int search(tree_t **root, data_t item);

int find_minimum(tree_t **root, data_t *min);
int find_maximum(tree_t **root, data_t *max);

int delete_minimum(tree_t **root);
int delete_maximum(tree_t **root);

void display(tree_t *root);

/* Helper function prototypes */
tree_t *create_node(data_t item);
tree_t *find_node(tree_t *root, data_t item);

colour_t get_colour(tree_t *node);

tree_t *left_rotate(tree_t *root, tree_t *x);
tree_t *right_rotate(tree_t *root, tree_t *y);

tree_t *fix_insertion(tree_t *root, tree_t *new);

void transplant(tree_t **root, tree_t *u, tree_t *v);

void fix_deletion(tree_t **root, tree_t *x, tree_t *parent, int x_is_left);

int validate_bst(tree_t *root, long long min, long long max);
int validate_subtree(tree_t *root);
int validate_rbt(tree_t *root);

void print_tree(tree_t *root, int level, int position);

#endif
