#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t N = 100;

typedef struct node
{
    char *value;
    struct node *next;
    struct node *prev;
} node;

typedef struct doubly_linked_list
{
    node *head;
    node *tail;
    size_t size;
} doubly_linked_list;


void insert(node *n, doubly_linked_list *l);
node *find(char *v, doubly_linked_list *l);
void delete(node *n, doubly_linked_list *l);
node *create_node(const char *s);
void print_list(doubly_linked_list *l);
void free_list(doubly_linked_list *l);

int main ()
{
    doubly_linked_list *l = malloc(sizeof(doubly_linked_list));
    l->head = NULL;
    l->tail = NULL;

    node *node1 = create_node("Node 1");
    node *node2 = create_node("Node 2");
    node *node3 = create_node("Node 3");
    node *node4 = create_node("Node 4");

    insert(node1, l);
    print_list(l);

    insert(node2, l);
    print_list(l);

    insert(node3, l);
    print_list(l);

    insert(node4, l);
    print_list(l);

    node *found = find("Node 3", l);
    printf("Found value %s for a node.\n", found->value);

    delete(node3, l);
    print_list(l);

    free_list(l);
}

node *create_node(const char *s)
{
    node *n = malloc(sizeof(node));
    if (!n) return NULL;
    n->value = strdup(s);
    n->next = NULL;
    n->prev = NULL;
    return n;
}

void insert(node *n, doubly_linked_list *l)
{
    if (n == NULL || l == NULL) return;

    n->prev = NULL;
    n->next = l->head;

    if (l->head != NULL)
        l->head->prev = n;
    else
        l->tail = n;

    l->head = n;
    l->size++;
}

node *find(char *v, doubly_linked_list *l)
{
    if (v == NULL || l == NULL) return NULL;

    node *current = l->head;

    while (current != NULL)
    {
        if (strcmp(current->value, v) == 0)
            return current;
        current = current->next;
    }
    return NULL;
}

void delete(node *n, doubly_linked_list *l)
{
    if (n == NULL || l == NULL) return;

    if (n == l->head)
    {
        l->head = n->next;
    }

    if (n == l->tail)
    {
        l->tail = n->prev;
    }

    if (n->prev != NULL)
    {
        n->prev->next = n->next;
    }

    if (n->next != NULL)
    {
        n->next->prev = n->prev;
    }

    free(n->value);
    free(n);
}

void print_list(doubly_linked_list *l)
{
    if (l->head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    node *current = l->head;
    printf("HEAD | ");
    while (current != NULL)
    {
        if (current->prev != NULL)
            printf(" <- ");
        printf("%s", current->value);
        if (current->next != NULL)
            printf(" -> ");

        current = current->next;
    }
    printf(" | TAIL\n");
}

void free_list(doubly_linked_list *l)
{
    if (l == NULL) return;

    node *current = l->head;

    while (current != NULL)
    {
        node *n = current->next;
        free(current->value);
        free(current);
    }
    free(l);
}
