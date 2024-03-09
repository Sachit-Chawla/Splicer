#include <stdio.h>
#include <string.h>
#include "linked_list.h"

static int compare(void *s1, void *s2) {
    return strcmp(s1, s2);
}

extern void print( linked_list_t *llist ){

    ll_node_t *node = llist->head;

    while(ll_size(llist)>0 && node!=NULL){

        printf("%s ",(char*)node->item);

        if(node->next!=NULL) {
            node = node->next;
        }

    }
}

int main() {
    linked_list_t *L = ll_new();
    linked_list_t *T;
    linked_list_t *segment ;
    unsigned int overlap1;
    unsigned int overlap2;
    unsigned int overlap = 0;
    unsigned int maxOverlap = overlap;
    char word[100];

    scanf("%s", word);
    while (strcmp(word, "EOS") != 0) {

        //takes input one by one and saves it into a linked list and stores that linked list into anpther linked list L

        segment = ll_new();
        while (strcmp(word, "EOS") != 0) {
            ll_add_back(segment, strdup(word));
            scanf("%s", word);
        }
        ll_add_back(L, segment);
        scanf("%s", word);

    }

    while(ll_size(L)>=1) {

        //extracts T from L goes through S from L and then checks if overlap(T,L) or overlap(L,T) is greater
        //then splices it in


        if(ll_size(L)==1){
            print(L);
            break;
        }
        T = ll_remove_front(L);
        linked_list_t *S ;
        ll_node_t *curr = L->head;
        ll_node_t *saveCurr ;
        while (ll_size(L) > 0) {
            S = curr->item;

            overlap1 = ll_overlap(T, S, compare);
            overlap2 = ll_overlap(S, T, compare);

            if (overlap1 > overlap2) {
                overlap = overlap1;
            } else {
                overlap = overlap2;
            }
            if (overlap > maxOverlap) {
                maxOverlap = overlap;
                saveCurr = curr;
            }
            if(curr->next == NULL) {
                break;
            }

            curr = curr->next;
        }

        overlap1 = ll_overlap(T, S, compare);
        overlap2 = ll_overlap(S, T, compare);
        if (overlap1 < overlap2) {
            ll_splice(S, (linked_list_t *) saveCurr->item, maxOverlap);
        }
        else {
            ll_splice(T, (linked_list_t *) saveCurr->item, maxOverlap);
        }
    }

    ll_destroy(L);
    return  0;
}