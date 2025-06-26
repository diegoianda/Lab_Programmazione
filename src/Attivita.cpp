#include "Attivita.h"

// Costruttore: inizializza l'attività con una descrizione e impostata come non completata
Attivita::Attivita(const std::string& desc) : descrizione(desc), completata(false) {}

// Restituisce la descrizione dell'attività (come riferimento costante)
const std::string& Attivita::getDescrizione() const {
    return descrizione;
}

// Imposta una nuova descrizione all'attività
void Attivita::setDescrizione(const std::string& nuovaDescrizione) {
    descrizione = nuovaDescrizione;
}

// Restituisce se l'attività è completata (true/false)
bool Attivita::isCompletata() const {
    return completata;
}

// Imposta lo stato completato dell'attività
void Attivita::setCompletata(bool c) {
    completata = c;
}
