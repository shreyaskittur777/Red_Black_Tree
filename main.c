
#include <stdio.h>
#include "rbt.h"

int main()
{
    tree_t *root = NULL;
    int choice, data, ret;
    int count, i;

    while (1)
    {
        printf("\n========== RED BLACK TREE ==========\n");
        printf("\n               SHREYAS              \n");
        printf("\n====================================\n");

        printf("1. Create Tree\n");
        printf("2. Display Tree\n");
        printf("3. Search Node\n");
        printf("4. Find Maximum\n");
        printf("5. Find Minimum\n");
        printf("6. Insert Node\n");
        printf("7. Delete Node\n");
        printf("8. Delete Minimum\n");
        printf("9. Delete Maximum\n");
        printf("10. Exit\n");

        printf("\n====================================\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter number of nodes: ");
                scanf("%d", &count);

                if (count < 0 || count > MAX_NODES)
                {
                    printf("Invalid number of nodes\n");
                    break;
                }

                for (i = 0; i < count; i++)
                {
                    printf("Enter value: ");
                    scanf("%d", &data);

                    ret = insert(&root, data);

                    if (ret == SUCCESS)
                        printf("Node inserted successfully\n");
                    else
                        printf("Insertion failed or duplicate value\n");
                }
                break;

            case 2:
                display(root);
                break;

            case 3:
                printf("Enter value to search: ");
                scanf("%d", &data);

                ret = search(&root, data);

                if (ret == SUCCESS)
                    printf("Node found\n");
                else
                    printf("Node not found\n");
                break;

            case 4:
                ret = find_maximum(&root, &data);

                if (ret == SUCCESS)
                    printf("Maximum value: %d\n", data);
                else
                    printf("Tree is empty\n");
                break;

            case 5:
                ret = find_minimum(&root, &data);

                if (ret == SUCCESS)
                    printf("Minimum value: %d\n", data);
                else
                    printf("Tree is empty\n");
                break;

            case 6:
                printf("Enter value to insert: ");
                scanf("%d", &data);

                ret = insert(&root, data);

                if (ret == SUCCESS)
                    printf("Node inserted successfully\n");
                else
                    printf("Insertion failed or duplicate value\n");
                break;

            case 7:
                printf("Enter value to delete: ");
                scanf("%d", &data);

                ret = delete(&root, data);

                if (ret == SUCCESS)
                    printf("Node deleted successfully\n");
                else
                    printf("Deletion failed: Node not found\n");
                break;

            case 8:
                ret = delete_minimum(&root);

                if (ret == SUCCESS)
                    printf("Minimum node deleted successfully\n");
                else
                    printf("Tree is empty\n");
                break;

            case 9:
                ret = delete_maximum(&root);

                if (ret == SUCCESS)
                    printf("Maximum node deleted successfully\n");
                else
                    printf("Tree is empty\n");
                break;

            case 10:
                printf("Exiting program...\n");
                return SUCCESS;

            default:
                printf("Invalid choice\n");
        }
    }

    return SUCCESS;
}
