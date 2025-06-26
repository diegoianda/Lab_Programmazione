#include <fstream>
#include <iostream>
#include "ListaAttivita.h"
#include "NcursesUI.h"

int main() {
    // Crea (o azzera) il file di log nella cartella build
    std::ofstream logFile("../build/log.txt", std::ios::trunc);
    if (!logFile.is_open()) {
        std::cerr << "Errore ad aprire il file di log\n";
        return 1;
    }

    // Salva e reindirizza cout e cerr sul file di log
    std::streambuf* coutBuf = std::cout.rdbuf(); //stampa messaggio
    std::streambuf* cerrBuf = std::cerr.rdbuf(); // stampa errore
    std::cout.rdbuf(logFile.rdbuf());
    std::cerr.rdbuf(logFile.rdbuf());

    // Crea il contenitore e lo carica da disco
    ListaAttivita lista;
    lista.caricaDaFile("../attivita.txt");
    // Avvia UI e ciclo utente
    NcursesUI ui(lista);
    ui.run();
    // Salva modifiche
    lista.salvaSuFile("../attivita.txt");

    // Ripristina cout e cerr a video
    std::cout.rdbuf(coutBuf);
    std::cerr.rdbuf(cerrBuf);

    logFile.close();

    return 0;
}
