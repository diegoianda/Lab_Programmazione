#ifndef LISTAATTIVITA_H
#define LISTAATTIVITA_H


#include <vector>
#include <string>
#include "Attivita.h"


class ListaAttivita {
private:
    std::vector<Attivita> lista; // vector ti tipi attività

public:
    void aggiungi(const std::string& descrizione);
    void completa(int index);
    int size() const;
    const Attivita& get(int index) const;

    bool caricaDaFile(const std::string& filename);
    bool salvaSuFile(const std::string& filename);

    void modificaDescrizione(int index, const std::string& nuovaDescrizione);
    void setCompletata(int index, bool completata);
    void rimuovi(int index);
};


#endif