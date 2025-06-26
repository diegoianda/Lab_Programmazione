#ifndef NCURSESUI_H
#define NCURSESUI_H


#include "ListaAttivita.h"


class NcursesUI {
private:
    ListaAttivita& lista;

    void mostraLista() const;
    std::string chiediInput(const char* prompt) const;

public:
    NcursesUI(ListaAttivita& l);
    void run();
};


#endif
