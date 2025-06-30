    #ifndef NCURSESUI_H
    #define NCURSESUI_H


    #include "ListaAttivita.h"


    class NcursesUI {
    private:
        ListaAttivita& lista;

        void mostraLista() const; // disegna la lista e i comandi sullo schermo.
        std::string chiediInput(const char* prompt) const; // stampa un prompt e legge l’input dell’utente

    public:
        NcursesUI(ListaAttivita& l); // costruttore
        void run();
    };


    #endif
