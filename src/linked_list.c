#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct node
{
    int data;
    struct node *next;
} Node;

Node *head = NULL;
Node *current = NULL;

void print_list()
{
    if (head != NULL)
    {
        Node *p = head;
        printf("\n[");
        while (p != NULL)
        {
            printf(" %d", p->data);
            p = p->next;
        }
        printf(" ]\n");
    }
    else
    {
        printf("[]\n");
    }
}

void insert_at_begin(int data)
{
    Node *node_to_insert = (Node *)malloc(sizeof(Node));
    node_to_insert->data = data;
    node_to_insert->next = head;
    head = node_to_insert;
}

void insert_at_end(int data)
{
    Node *node_to_insert = (Node *)malloc(sizeof(Node));
    node_to_insert->data = data;
    node_to_insert->next = NULL;
    if (head != NULL)
    {
        Node *p = head;
        while (p->next != NULL)
        {
            p = p->next;
        }

        p->next = node_to_insert;
    }
    else
    {
        head = node_to_insert;
    }
}

void delete_at_begin()
{
    if (head != NULL)
    {
        Node *p = head;
        head = head->next;
        free(p);
    }
}

void delete_at_end()
{
    if (head != NULL)
    {
        Node *p = head;
        if (p->next != NULL)
        {
            while (p->next->next != NULL)
            {
                p = p->next;
            }
            Node *nodetodelete = p->next;
            free(nodetodelete);
            p->next = NULL;
        }
        else
        {
            head = NULL;
            free(p);
        }
    }
}

void delete_node(int key)
{
    if (head == NULL)
    {
        return;
    }

    Node *temp = head, *prev = NULL;

    if (temp->data == key)
    {
        head = temp->next;
        free(temp);
        return;
    }
    while (temp->next != NULL && temp->data != key)
    {
        prev = temp;
        temp = temp->next;
    }
    if (temp->data != key)
    {
        return;
    }
    else
    {
        prev->next = temp->next;
        free(temp);
    }
}

void free_list()
{
    Node *p = head;
    head = NULL;
    Node *temp = NULL;

    while (p != NULL)
    {
        temp = p;
        p = p->next;
        free(temp);
    }
}

int search_node(int key)
{
    Node *p = head;

    while (p != NULL)
    {
        if (p->data == key)
        {
            return p->data;
        }
        p = p->next;
    }

    return -1;
}

int main(void)
{
    insert_at_begin(12);
    insert_at_begin(22);
    insert_at_begin(30);
    insert_at_begin(40);
    insert_at_begin(55);
    printf("Linked List: ");
    print_list();
    delete_node(30);
    printf("\nLinked List after deletion: ");
    print_list();
    free_list();
}
