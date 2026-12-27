#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define cacheSize 5

int len;

// ---------------------------------------------------------- DOUBLY LINKED LIST

struct listNode
{
    char name[20];
    struct listNode* prev;
    struct listNode* next;
};

struct listNode* head;
struct listNode* tail;

// Function to insert a new node at the head of the linked list
void insertList(char name[])
{
    struct listNode* temp = (struct listNode*)malloc(sizeof(struct listNode));
    if (!temp) { perror("malloc"); exit(EXIT_FAILURE); }
    strcpy(temp->name, name);
    temp->prev = NULL;
    temp->next = NULL;

    if (head == NULL)
    {
        head = temp;
        tail = temp;
    }
    else
    {
        temp->next = head;
        head->prev = temp;
        head = temp;
    }
}

// Function to delete the last node from the linked list
void deleteLastList(void)
{
    struct listNode* del_el = tail;
    tail = tail->prev;
    if (tail) tail->next = NULL;
    else head = NULL;
    free(del_el);
}

// Function to print the elements of the linked list
void print(struct listNode* p)
{
    printf("-------------------------\n");
    while (p != NULL)
    {
        printf("\t%s\t\n", p->name);
        printf("-------------------------\n");
        p = p->next;
    }
}

// ------------------------------------------------------------------------- BINARY SEARCH TREE

struct treeNode
{
    char name[20];
    struct listNode* address;
    struct treeNode* lchild;
    struct treeNode* rchild;
};

struct treeNode* root;

// Function to insert a node in the Binary Search Tree (BST)
struct treeNode* insertBST(struct treeNode* t, char name[], struct listNode* address)
{
    if (t == NULL)
    {
        struct treeNode* temp = (struct treeNode*)malloc(sizeof(struct treeNode));
        if (!temp) { perror("malloc"); exit(EXIT_FAILURE); }
        strcpy(temp->name, name);
        temp->address = address;
        temp->lchild = NULL;
        temp->rchild = NULL;
        t = temp;
    }
    if (strcmp(name, t->name) < 0)
    {
        t->lchild = insertBST(t->lchild, name, address);
    }
    else if (strcmp(name, t->name) > 0)
    {
        t->rchild = insertBST(t->rchild, name, address);
    }
    return t;
}

// Function to calculate the height of the Binary Search Tree (BST)
int heightBST(struct treeNode* t)
{
    if (t == NULL)
        return 0;
    int x, y;
    x = heightBST(t->lchild);
    y = heightBST(t->rchild);
    if (x > y)
        return x + 1;
    else
        return y + 1;
}

// Function to find the predecessor node in the BST
struct treeNode* pred(struct treeNode* t)
{
    while (t != NULL && t->rchild != NULL)
        t = t->rchild;
    return t;
}

// Function to find the successor node in the BST
struct treeNode* succ(struct treeNode* t)
{
    while (t != NULL && t->lchild != NULL)
        t = t->lchild;
    return t;
}

// Function to delete a node from the BST
struct treeNode* deleteBST(struct treeNode* t, char name[])
{
    if (t == NULL)
        return t;

    if (strcmp(name, t->name) > 0)
        t->rchild = deleteBST(t->rchild, name);

    else if (strcmp(name, t->name) < 0)
        t->lchild = deleteBST(t->lchild, name);

    else
    {
        if (t->lchild == NULL && t->rchild == NULL)
        {
            free(t);
            t = NULL;
        }
        else if (t->lchild != NULL && t->rchild != NULL)
        {
            if (heightBST(t->lchild) > heightBST(t->rchild))
            {
                struct treeNode* temp = pred(t->lchild);
                strcpy(t->name, temp->name);
                t->address = temp->address;
                t->lchild = deleteBST(t->lchild, temp->name);
            }

            else
            {
                struct treeNode* temp = succ(t->rchild);
                strcpy(t->name, temp->name);
                t->address = temp->address;
                t->rchild = deleteBST(t->rchild, temp->name);
            }
        }
        else
        {
            if (t->lchild == NULL)
            {
                struct treeNode* temp = t;
                t = t->rchild;
                free(temp);
            }
            else
            {
                struct treeNode* temp = t;
                t = t->lchild;
                free(temp);
            }
        }
    }
    return t;
}

// Function to search for a node in the BST based on the application name
struct treeNode* searchBST(struct treeNode* t, char name[])
{
    if (t == NULL)
        return NULL;

    if (strcmp(t->name, name) == 0)
        return t;

    else if (strcmp(t->name, name) > 0)
        return searchBST(t->lchild, name);

    else
        return searchBST(t->rchild, name);
}

//-------------------------------------------------------------------

// The usage history can grow beyond the five cached applications.
// Thread records in key order so printing and cleanup need no recursion.
struct Record
{
    char name[20];
    size_t hits;
    size_t misses;
    struct Record *lchild, *rchild, *next;
};

static struct Record *start;
static struct Record *first;

static struct Record *record_for(const char *name)
{
    struct Record **slot = &start;
    struct Record **ordered = &first;
    while (*slot) {
        struct Record *node = *slot;
        int cmp = strcmp(name, node->name);
        if (cmp == 0) return node;
        if (cmp < 0) {
            slot = &node->lchild;
        } else {
            // Moving right makes this node the latest known predecessor.
            ordered = &node->next;
            slot = &node->rchild;
        }
    }

    struct Record *record = malloc(sizeof *record);
    if (!record) { perror("malloc"); exit(EXIT_FAILURE); }
    *record = (struct Record){ .next = *ordered };
    strcpy(record->name, name);
    *ordered = record;
    *slot = record;
    return record;
}

static void access_app(char *name)
{
    struct treeNode *item = searchBST(root, name);
    struct Record *record = record_for(name);
    if (item) {
        ++record->hits;
        struct listNode *p = item->address;
        if (p != head) {
            p->prev->next = p->next;
            if (p->next) p->next->prev = p->prev;
            else tail = p->prev;
            p->next = head;
            head->prev = p;
            p->prev = NULL;
            head = p;
        }
        printf("HIT %s\n", name);
        return;
    }
    ++record->misses;
    printf("MISS %s\n", name);
    if (len == cacheSize) {
        printf("EVICT %s\n", tail->name);
        root = deleteBST(root, tail->name);
        deleteLastList();
        --len;
    }
    insertList(name);
    root = insertBST(root, name, head);
    ++len;
}

static void summary(void)
{
    for (const struct Record *r = first; r; r = r->next)
        printf("%s hits=%zu misses=%zu\n", r->name, r->hits, r->misses);
}

int main(void)
{
    char line[128];
    puts("Type an app name, :cache, :stats or :quit");
    while (fgets(line, sizeof line, stdin)) {
        if (!strchr(line, '\n') && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            puts("Name too long");
            continue;
        }
        line[strcspn(line, "\r\n")] = '\0';
        if (!line[0]) continue;
        if (!strcmp(line, ":quit")) break;
        if (!strcmp(line, ":stats")) summary();
        else if (!strcmp(line, ":cache")) print(head);
        else if (strlen(line) >= sizeof head->name) puts("Name too long");
        else access_app(line);
    }
    while (tail) {
        root = deleteBST(root, tail->name);
        deleteLastList();
    }
    while (first) {
        struct Record *next = first->next;
        free(first);
        first = next;
    }
    return 0;
}
