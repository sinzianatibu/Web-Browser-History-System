TIBU Sinziana - 313CB
Tema 1 SDA


Tema implementeaza un browser cu taburi, fiecare avand un istoric de BACK si FORWARD stocat in stive.
Toate aceste taburi sunt stocate intr-o lista dublu inlantuita circulara cu santinela. Am implementat
3 fisiere, dupa cum urmeaza: Operatiile principale (NEW_TAB, CLOSE, OPEN, NEXT, PREV, PAGE, BACKWARD,
FORWARD, PRINT, PRINT_HISTORY) sunt expuse in tema1.c si manipulate prin functiile declarate in tema1.h.
Operatiile de baza pe stiva si alte functii ajutatoare pentru implementare sunt implementate in utils.c.


Voi incepe descrierea prin a prezenta fisierul *tema1.c* si functiile pe care le-am implementat in interiorul
lui: Acest fisier se ocupa cu implementarea unor functii pentru operatiile principale pe care trebuie sa le
cream. Tot aici am facut si main-ul care se ocupa de interpretarea acestora. Functiile create sunt:

creeaza_pagina() -> se ocupa cu alocarea si initializarea unei pagini implicite (cea cu id = 0)

initializare_tab() -> se ocupa cu initializarea unui tab nou cu id-ul dat (creeaza pagina implicita cu
ajutorul apelului functiei creeaza_pagina() si initializeaza stivele backwardStack si forwardStack)

browser_tab_nou() -> se ocupa cu adaugarea unui tab nou in browser (ia ultimul id din nodul sentinel
si il incrementeaza)

initializare_browser() -> are rolul de a seta starea initiala a browserului

close_tab() -> are rolul de a inchide tabul curent, dupa urmatoarele reguli: daca e tab initial, afiseaza
eroare. Aloca apoi tabul, sterge si elibereaza toate paginile din stive (backward, forward) (si pagina
curenta, daca nu e implicita) si apoi sterge toate structurile de tip TTab si nodul din lista.

open_tab() -> are rolul de a deschide un tab si schimba b->current pe tab-ul cu id-ul specificat daca
id-ul nu exista, afiseaza eroare

shift_tab() -> are rolul de a muta tabul curent inainte sau inapoi (daca dir > 0 -> urmator, daca
dir < 0 -> precedent). Daca ajunge la santinela, sare peste ea si trece la primul sau ultimul tab
real. Practic face operatiile de next/prev, doar ca am combinat totul intr-o singura functie pentru
a fi mai usor de implementat.

open_page() -> in tab-ul curent in care ne aflam, deschide pagina cu page id-ul respectiv. Cauta in
vectorul cu toate paginile, iar daca nu exista returneaza eroare. Pune pagina veche in backwardStack,
goleste forwardStack si seteaza noua pagina ca currentPage.

move_history() -> este functia generica pentru BACKWARD/FORWARD, adica practic muta intre stivele
BACK/FORWARD folosind parametrii. Scoate facand pop o pagina din stiva (daca stiva e goala returneaza
eroare, daca nu pune pagina curenta in destinatie si actualizeaza aceasta pagina ca fiind pagina curenta).

go_backward(), go_forward() -> apeleaza move_history pe care am descris o mai devreme pentru a putea
naviga prin istoric

print_tabs() -> afiseaza toate id-urile taburilor pornind de la cel curent, traversand lista circulara
spre dreapta. Apoi pe linia urmatoare afiseaza descrierea paginii curente.

print_history() -> afiseaza istoricul complet pentru tab-ul id

main() -> aici este locul unde ne ocupam de citirea datelor si de efectuarea operatiilor propriu zise.
Incarc prima data paginile test din stdin, initializez browserul, parcurg apoi comenzile pe care
le-am de efectuat si apelez functiile corespunzatoare pentru fiecare in parte. La sfarsit, eliberez 
toata memoria care a fost alocata.


Urmeaza acum fisierul *utils.c*, care este un fisier pe care l-am creat pentru a putea avea mai putine
linii de cod in tema1.c, deoarece ar fi fost prea lung si greu de urmarit. Aici am implementat toate
functiile de care am nevoie care se ocupa de operatiile pe stiva si functiile ajutatoare pentru
anumite functii. O sa le descriu in continuare pe scurt pe fiecare dintre ele:

stack_push() -> face operatia de push pe stiva (insereaza p in varful stivei si aloca un element de
tip TCelStack)

stack_pop() -> face operatia de pop de pe stiva, adica extrage si returneaza pagina din varful stivei;
daca stiva e goala, returnez NULL

stack_clear() -> eliberez toate nodurile din stiva pe care am creat o, fara sa distrug paginile

find_current_node() -> functia care se ocupa cu cautarea in lista circulara a nodului TCelTab
corespunzator b->current

find_node_by_id() -> parcurge toata lista circulara si returneaza tab ul cu id-ul pe care il cautam
daca exista, daca nu NULL

distruge_pagina() -> elibereaza memoria intregii structuri doar daca id-ul paginii este 0, adica daca
este pagina implicita

print_forward_chain() -> am creat functia pentru afisarea stivei forward in ordine corecta

read_pages() -> functie care se ocupa cu citirea de la stdin mai intai a numarului de pagini, apoi
pentru fiecare id, url si descriere

free_pages() -> elibereaza memoria pachetelor citite

cleanup_browser() -> elibereaza toate paginile si taburile ramase in browser inainte de exit


Ultimul fisier implementat este *tema1.h*, in care am declarat toate structurile de care am nevoie
in implementarea temei si headerele tuturor functiilor pe care le-am implementat in fisierele sursa
Structurile sunt urmatoarele:

TPage -> pagina web cu id, url, description
TCelStack, TStack -> nod si pointer pentru stiva
TTab -> un tab cu id, pagina curenta si stivele backward/forward
TCelTab, TListaTab -> nod lista de tab-uri
TTabsList -> lista dublu inlantuita circulara cu sentinela
TBrowser -> browser cu tab-ul curent si lista de tab-uri


Fisierul *Makefile* este preluat din scheletele de laborator si ajustat pentru tema curenta (la care
am adaugat si flag-uri pentru warning-uri).


In concluzie, am implementat tema in 2 fisiere sursa pentru a putea separa cat mai clar logica
impelementarii functiilor principale pentru efectuarea operatiilor si logica impelementarii
functiilor auxiliare, facilitand totodata si intelegerea mai usoara si lizibilitatea codului.