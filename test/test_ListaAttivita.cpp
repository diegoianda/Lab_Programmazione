#include <gtest/gtest.h>
#include "ListaAttivita.h"
#include <fstream>
#include <cstdio> // per std::remove, serve a cancellare file

// Test che verifica l'aggiunta di una nuova attività alla lista
TEST(ListaAttivitaTest, AggiuntaAttivita) {
    ListaAttivita lista;
    lista.aggiungi("Studiare C++");                  // Aggiunge attività "Studiare C++"
    ASSERT_EQ(lista.size(), 1);                       // Controlla che la lista abbia 1 elemento
    EXPECT_EQ(lista.get(0).getDescrizione(), "Studiare C++");  // Controlla descrizione
    EXPECT_FALSE(lista.get(0).isCompletata());        // Controlla che l’attività non sia completata
}

// Test che verifica il metodo completa (imposta completata a true)
TEST(ListaAttivitaTest, CompletaAttivita) {
    ListaAttivita lista;
    lista.aggiungi("Fare esercizio");  // Aggiunge attività
    lista.completa(0);                 // Marca come completata la prima attività
    EXPECT_TRUE(lista.get(0).isCompletata());  // Controlla che sia completata
}

// Test che verifica la modifica della descrizione di un'attività
TEST(ListaAttivitaTest, ModificaDescrizione) {
    ListaAttivita lista;
    lista.aggiungi("Vecchia descrizione");            // Aggiunge attività
    lista.modificaDescrizione(0, "Nuova descrizione"); // Modifica descrizione dell’attività 0
    EXPECT_EQ(lista.get(0).getDescrizione(), "Nuova descrizione"); // Controlla la modifica
}

// Test che verifica il setter per lo stato completata
TEST(ListaAttivitaTest, SetCompletata) {
    ListaAttivita lista;
    lista.aggiungi("Attività");              // Aggiunge attività
    lista.setCompletata(0, true);             // Imposta completata a true
    EXPECT_TRUE(lista.get(0).isCompletata()); // Verifica stato
    lista.setCompletata(0, false);            // Imposta completata a false
    EXPECT_FALSE(lista.get(0).isCompletata());// Verifica stato
}

// Test che verifica la rimozione di un’attività dalla lista
TEST(ListaAttivitaTest, RimuoviAttivita) {
    ListaAttivita lista;
    lista.aggiungi("Task 1");  // Aggiunge due attività
    lista.aggiungi("Task 2");
    lista.rimuovi(0);          // Rimuove la prima attività
    ASSERT_EQ(lista.size(), 1);  // Verifica che ora ci sia solo una attività
    EXPECT_EQ(lista.get(0).getDescrizione(), "Task 2"); // Verifica che la rimanente sia "Task 2"
}

// Test che verifica il salvataggio su file e il caricamento da file
TEST(ListaAttivitaTest, SalvaESuFileELeggi) {
    ListaAttivita lista1;
    lista1.aggiungi("Compito 1");
    lista1.aggiungi("Compito 2");
    lista1.setCompletata(0, true);            // Imposta completata la prima attività

    std::string filename = "test_attivita.txt";
    ASSERT_TRUE(lista1.salvaSuFile(filename)); // Salva su file e verifica successo

    ListaAttivita lista2;
    ASSERT_TRUE(lista2.caricaDaFile(filename)); // Carica da file e verifica successo

    ASSERT_EQ(lista2.size(), 2);                 // Verifica numero attività caricate
    EXPECT_TRUE(lista2.get(0).isCompletata());  // Verifica stato completamento primo task
    EXPECT_FALSE(lista2.get(1).isCompletata()); // Verifica stato completamento secondo task
    EXPECT_EQ(lista2.get(1).getDescrizione(), "Compito 2"); // Verifica descrizione

    std::remove(filename.c_str());  // Rimuove il file di test per pulizia
}
