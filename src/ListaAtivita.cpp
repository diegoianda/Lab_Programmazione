#include "ListaAttivita.h"
#include <fstream>

// Aggiunge una nuova attività con la descrizione specificata
void ListaAttivita::aggiungi(const std::string& descrizione) {
    lista.emplace_back(descrizione);
}

// Segna come completata l'attività all'indice specificato, se valido
void ListaAttivita::completa(int index) {
    if (index >= 0 && index < (int)lista.size()) {
        lista[index].setCompletata(true);
    }
}

// Restituisce il numero di attività nella lista
int ListaAttivita::size() const {
    return (int)lista.size();
}

// Restituisce l'attività all'indice dato (at controlla i limiti)
const Attivita& ListaAttivita::get(int index) const {
    return lista.at(index);
}

// Carica la lista attività da un file (formato: 0/1 + spazio + descrizione)
bool ListaAttivita::caricaDaFile(const std::string& filename) {
    lista.clear();             // svuota lista prima di caricare
    std::ifstream in(filename);
    if (!in.is_open()) return false;

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        bool completed = false;
        // Controlla se la riga inizia con '1 ' (completata) o '0 ' (non completata)
        if (line[0] == '1' && line.size() > 2) {
            completed = true;
            line = line.substr(2);  // rimuove il prefisso "1 "
        } else if (line[0] == '0' && line.size() > 2) {
            completed = false;
            line = line.substr(2);  // rimuove il prefisso "0 "
        } else {
            continue;  // formato errato, salta riga
        }
        lista.emplace_back(line);         // aggiunge nuova attività con descrizione
        lista.back().setCompletata(completed); // imposta stato completato
    }
    return true;
}

// Salva la lista attività su file nel formato 0/1 + spazio + descrizione
bool ListaAttivita::salvaSuFile(const std::string& filename) {
    std::ofstream out(filename);
    if (!out.is_open()) return false;
    for (const auto& a : lista) {
        out << (a.isCompletata() ? '1' : '0') << " " << a.getDescrizione() << "\n";
    }
    return true;
}

// Modifica la descrizione dell'attività all'indice specificato, se valido
void ListaAttivita::modificaDescrizione(int index, const std::string& nuovaDescrizione) {
    if (index >= 0 && index < (int)lista.size()) {
        lista[index].setDescrizione(nuovaDescrizione);
    }
}

// Imposta lo stato completato (true/false) dell'attività all'indice specificato
void ListaAttivita::setCompletata(int index, bool completata) {
    if (index >= 0 && index < (int)lista.size()) {
        lista[index].setCompletata(completata);
    }
}

// Rimuove l'attività all'indice specificato dalla lista
void ListaAttivita::rimuovi(int index) {
    if (index >= 0 && index < (int)lista.size()) {
        lista.erase(lista.begin() + index);
    }
}
