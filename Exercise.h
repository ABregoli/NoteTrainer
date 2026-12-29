#pragma once
#include "Note.h"
#include <random>
#include <vector>
#include <ctime>
#include <sqlite3.h>

/**
* @brief Struttura per registrare un singolo tentativo di risposta.
*/
typedef struct Request {
    int step;
    int result; /**< 0 = da fare, 1 = giusta, -1 = sbagliata */
    time_t timestamp; /**< Record di quando è stata data la risposta */
} Request;

/**
* @brief Struttura per registrare una singola nota e la sua risposta precedente.
*/
typedef struct PreviousNoteStats {
    int step;              /**< Passo della nota */
    int previousStep;      /**< Passo della nota precedente (o -1 se prima nota) */
    int correctCount;      /**< Numero di risposte corrette per questa nota */
    int totalAttempts;     /**< Numero totale di tentativi per questa nota */
} PreviousNoteStats;

/**
* @brief Esercizio di training sul pentagramma, indipendente da FLTK.
*/
class Exercise {
private:
    std::vector<Request> m_items;
    int m_current = 0;
    std::mt19937 m_rng;
    time_t m_startTime = 0; /**< Timestamp di inizio esercizio */
    time_t m_endTime = 0;   /**< Timestamp di fine esercizio */

    // Statistiche per il tempo di completamento
    time_t m_totalTime = 0;           /**< Tempo totale per completare tutti gli esercizi */
    int m_completedExercises = 0;     /**< Numero di esercizi completati */

    // Statistiche per la risposta dalla nota precedente
    std::vector<PreviousNoteStats> m_previousStats;

public:
    /**
    * @brief Genera un nuovo esercizio con le note specificate.
    * @param clef La chiave da usare (Violino o Basso).
    * @param count Il numero di note da generare (default 8).
    */
    void generate(Clef clef, int count = 8) {
        // da 2 passi sotto la prima riga a 2 sopra la quarta
        std::uniform_int_distribution<int> d(-2, 10);
        m_items.clear();
        int last = 1000;
        while ((int)m_items.size() < count) {
            int s = bottomLineStep(clef) + d(m_rng);
            if (s == last) continue;
            m_items.push_back({s});
            last = s;
        }
        m_current = 0;
        m_startTime = std::time(nullptr);
    }

    /**
    * @brief Controlla se l'esercizio è finito.
    * @return true se tutti gli items sono stati processati.
    */
    bool finished() const { return m_current >= (int)m_items.size(); }

    /**
    * @brief Gestisce una risposta all'esercizio.
    * @param step Il passo corrispondente alla nota selezionata.
    * @return true se la risposta è corretta, false altrimenti.
    */
    bool answer(int step) {
        bool rispostaGiusta = false;

        // registra il timestamp della risposta
        if (m_current == 0) m_startTime = std::time(nullptr);
        m_items[m_current].timestamp = std::time(nullptr);
        if (step == m_items[m_current].step) {
            rispostaGiusta = true;
        } else {
            rispostaGiusta = false;
        }
        m_items[m_current++].result = rispostaGiusta ? 1 : -1;
        return rispostaGiusta;
    }

    /**
    * @brief Segna l'ultima risposta e registra la statistica.
    * @param step Il passo corrispondente alla nota selezionata.
    * @return true se la risposta è corretta, false altrimenti.
    */
    bool finalAnswer(int step) {
        bool rispostaGiusta = false;

        if (m_current == 0) m_startTime = std::time(nullptr);
        m_items[m_current].timestamp = std::time(nullptr);
        if (step == m_items[m_current].step) {
            rispostaGiusta = true;
        } else {
            rispostaGiusta = false;
        }
        m_items[m_current++].result = rispostaGiusta ? 1 : -1;
        return rispostaGiusta;
    }

    /**
    * @brief Chiude l'esercizio e registra le statistiche.
    */
    void close() {
        m_endTime = std::time(nullptr);
        m_completedExercises++;
        // Aggiorna il tempo medio di completamento
        m_totalTime += (m_endTime - m_startTime);
        // Aggiorna le statistiche per la risposta dalla nota precedente
        updatePreviousStats();
    }

    /**
    * @brief Restituisce l'indice corrente dell'esercizio.
    * @return L'indice corrente.
    */
    int current() const { return m_current; }

    /**
    * @brief Calcola il punteggio dell'esercizio.
    * @return Il numero di risposte corrette.
    */
    int score() const {
        int n = 0;
        for (const auto& r : m_items) {
            if (r.result == 1) {
                n += 1;
            }
        }
        return n;
    }

    /**
    * @brief Calcola il tempo medio di risposta per nota.
    * @return Il tempo medio in millisecondi.
    */
    time_t tempoMedioRisposta() const {
        if (m_current == 0) return 0;
        time_t totale = 0;
        for (int ii = 0; ii < m_current; ii++) {
            totale += (m_items[ii].timestamp - m_startTime);
        }
        return ((float)totale / (float)m_current) * 1000;
    }

    /**
    * @brief Restituisce il tempo medio di completamento di tutti gli esercizi.
    * @return Il tempo medio in secondi.
    */
    time_t tempoMedioCompletamento() const {
        if (m_completedExercises == 0) return 0;
        return m_totalTime / m_completedExercises;
    }

    /**
    * @brief Restituisce il tempo di completamento dell'ultimo esercizio.
    * @return Il tempo in secondi.
    */
    time_t tempoUltimoCompletamento() const {
        if (m_startTime == 0 || m_endTime == 0) return 0;
        return m_endTime - m_startTime;
    }

    /**
    * @brief Restituisce la lista di tutti gli items.
    * @return La lista di items.
    */
    const std::vector<Request>& items() const { return m_items; }

    /**
    * @brief Restituisce la statistica delle risposte per la nota precedente.
    * @return La lista di statistiche.
    */
    const std::vector<PreviousNoteStats>& previousStats() const { return m_previousStats; }

private:
    /**
    * @brief Aggiorna le statistiche per la risposta dalla nota precedente.
    */
    void updatePreviousStats() {
        m_previousStats.clear();
        for (int i = 1; i < m_current; i++) {
            int step = m_items[i].step;
            int previousStep = m_items[i - 1].step;
            bool found = false;
            for (auto& stat : m_previousStats) {
                if (stat.step == step && stat.previousStep == previousStep) {
                    stat.totalAttempts++;
                    if (m_items[i].result == 1) {
                        stat.correctCount++;
                    }
                    found = true;
                    break;
                }
            }
            if (!found) {
                m_previousStats.push_back({step, previousStep, m_items[i].result == 1 ? 1 : 0, 1});
            }
        }
    }
};
