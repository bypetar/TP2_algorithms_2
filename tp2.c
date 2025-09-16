#include "tp2.h"
#include <stdlib.h>
#include <stdbool.h>

struct node;
typedef struct node node_t;

struct node {
    void* value;
    node_t* next;
    node_t* prev;
};

struct list {
    node_t* head;
    node_t* tail;
    size_t size;
};

struct list_iter {
    list_t* list;
    node_t* curr;
};
node_t *new_node(void *valor){
    node_t *node = malloc(sizeof(node_t));
    if(!node) return NULL;
    node->value = valor;
    node->next = NULL;
    node->prev = NULL;
    return node;
}
list_t *list_new(){
    list_t *lista = malloc(sizeof(list_t));
    if(!lista) return NULL;
    lista->head = NULL;
    lista->tail = NULL;
    lista->size = 0;
    return lista;
}

size_t list_length(const list_t *list){
    return list->size;
}

bool list_is_empty(const list_t *list){
    if(!list) return false;
    if(list->size == 0){
        return true;
    }
    return false;
}

bool list_insert_head(list_t *list, void *value){
    if(!list) return false;
    if(!value) return false;
    node_t *nodo = new_node(value);
    if(list->size == 0){
        list->head = nodo;
        list->tail = nodo;
    }
    list->head->prev = nodo;
    list->head = nodo;
    if(list->head == nodo){
        return true;
    }
    return false;
}

bool list_insert_tail(list_t *list, void *value){
    if(!list) return false;
    if(!value) return false;
    node_t *nodo = new_node(value);
    if(list->size == 0){
        list->head = nodo;
        list->tail = nodo;
    }
    list->tail->next = nodo;
    list->tail = nodo;
    if(list->tail == nodo){
        return true;
    }
    return false;
}

void *list_peek_head(const list_t *list){
    if(!list || list->size == 0){
        return NULL;
    }
    return list->head->value;
}

void *list_peek_tail(const list_t *list){
    if(!list || list->size == 0){
        return NULL;
    }
    return list->tail->value;
}

void *list_pop_head(list_t *list){
    if(!list || list->size == 0){
        return NULL;
    }
    void *aux = list->head->value;
    if(list->size == 1){
        free(list->head);
        list->head = NULL;
        list->tail = NULL;
        list->size = 0;
    }
    node_t *nodo_aux = list->head->next;
    free(list->head);
    list->head = nodo_aux;
    list->head->next->prev = list->head;
    list->size--; 
    return aux;
}

void *list_pop_tail(list_t *list){
    if(!list || list->size == 0){
        return NULL;
    }
    void *aux = list->tail->value;
    if(list->size == 1){
        free(list->tail);
        list->head = NULL;
        list->tail = NULL;
        list->size = 0;
    }
    node_t *nodo_aux = list->tail->prev;
    free(list->tail);
    list->tail = nodo_aux;
    list->tail->prev->next = list->tail;
    list->size--;
    return aux;
}

void list_destroy(list_t *list, void destroy_value(void *)){
    if(!list) return;
    if(list->size == 0){
        free(list);
        return;
    }
    node_t *aux = list->head;
    while(aux){
        node_t *next = aux->next;
        if(destroy_value){
            destroy_value(aux->value);
        }
        free(aux);
        aux = next;
    }
    free(list);
}

list_iter_t *list_iter_create_head(list_t *list){
    if(!list) return NULL;
    list_iter_t *iter = malloc(sizeof(list_iter_t));
    if(!iter) return NULL;
    iter->list = list;
    iter->curr = list->head;
    if(iter->curr != list->head) return NULL;
    return iter;
}

list_iter_t *list_iter_create_tail(list_t *list){
    if(!list) return NULL;
    list_iter_t *iter = malloc(sizeof(list_iter_t));
    if(!iter) return NULL;
    iter->list = list;
    iter->curr = list->tail;
    if(iter->curr != list->tail) return NULL;
    return iter;
}

bool list_iter_forward(list_iter_t *iter){
    if(!iter || !iter->list) return false;
    if(iter->curr->next){
        iter->curr = iter->curr->next;
        return true;
    }

    return false;
}

bool list_iter_backward(list_iter_t *iter){
    if(!iter || !iter->list) return false;
    if(iter->curr->prev){
        iter->curr = iter->curr->prev;
        return true;
    }

    return false;
}

void *list_iter_peek_current(const list_iter_t *iter){
    if(!iter || !iter->list || !iter->curr->value){
        return NULL;
    }
    return iter->curr->value;
}

bool list_iter_at_last(const list_iter_t *iter){
    if(!iter || !iter->list) return false;
    if(iter->list->size == 0) return true;
    if(iter->curr == iter->list->tail) return true;
    return false;
}

bool list_iter_at_first(const list_iter_t *iter){
    
    if(!iter || !iter->list) return false;
    if(iter->list->size == 0) return true;
    if(iter->curr == iter->list->head) return true;
    return false;
}

void list_iter_destroy(list_iter_t *iter){
    if(!iter) return;
    free(iter);
    return;
}

bool list_iter_insert_after(list_iter_t *iter, void *value){
    if(!iter->list || !iter || !iter->curr || !value) return false;
    node_t *new_element = new_node(value);
    if(iter->list->tail == iter->curr){
        iter->curr->next = new_element;
        iter->list->tail = new_element;
        new_element->prev = iter->curr;
        iter->list->size--;
        if(iter->curr->next == new_element){
            return true;
        }
    }
    node_t *aux = iter->curr->next;
    iter->curr->next = new_element;
    aux->prev = new_element;
    new_element->prev = iter->curr;
    new_element->next = aux;
    if(iter->curr->next == new_element){
        iter->list->size--;
        return true;
    } 
    return false;
}

bool list_iter_insert_before(list_iter_t *iter, void *value){
    if(!iter->list || !iter || !iter->curr || !value) return false;
    node_t *new_element = new_node(value);
    if(iter->list->head == iter->curr){
        iter->curr->prev = new_element;
        iter->list->head = new_element;
        new_element->next = iter->curr;
        iter->list->size++;
        if(iter->curr->prev == new_element){
            return true;
        }
    }
    node_t *aux = iter->curr->prev;
    iter->curr->prev = new_element;
    aux->next = new_element;
    new_element->next = iter->curr;
    new_element->prev = aux;
    if(iter->curr->prev == new_element){
        iter->list->size++;
        return true;
    } 
    return false;
}

void *list_iter_delete(list_iter_t *iter){
    if(!iter->list || !iter || !iter->curr || iter->list->size == 0) return NULL;
    void *valor = iter->curr->value;
    if(iter->curr->next != NULL){
        node_t *aux = iter->curr;
        iter->curr->prev->next = iter->curr->next;
        iter->curr->next->prev = iter->curr->next;
        iter->curr = iter->curr->next;
        free(aux);
        return NULL;
    }        
    node_t *aux = iter->curr;
    iter->curr = iter->curr->prev;
    free(aux);
    return valor;
}
