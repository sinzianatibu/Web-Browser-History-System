/* TIBU Sinziana - 313CB */

#include "tema1.h"

// ----- Operatii pe stiva -----

// Functie care adauga un nod in stiva
// (daca stiva e goala, nodul devine primul nod)
void stack_push(TStack *s, TPage *p) {
    TCelStack *node = malloc(sizeof(TCelStack));
    if (!node)
        return;
    node->pagina = p;
    node->urm = *s;
    *s = node;
}

// Functie care scoate un nod din stiva
// (daca stiva e goala, returneaza NULL)
TPage *stack_pop(TStack *s) {
    if (!*s)
        return NULL;
    TCelStack *top = *s;
    TPage *p = top->pagina;
    *s = top->urm;
    free(top);
    return p;
}

// Functie care elibereaza toata stiva
// (toate paginile din stiva sunt distruse)
void stack_clear(TStack *s) {
    for (TCelStack *tmp = *s; tmp; tmp = *s) {
        *s = tmp->urm;
        free(tmp);
    }
}

// ----- Functii ajutatoare -----

// Functie cu care vedem unde se afla tabul curent
// (in ce nod din lista de taburi) pentru a putea face
// close/next/...
TCelTab *find_current_node(const TBrowser *b) {
    TCelTab *sent = b->list.sentinel;
    for (TCelTab *i = sent->urm; i != sent; i = i->urm) {
        if (i->tab == b->current) {
            return i;
        }
    }
    return NULL;
}

// Gaseste nodul lista care contine tabul cu ID‑ul specificat
// Returneaza pointer la TCelTab sau NULL daca nu exista
TCelTab *find_node_by_id(const TBrowser *b, int id) {
    TCelTab *sent = b->list.sentinel;
    for (TCelTab *i = sent->urm; i != sent; i = i->urm) {
        if (i->tab->id == id) {
            return i;
        }
    }
    return NULL;
}

// Functie care distruge o pagina
void distruge_pagina(TPage *p) {
    if (!p)
        return;
    // Doar paginile implicite au id = 0
    if (p->id == zero) {
        free(p->description);
        free(p);
    }
}

// Functie care afiseaza istoria paginilor vizitate
// (pagina curenta este afisata prima, apoi paginile
// din stiva de pagini vizitate)
void print_forward_chain(TStack s) {
    // gasim varful stivei
    TStack stiva_curenta = s;
    while (stiva_curenta)
        stiva_curenta = stiva_curenta->urm;
    // urcam inapoi
    for (; s; s = s->urm) {
        printf("%s\n", s->pagina->url);
    }
}

// Functie care elibereaza toate taburile din browser
// (tabul curent devine tabul implicit, iar taburile sunt distruse)
void cleanup_browser(TBrowser *b) {
    TCelTab *sent = b->list.sentinel;

    // Parcurgem circular, de la primul tab pana inapoi la santinela
    for (TCelTab *i = sent->urm, *next = NULL; i != sent; i = next) {
        TTab *t = i->tab;
        next = i->urm;

        // Distrugem paginile implicite ramase in stive
        for (TStack ptr = t->forwardStack; ptr; ptr = ptr->urm)
            distruge_pagina(ptr->pagina);
        for (TStack ptr = t->backwardStack; ptr; ptr = ptr->urm)
            distruge_pagina(ptr->pagina);

        // Eliberam nodurile din stive
        stack_clear(&t->forwardStack);
        stack_clear(&t->backwardStack);

        // Distrugem pagina implicita
        distruge_pagina(t->currentPage);

        // Eliberam structura tabului si nodul din lista de taburi
        free(t);
        free(i);
    }

    // Eliberam nodul sentinel
    free(sent->tab);
    free(sent);
}

// Functie ajutatoare: citeste paginile din input
// si returnez vectorul + numarul lor
TPage **read_pages(int *totalPages) {
    scanf("%d\n", totalPages);

    TPage **allPages = malloc(sizeof(*allPages) * (*totalPages));
    if (!allPages) {
        *totalPages = zero;
        return NULL;
    }
    for (int i = zero; i < *totalPages; i++) {
        int id = zero;
        char url[len], desc[onethousand];
        // citesc id-ul paginii
        // (fara newline-ul de la sfarsit)
        scanf("%d\n", &id);
        fgets(url, len, stdin);
        // eliminam newline-ul de la sfarsit
        url[strcspn(url, "\n")] = zero;
        // citesc descrierea paginii
        fgets(desc, sizeof(desc), stdin);

        // alocam memorie pentru pagina curenta
        TPage *p = malloc(sizeof(*p));
        if (!p) {
            *totalPages = zero;
            return NULL;
        }
        p->id = id;
        strncpy(p->url, url, len);
        // alocam memorie pentru descrierea paginii
        p->description = malloc(strlen(desc) + 1);
        if (!p->description) {
            free(p);
            *totalPages = zero;
            return NULL;
        }
        // copiez descrierea paginii
        strcpy(p->description, desc);

        // adaug pagina in vectorul de pagini
        allPages[i] = p;
    }
    return allPages;
}

// Functie care elibereaza vectorul de pagini
void free_pages(TPage **allPages, int totalPages) {
    if (!allPages)
        return;
    for (int i = zero; i < totalPages; i++) {
        free(allPages[i]->description);
        free(allPages[i]);
    }
    free(allPages);
}
