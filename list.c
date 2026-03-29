#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "list.h"

typedef struct Node Node;

struct Node {
    void * data;
    Node * next;
    Node * prev;
};

struct List {
    Node * head;
    Node * tail;
    Node * current;
};

typedef List List;

Node * createNode(void * data) {
    Node * new = (Node *)malloc(sizeof(Node));
    assert(new != NULL);
    new->data = data;
    new->prev = NULL;
    new->next = NULL;
    return new;
}

// 1. Programe la función List* createList(), la cual retorna el puntero del tipo de dato List con sus valores inicializados en NULL.
// Recuerda reservar memoria al puntero usando malloc o calloc.

List * createList() {
    List * new_list = (List*)malloc(sizeof(List));
    new_list -> head= NULL;
    new_list -> tail= NULL;
    new_list -> current = NULL;
    
     return new_list;
}

// 2. Programe las funciones void * firstList(List * list) y void * nextList(List * list).
//   - La primera retorna el dato del primer nodo de la lista (head) y actualiza el current para que apunte a ese nodo.
//   - La segunda función retorna el dato del nodo a continuación del current y actualiza el current para que apunte a ese nodo.

void * firstList(List * list) {
    if (list -> head != NULL){
        Node * aux = list -> head;
        void *dato = aux -> data;
        return dato;
        }
    else return NULL;
}


void * nextList(List * list) {
    if (list -> current  != NULL && list -> current -> next != NULL){
        void *dato = list -> current -> next -> data;
        list -> current = list -> current -> next;
        return dato;    
    }
    else return NULL;
     
}

// 3. Programe las funciones void * lastList(List * list) y void * prevList(List * list).
//   - La primera retorna el dato del último elemento en la lista y actualiza el current al nodo correspondiente.
//   - La segunda función retorna el dato del nodo anterior a current y actualiza el current para que apunte a ese nodo.

void * lastList(List * list) {    
    Node *act = list -> current;
    void * dato = NULL;
    while (act -> next  != NULL){
        act = act -> next;
    }
    if (act -> next == NULL) dato = act -> data;
    list -> current = act;
    return dato;
}

void * prevList(List * list) {
    if ( list -> current != NULL){
        Node * act = list -> current;
        if (act -> prev != NULL){
            void * dato = act -> prev -> data;
            list -> current = act -> prev;
            return dato;
            
        }
    }
    return NULL;
}

// 4. Programe la función void pushFront(List * list, void * data), la cual agrega un dato al comienzo de la lista.
// Puede utilizar la función Node* createNode(void * data) la cual crea, incializa y retorna un nodo con el dato correspondiente.

void pushFront(List * list, void * data) {
    Node * new_node = createNode( data);

    if (list -> head == NULL){
        list -> head = new_node;
        list -> tail = new_node;
        list -> current = new_node;
    //lista vacia
    }
    else{
        new_node -> next = list -> head;
        list -> head = new_node;
    }
    
}

void pushBack(List * list, void * data) {
    list->current = list->tail;
    pushCurrent(list,data);
}

// 5. Programe la función void pushCurrent(List * list, void* data), la cual agrega un dato a continuación del nodo apuntado por list->current.

void pushCurrent(List * list, void * data) {
    Node * new_node = createNode( data);

    if (list -> head == NULL){
        list -> head = new_node;
        list -> tail = new_node;
        list -> current = new_node;
    //lista vacia
    }
    else if (list -> current -> next == NULL){
        //FINAL DE LA LISTA
        new_node -> prev = list -> current;
        list -> current -> next = new_node;
        new_node -> next = NULL;
        list -> tail = new_node;
    }
    else{
        new_node -> prev = list -> current;
        new_node -> next = NULL;
        list -> current -> next -> prev = new_node;
        list -> current -> next = new_node;
     
        
    }   
    
}

void * popFront(List * list) {
    list->current = list->head;
    return popCurrent(list);
}

void * popBack(List * list) {
    list->current = list->tail;
    return popCurrent(list);
}

// 6. Programe la función void* popCurrent(List * list), la cual elimina el nodo que está en la posición del current de la lista enlazada, y además retorna el dato del nodo eliminado.
// Nota: El current debe quedar apuntando al nodo siguiente del eliminado.

void * popCurrent(List * list) {

    Node * izq = list -> current -> prev;
    Node * der = list -> current -> next;

    void *dato = list -> current -> data;

    if (izq == NULL){
        list -> head = list -> current -> next;
        list -> head -> prev = NULL;
    }
    else if (der == NULL){
        list -> tail = list -> current -> prev;
        list -> current -> prev -> next = NULL;
        
    }
    else {
        izq -> next = der;
        der -> prev = izq;
        list -> current = der;
        
    }
    
    return dato;
}

void cleanList(List * list) {
    while (list->head != NULL) {
        popFront(list);
    }
}
