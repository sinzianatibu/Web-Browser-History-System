/* TIBU Sinziana - 313CB */

#include "tema1.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define MAX_PAGES 50
#define onetwoeight 128

// ----- Functii pentru implementarea propriu-zisa -----

// Functie care creeaza pagina implicita (cu id = 0)
// (nu se va distruge niciodata, deci nu trebuie eliberata)
TPage* creeaza_pagina() {
    TPage *pagina = (TPage *)malloc(sizeof(TPage));
    if (!pagina)
        return NULL;

    pagina->id = zero;
    strcpy(pagina->url, "https://acs.pub.ro/");
    pagina->description = malloc(strlen("Computer Science\n") + one);
    if (!pagina->description)
        return NULL;
    strcpy(pagina->description, "Computer Science\n");

    return pagina;
}

// Functie care creeaza un tab nou
TTab *initializare_tab(int id) {
    TTab *tab = (TTab *)malloc(sizeof(TTab));
    if (!tab)
        return NULL;

    tab->id = id;
    tab->currentPage = creeaza_pagina();
    tab->forwardStack = NULL;
    tab->backwardStack = NULL;

    return tab;
}

// Functie care creeaza un tab nou in browser
// (inainte de santinela, deci inainte de tabul curent)
// (tabul curent devine tabul curent al noului tab)
void browser_tab_nou(TBrowser *b) {
    TCelTab *sent = b->list.sentinel;

    int newId = sent->tab->id + 1;
    sent->tab->id = newId;

    // Creez un tab nou cu id-ul nou
    TTab *tab_curent = initializare_tab(newId);
    TCelTab *nod = malloc(sizeof(TCelTab));
    if (!nod)
        return;
    nod->tab = tab_curent;

    // Adaug nodul in lista de taburi fix inainte de santinela
    nod->pre = sent->pre;
    nod->urm = sent;
    sent->pre->urm = nod;
    sent->pre = nod;

    // Actualizez tabul curent
    b->current = tab_curent;
}

// Functie care initializeaza browserul
// (creeaza un tab implicit cu id = 0 si il face curent)
// (creeaza un nod sentinel care contine un tab dummy)
void initializare_browser(TBrowser *b) {
    // Aloc memorie pentru santinela
    TCelTab *sent = malloc(sizeof(TCelTab));
    if (!sent)
        return;

    // Creez un camp intermediar pentru tabul curent
    // pentru ca tabul curent sa nu fie distrus
    TTab *inter = malloc(sizeof(TTab));
    if (!inter)
        return;
    inter->id = zero;  // id este 0 pentru ca nu a fost creat niciun tab inca
    sent->tab = inter;
    sent->pre = sent->urm = sent;
    b->list.sentinel = sent;

    // Creez tabul implicit cu id = 0 si il fac curent
    TTab *tab_curent = initializare_tab(zero);
    TCelTab *nod_curent = malloc(sizeof(TCelTab));
    if (!nod_curent)
        return;
    sent->urm = nod_curent;
    sent->pre = nod_curent;

    nod_curent->tab = tab_curent;
    nod_curent->pre = sent;
    nod_curent->urm = sent;

    // Actualizez tabul curent
    b->current = tab_curent;
}

// Functie care inchide tabul curent
// (tabul curent devine tabul anterior, iar tabul inchis devine curent)
// (daca tabul curent este ultimul tab, devine primul tab)
void close_tab(TBrowser *b) {
    TCelTab *tab_curent = find_current_node(b);

    // Returnez eroare asa cum e specificat in cerinta
    if (!tab_curent || tab_curent->tab->id == zero) {
        printf("403 Forbidden\n");
        return;
    }

    // Tabul curent devine tabul anterior
    b->current = tab_curent->pre->tab;
    tab_curent->pre->urm = tab_curent->urm;
    tab_curent->urm->pre = tab_curent->pre;

    // Eliberez nodul din lista de taburi
    // (distrug paginile din stive)
    for (TStack ptr = tab_curent->tab->backwardStack; ptr; ptr = ptr->urm)
        distruge_pagina(ptr->pagina);
    for (TStack ptr = tab_curent->tab->forwardStack; ptr; ptr = ptr->urm)
        distruge_pagina(ptr->pagina);

    // Eliberez stivele pentru ca nu mai sunt necesare
    // (nu mai am nevoie de paginile din stive)
    stack_clear(&tab_curent->tab->backwardStack);
    stack_clear(&tab_curent->tab->forwardStack);

    // Eliberez pagina curenta daca nu e implicita
    distruge_pagina(tab_curent->tab->currentPage);

    // Eliberez tabul curent
    free(tab_curent->tab);
    free(tab_curent);
}

// Functie care deschide un tab cu id-ul dat
// (daca tabul nu exista, returneaza eroare)
void open_tab(TBrowser *b, int id) {
    TCelTab *node = find_node_by_id(b, id);
    if (!node) {
        printf("403 Forbidden\n");
    } else {
        // tabul curent devine tabul cu id-ul dat
        b->current = node->tab;
    }
}

// Functie care muta tabul curent inainte sau inapoi
// (in functie de directia data ca parametru)
static void shift_tab(TBrowser *b, int dir) {
    TCelTab *sent = b->list.sentinel;
    TCelTab *curr = find_current_node(b);
    TCelTab *dest = (dir > zero ? curr->urm : curr->pre);

    // Daca am ajuns la santinela, sar peste ea
    if (dest == sent) {
        dest = (dir > zero ? sent->urm : sent->pre);
    }
    b->current = dest->tab;
}

// Functie care deschide o pagina cu id-ul dat
// (daca pagina nu exista, returneaza eroare)
void open_page(TBrowser *b, TPage *allPages[], int totalPages, int page_id) {
    TPage *found = NULL;
    for (int i = zero; i < totalPages; i++)
        if (allPages[i]->id == page_id) {
            found = allPages[i];
            break;
        }

    // Daca nu am gasit pagina, returnez eroare
    if (!found) {
        printf("403 Forbidden\n");
        return;
    }

    // Adaugam pagina curenta in stiva de pagini vizitate
    stack_push(&b->current->backwardStack, b->current->currentPage);
    stack_clear(&b->current->forwardStack);
    
    // Actualizam pagina curenta
    b->current->currentPage = found;
}

void move_history(TStack *src, TStack *dest, TPage **current) {
    // Mutam pagina curenta in stiva de pagini vizitate
    TPage *p = stack_pop(src);
    if (!p) {
        printf("403 Forbidden\n");
        return;
    }
    stack_push(dest, *current);
    *current = p;
}

// Functie care muta inainte pagina curenta in stiva de pagini vizitate
void go_backward(TBrowser *b) {
    move_history(&b->current->backwardStack,
        &b->current->forwardStack,
        &b->current->currentPage);
}

// Functie care muta pagina curenta in stiva de pagini vizitate
void go_forward(TBrowser *b) {
    move_history(&b->current->forwardStack,
        &b->current->backwardStack,
        &b->current->currentPage);
}

// Functie care afiseaza taburile curente si pagina curenta
// (taburile sunt afisate in ordinea in care au fost create)
void print_tabs(const TBrowser *b) {
    TCelTab *sent  = b->list.sentinel;
    TCelTab *start = find_current_node(b);

    // Taburile sunt afisate in ordinea in care au fost create
    printf("%d", start->tab->id);

    // Afisam taburile din lista de taburi (inclusiv santinela)
    // (santinelele sunt afisate in ordinea in care au fost create)
    for (TCelTab *i = start->urm; i != start; i = i->urm) {
        if (i == sent)
            continue;  // sarim peste santinela
        printf(" %d", i->tab->id);
    }
    printf("\n");

    // Afisam descreirea paginii curente
    printf("%s", b->current->currentPage->description);
}

// Functie care afiseaza istoria paginilor vizitate pentru un tab
// (pagina curenta este afisata prima, apoi paginile din stiva de pagini vizitate)
void print_history(const TBrowser *b, int id) {
    TCelTab *node = find_node_by_id(b, id);
    if (!node) {
        printf("403 Forbidden\n");
        return;
    }
    TTab *t = node->tab;
    print_forward_chain(t->forwardStack);
    printf("%s\n", t->currentPage->url);
    for (TStack i = t->backwardStack; i; i = i->urm)
        printf("%s\n", i->pagina->url);
}

int main(void) {
    int totalPages = zero;
    TPage **allPages = read_pages(&totalPages);

    // Initializez browserul
    TBrowser browser;
    initializare_browser(&browser);

    // Citim comenzile din input
    int N = zero;
    static const int kLineSize = onetwoeight;
    scanf("%d\n", &N);
    char line[kLineSize];
    for (int i = 0; i < N; i++) {
        if (!fgets(line, (int)sizeof(line), stdin))
            break;  // Verificam daca am ajuns la finalul fisierului
        line[strcspn(line, "\n")] = '\0';

        char *cmd = strtok(line, " ");
        if (!strcmp(cmd, "NEW_TAB")) {
            browser_tab_nou(&browser);
        } else if (!strcmp(cmd, "CLOSE")) {
            close_tab(&browser);
        } else if (!strcmp(cmd, "OPEN")) {
            open_tab(&browser, atoi(strtok(NULL, " ")));
        } else if (!strcmp(cmd, "NEXT")) {
            shift_tab(&browser, one);
        } else if (!strcmp(cmd, "PREV")) {
            shift_tab(&browser, -one);
        } else if (!strcmp(cmd, "PAGE")) {
            open_page(&browser, allPages, totalPages, atoi(strtok(NULL, " ")));
        } else if (!strcmp(cmd, "BACKWARD")) {
            go_backward(&browser);
        } else if (!strcmp(cmd, "FORWARD")) {
            go_forward(&browser);
        } else if (!strcmp(cmd, "PRINT")) {
            print_tabs(&browser);
        } else if (!strcmp(cmd, "PRINT_HISTORY")) {
            print_history(&browser, atoi(strtok(NULL, " ")));
        } else {
            printf("Unknown command: %s\n", cmd);
        }
    }

    // Eliberez resursele alocate
    cleanup_browser(&browser);
    free_pages(allPages, totalPages);
    return 0;
}
