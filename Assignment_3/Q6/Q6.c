#include<stdio.h>
#include<stdlib.h>

typedef unsigned long long ull;
typedef struct {ull sum, a,b;}Node;

typedef struct { Node *date; size_t size, cap;}Heap;

static int heapPush(Heap *h, ull a, ull b){
    if(h->size == h->cap){
        size_t nc = h->cap? h->cap*2 : 16;
        Node *p = realloc(h->date, nc * sizeof(Node));
        if(!p) return 0;
        h->date=p;
        h->cap= nc;   
    }

    Node n={a*a*a + b*b*b, a,b};
    size_t i=h->size++;
    while(i>0 && h->date[(i-1)/2].sum>n.sum){
        h->date[i]= h->date[(i-1)/2];
        i=(i-1)/2;
    }
    h->date[i]=n;
    return 1;
}

static Node heapPop(Heap *h){
    Node top = h->date[0];
    Node last = h->date[--h->size];
    size_t i=0;
    while(2*i + 1<h->size){
        size_t c=2*i+1;
    }
}