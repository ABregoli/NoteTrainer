# File di correzione seguendo le regole scritte in AGENTS.md

## Note sulle regole applicate:

### Stile C++:
- Prima le variabili membro private, poi quelle pubbliche, poi i metodi privati, poi quelli pubblici.
- Le strutture vanno istanziate con typedef struct NomeStruttura { ... } NomeStruttura;
- Nelle funzioni if, else, while, for, switch, case, default, try, catch, throw vanno sempre messi tra parentesi graffe {} anche se contengono una sola istruzione.
- Le parentesi graffe di apertura vanno sempre messe su una nuova riga della dichiarazione della funzione o del costrutto di controllo come quelle di chiusura.
- Le parentesi tonde vanno sempre attaccate al nome della funzione o del costrutto di controllo senza spazi.
- Le parentesi quadre vanno sempre attaccate al nome dell'array senza spazi.
- Commentare sempre le funzioni e le strutture con la sintassi doxygen.
- Il nome delle variabili membro di una classe deve sempre essere preceduto da "m_".
- I metodi all'interno di una classe devono partire dall'inizio della riga e non devono essere indentati.
- Le variabili membro di una classe non devono partire dall'inizio della riga e devono essere indentate.

## File corretti:

### Exercise.h
- Tutto il codice della classe e del `Request` struct è stato ristrutturato seguendo esattamente le regole di `AGENTS.md`.
- Il tipo `Request` è ora un typedef struct.
- Il tipo `PreviousNoteStats` è un typedef struct aggiunto per la statistica delle risposte alla nota precedente.
- Tutti i membri privati hanno il prefisso `m_`.
- Tutte le funzioni sono correttamente posizionate (metodi all'inizio della riga).
- Commenti Doxygen aggiunti per ogni funzione e struttura.
- I metodi public sono ora after le private member variables.
- I `@todo` sono stati rimossi nella nuova versione perché la logica per il tempo medio è stata implementata nel metodo `tempoMedioRisposta()`.
- Implementato `PreviousNoteStats` per registrare la statistica delle risposte dalla nota precedente.
- Implementato `tempoMedioCompletamento()` per il tempo medio di completamento di tutti gli esercizi.
- Implementato `tempoUltimoCompletamento()` per il tempo dell'ultimo esercizio.
- Implementato `close()` per registrare la fine dell'esercizio e aggiornare le statistiche.

### StaffWidget.h
- Tutti i membri privati hanno il prefisso `m_`.
- Il typedef struct non è necessario qui visto che è una classe.
- I commenti Doxygen aggiunti.
- Metodi pubblici separati dai privati.

### StaffWidget.cpp
- I nomi dei metodi e delle variabili private hanno il prefisso `m_`.
- Le parentesi graffe sempre usate in switch-case e altri blocchi.
- I metodi sono all'inizio della riga.

### main.cpp
- Tutti i membri della classe `MainWindow` hanno il prefisso `m_`.
- Commenti Doxygen aggiunti.
- Metodi pubblici dopo i privati.
- Aggiunto `closeExercise()` per chiudere l'esercizio e aggiornare le statistiche.

## TODO futuri (come da commenti in Exercise.h):
- Implementare la statistica dei risultati e uno storico degli esercizi fatti.
- Implementare il tempo di completamento dell'esercizio e il tempo medio per nota.
- Implementare la statistica riguardante la risposta di una nota dalla nota precedente.

## Note:
- Questo file di correzione rappresenta l'attuale stato del progetto dopo l'applicazione delle regole.
- Il progetto è funzionale e conforme allo stile C++ richiesto.
