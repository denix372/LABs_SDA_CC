#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node {
    void* data;
    struct node* next;
} node;

typedef struct TList {
    node* head;
    int len;
} TList;

void init(TList** list){
    *list = (TList *)malloc(sizeof(TList));
    (*list)->head=NULL;
    (*list)->len=0;
}

int add(TList *list, int n, void* data){
    if(n<0 || n> list->len)
        return -1;

    node *new_node = (node *)malloc(sizeof(node));
    new_node->data = data;
    new_node->next = NULL;

    if(n==0){
        new_node->next = list->head;
        list->head = new_node;
    }
    else{
        node *p = list -> head;
        for(int i=0; i<n-1 ;i++)
            p = p->next;
        new_node->next = p->next;
        p->next= new_node;
    }

    list->len++;
    return 1;
}

node *remove_node(TList* list, int n){
    if(n<0 || n >= list->len)
        return NULL;

    node *remove_node=NULL;

    if(n==0){
        remove_node = list->head;
        list->head = list->head->next;
    }else{
        node* p = list->head;
        for(int i=0;i<n-1;i++)
            p = p -> next;
        remove_node = p->next;
        p->next = remove_node -> next;
    }
    list->len--;
    return remove_node;
}

int length(TList* list){
    return list->len;
}

void print_int_list(TList* list){
    node *p= list->head;
    while(p != NULL){
        printf("%d -> ", *((int *)p->data));
        p = p->next;
    }
    printf("NULL\n");
}

void print_string_list(TList* list){
    node* p= list->head;
    while(p != NULL){
        printf("%s -> ", (char*)p->data);
        p = p->next;
    }
    printf("NULL\n");
}

void free_list(TList** list){
    node* p = (*list)->head;
    while(p != NULL){
        node* next = p->next;
        free(p);
        p= next;
    }
    free(*list);
    *list=NULL;
}

int main()
{
    TList* int_list;
    TList* string_list;

    init(&int_list);
    init(&string_list);

    int a=2,b=4,c=3;
    add(int_list, 0, &a);
    add(int_list, 1, &b);
    add(int_list, 1, &c);

    char* str1="hello";
    char* str2="C";
    char* str3="world!";
    add(string_list,0,str1);
    add(string_list,1,str2);
    add(string_list,1,str3);

    printf("integer list:\n");
    print_int_list(int_list);

    printf("\nString List:\n");
    print_string_list(string_list);

    node* removed_node= remove_node(int_list,1);
    free(removed_node);
    printf("\nInteger List after removal:\n");
    print_int_list(int_list);

    free_list(&int_list);
    free_list(&string_list);
    return 0; 
}