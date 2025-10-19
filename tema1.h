/* TIBU Sinziana - 313CB */

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define len 50
#define zero 0
#define one 1
#define onethousand 1000

// ----- Structurile folosite -----

// PAGINA WEB
typedef struct page {
    int id;
    char url[len];
    char *description;
} TPage;

// NOD STIVA
typedef struct celStack {
    TPage *pagina;
    struct celStack *urm;
} TCelStack, *TStack;

// TAB
typedef struct tab {
    int id;
    TPage *currentPage;
    TStack backwardStack;
    TStack forwardStack;
} TTab;

// NOD LISTA TABURI
typedef struct celTab {
    TTab *tab;
    struct celTab *pre, *urm;
} TCelTab, *TListaTab;

// LISTA DUBLU INLANTUITA CIRCULARA
typedef struct tabsList {
    TCelTab *sentinel;
} TTabsList;

// BROWSER
typedef struct browser {
    TTab *current;
    TTabsList list;
} TBrowser;

// ----- Functii implementate in tema1.c -----

TPage* creeaza_pagina(void);
TTab* initializare_tab(int id);
void initializare_browser(TBrowser *b);

// pentru taburi
void browser_tab_nou(TBrowser *b);
void close_tab(TBrowser *b);
void open_tab(TBrowser *b, int id);
void next_tab(TBrowser *b);
void prev_tab(TBrowser *b);

// pentru pagini
void open_page(TBrowser *b, TPage *allPages[], int totalPages, int page_id);
void move_history(TStack *src, TStack *dest, TPage **current);
void go_backward(TBrowser *b);
void go_forward(TBrowser *b);

// pentru afisari
void print_tabs(const TBrowser *b);
void print_history(const TBrowser *b, int id);

// functii auxiliare
void free_pages(TPage **allPages, int totalPages);
void cleanup_browser(TBrowser *b);

// ----- Functii implementate in utils.c -----

void stack_push(TStack *s, TPage *p);
TPage* stack_pop(TStack *s);
void stack_clear(TStack *s);
TCelTab* find_current_node(const TBrowser *b);
TCelTab* find_node_by_id(const TBrowser *b, int id);
void distruge_pagina(TPage *p);
void print_forward_chain(TStack s);
TPage **read_pages(int *totalPages);
void free_pages(TPage **allPages, int totalPages);
void cleanup_browser(TBrowser *b);
