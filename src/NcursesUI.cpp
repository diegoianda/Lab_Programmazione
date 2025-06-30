#include "NcursesUI.h"
#include <ncurses.h>
#include <cstdlib>

// Costruttore: prende un riferimento alla lista di attività
NcursesUI::NcursesUI(ListaAttivita& l) : lista(l) {}


// Mostra a schermo l’elenco delle attività e i comandi disponibili
void NcursesUI::mostraLista() const {
    clear(); // Pulisce lo schermo

    mvprintw(0, 0, "Lista Attività (completate marcate con [x]):");

    int n = lista.size();
    for (int i = 0; i < n; ++i) {
        const auto& a = lista.get(i);
        // Stampa ogni attività con indice, stato (x o spazio) e descrizione
        mvprintw(i + 1, 0, "%d. [%c] %s", i + 1, a.isCompletata() ? 'x' : ' ', a.getDescrizione().c_str());
    }

    // Stampa i comandi disponibili
    mvprintw(n + 2, 0, "Comandi:");
    mvprintw(n + 3, 0, "1 - Aggiungi attività");
    mvprintw(n + 4, 0, "2 - Completa attività");
    mvprintw(n + 5, 0, "3 - Modifica attività");
    mvprintw(n + 6, 0, "4 - Elimina attività");
    mvprintw(n + 7, 0, "5 - Esci");
    refresh(); // Aggiorna lo schermo
}


// Chiede una stringa all'utente con ncurses, mostrando un prompt
std::string NcursesUI::chiediInput(const char* prompt) const {
    echo();       // Attiva l’eco della tastiera (vengono mostrati a schermo)
    nocbreak();   // Modalità normale (non carattere per carattere)

    int riga = LINES - 2; // Riga bassa dello schermo
    mvprintw(riga, 0, "%s", prompt); // Mostra il prompt
    clrtoeol(); // Pulisce fino a fine riga

    char buf[256];
    getnstr(buf, 255); // Legge stringa (max 255 caratteri)

    noecho();    // Disattiva eco
    cbreak();    // Torna a modalità "carattere per carattere"
    return std::string(buf); // Restituisce la stringa inserita
}


// Ciclo principale dell’interfaccia testuale
    void NcursesUI::run() {
        initscr();     // Inizializza ncurses/ apre schermata
        cbreak();      // Modalità "char per char", input viene preso subito
        noecho();      // Non mostra i caratteri digitati
        keypad(stdscr, TRUE); // Abilita frecce e tasti speciali

        bool running = true;
        const std::string nomeFile = "attivita.txt";

        while (running) {
            mostraLista(); // Mostra lista e comandi

            int ch = getch(); // Aspetta un tasto
            switch (ch) {
                case '1': { // Aggiungi attività
                    std::string descrizione = chiediInput("Inserisci descrizione nuova attività: ");
                    if (!descrizione.empty()) {
                        lista.aggiungi(descrizione);
                    }
                    break;
                }
                case '2': { // Completa attività
                    std::string sidx = chiediInput("Numero attività da completare: ");
                    int idx = std::stoi(sidx) - 1;
                    //  std::stoi() (string to int) converte stringa sidx in un numero intero
                    // Sottrae 1 perché le attività nella lista sono indicizzate a partire da 0,
                    // mentre l’utente inserisce numeri da 1
                    lista.completa(idx); // setta a true
                    break;

                }
                case '3': { // Modifica attività
                    std::string sidx = chiediInput("Numero attività da modificare: ");
                    int idx = std::stoi(sidx) - 1;
                    if (idx < 0 || idx >= lista.size()) break;

                    // Chiede il tipo di modifica
                    std::string op = chiediInput("Modifica (d) descrizione, (c) stato completato, altro per annulla: ");
                    if (op == "d" || op == "D") {
                        std::string nuovaDesc = chiediInput("Nuova descrizione: ");
                        if (!nuovaDesc.empty()) {
                            lista.modificaDescrizione(idx, nuovaDesc); // Usa metodo apposito
                        }
                    } else if (op == "c" || op == "C") {
                        bool attuale = lista.get(idx).isCompletata(); // prende lo stato attuale
                        lista.setCompletata(idx, !attuale); // Inverte lo stato completato
                    }
                    break;
                }
                case '4': { // Elimina attività
                    std::string sidx = chiediInput("Numero attività da eliminare: ");
                    int idx = std::stoi(sidx) - 1;
                    lista.rimuovi(idx);
                    break;
                }
                case '5': { // Esce dal programma
                    running = false;
                    break;
                }
            }
        }

    lista.salvaSuFile(nomeFile); // Salva lista prima di uscire
    endwin(); // Chiude ncurses
}
