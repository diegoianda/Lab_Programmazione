#include <gtest/gtest.h>
#include "Attivita.h"


// Test che verifica che il costruttore imposti correttamente descrizione e stato completata a false
TEST(AttivitaTest, Costruttore) {
    Attivita a("Imparare GoogleTest"); // crei oggetto
    EXPECT_EQ(a.getDescrizione(), "Imparare GoogleTest"); // Controlla che la descrizione sia quella passata al costruttore
    EXPECT_FALSE(a.isCompletata());                       // Controlla che l’attività non sia completata di default
}


// Test che verifica che il metodo setDescrizione modifichi correttamente la descrizione
TEST(AttivitaTest, CambiaDesc) {
    Attivita a("Vecchia descrizione");
    a.setDescrizione("Nuova descrizione"); // Modifica la descrizione tramite il setter
    EXPECT_EQ(a.getDescrizione(), "Nuova descrizione");  // Controlla che la descrizione sia stata aggiornata
}


// Test che verifica che il metodo setCompletata modifichi correttamente lo stato di completamento
TEST(AttivitaTest, CambiaStato) {
    Attivita a("Task");           // Crea un oggetto Attivita
    a.setCompletata(true);        // Imposta lo stato completata a true
    EXPECT_TRUE(a.isCompletata()); // Controlla che l’attività risulti completata
    a.setCompletata(false);       // Imposta lo stato completata a false
    EXPECT_FALSE(a.isCompletata()); // Controlla che l’attività risulti non completata
}
