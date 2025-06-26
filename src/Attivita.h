#ifndef ATTIVITA_H
#define ATTIVITA_H


#include <string>


class Attivita {
private:
    std::string descrizione;
    bool completata;

public:
    Attivita(const std::string& desc);
    const std::string& getDescrizione() const;
    void setDescrizione(const std::string& nuovaDescrizione);
    bool isCompletata() const;
    void setCompletata(bool c);
};


#endif
