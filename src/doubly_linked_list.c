#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct node
{
    int data;
    int key;
    struct node *next;
    struct node *prev;
} Node;

Node *head = NULL;

Node *last = NULL;
Node *current = NULL;

bool is_empty()
{
    return head == NULL;
}

void print_forward()
{
    Node *p = head;
    while (p != NULL)
    {
        printf(" (%d,%d) ", p->key, p->data);
        p = p->next;
    }
    printf("\n");
}

void print_backwards()
{
    Node *p = last;

    while (p != NULL)
    {
        printf(" (%d,%d) ", p->key, p->data);
        p = p->prev;
    }
    printf("\n");
}

void insert_first(int key, int data)
{
    Node *link = (Node *)malloc(sizeof(Node));

    if (link == NULL)
    {
        return;
    }

    link->key = key;
    link->data = data;

    if (is_empty())
    {
        last = link;
    }
    else
    {
        head->prev = link;
    }

    link->next = head;
    link->prev = NULL;
    head = link;
}

void insert_last(int key, int data)
{
    Node *link = (Node *)malloc(sizeof(Node));

    if (link == NULL)
    {
        return;
    }

    link->key = key;
    link->data = data;

    if (is_empty())
    {
        head = link;
    }
    else
    {
        last->next = link;
    }

    link->next = NULL;
    link->prev = last;
    last = link;
}

void delete_first()
{
    if (is_empty())
    {
        return;
    }

    Node *temp = head;

    if (head != last)
    {
        head = head->next;
        head->prev = NULL;
    }
    else
    {
        head = NULL;
        last = NULL;
    }
    free(temp);
}

void delete_last()
{
    if (is_empty())
    {
        return;
    }

    Node *temp = last;

    if (head != last)
    {
        last = last->prev;
        last->next = NULL;
    }
    else
    {
        head = NULL;
        last = NULL;
    }

    free(temp);
}

void delete_by_key(int key)
{
    Node *p = head;

    while (p != NULL)
    {
        Node *next_node = p->next;

        if (p->key == key)
        {
            if (head == last && p == head)
            {
                head = NULL;
                last = NULL;
            }
            else if (p == last)
            {
                p->prev->next = NULL;
                last = p->prev;
            }
            else if (p == head)
            {
                p->next->prev = NULL;
                head = p->next;
            }
            else
            {
                p->next->prev = p->prev;
                p->prev->next = p->next;
            }

            free(p);
        }
        p = next_node;
    }
}

void free_list(){
    Node *p = head;
    head = NULL;
    last = NULL;
    Node *temp = NULL;

    while (p != NULL)
    {
        temp = p;
        p = p->next;
        free(temp);
    }
}
