#pragma once
#include "Note.h"
#include <random>
#include <vector>
#include <ctime>
#include <sqlite3.h>

/**
* @todo inserire la statistica dei risultati e uno storico degli esercizi fatti.
* @todo inserisci il tempo di completamento dell'esercizio e il tempo medio per nota.
* @todo inserire la statistica anche riguardante la risposta di una nota dalla nota precedente
*/

struct Request {
    int step;
    int result = 0;   // 0 = da fare, 1 = giusta, -1 = sbagliata
    time_t timestamp = 0; //< record di quando è stata data la risposta
};

// Logica dell'esercizio, indipendente da FLTK.
class Exercise {
private:
    std::vector<Request> items_;
    int current_ = 0;
    std::mt19937 rng_{ std::random_device{}() }; //random number generator
	time_t m_startTime = 0; // timestamp di inizio esercizio

public:
void generate(Clef clef, int count = 8) {
    // da 2 passi sotto la prima riga a 2 sopra la quinta
    std::uniform_int_distribution<int> d(-2, 10);
    items_.clear();
    int last = 1000;
    while ((int)items_.size() < count) {
        int s = bottomLineStep(clef) + d(rng_);
        if (s == last) continue;
        items_.push_back({s});
        last = s;
    }
    current_ = 0;
}
bool finished() const { return current_ >= (int)items_.size(); }
bool answer(int step) {
    bool rispostaGiusta = false;
	// registra il timestamp della risposta
	if (current_ == 0) m_startTime = std::time(nullptr);
	items_[current_].timestamp = std::time(nullptr);
	step == items_[current_].step ? rispostaGiusta = true : rispostaGiusta = false;
    items_[current_++].result = rispostaGiusta ? 1 : -1;
    return rispostaGiusta;
}
int current() const { return current_; }
int score() const {
    int n = 0;
    for (const auto& r : items_) n += r.result == 1;
    return n;
}
/**
* @brief calcolo del tempo medio di risposta per nota
*/
time_t tempoMedioRisposta() const {
    time_t totale = 0;
    for (int ii = 0; ii < current_; ii++) {
		totale += (items_[ii].timestamp - m_startTime);
    }
	return current_ > 0 ? ((float)totale / (float)current_)*1000 : 0;
}

const std::vector<Request>& items() const { return items_; }


//void recordDatabase(const std::string& dbPath) {
//    sqlite3* db;
//    if (sqlite3_open(dbPath.c_str(), &db) != SQLITE_OK) {
//        sqlite3_close(db);
//        throw std::runtime_error("Impossibile aprire il database");
//    }
//    const char* createTableSQL = R"(
//        CREATE TABLE IF NOT EXISTS exercise_results (
//            id INTEGER PRIMARY KEY AUTOINCREMENT,
//            step INTEGER NOT NULL,
//            result INTEGER NOT NULL,
//            timestamp INTEGER NOT NULL
//        )
//    )";
//    char* errMsg = nullptr;
//    if (sqlite3_exec(db, createTableSQL, nullptr, nullptr, &errMsg) != SQLITE_OK) {
//        std::string error = errMsg ? errMsg : "Errore sconosciuto";
//        sqlite3_free(errMsg);
//        sqlite3_close(db);
//        throw std::runtime_error("Errore nella creazione della tabella: " + error);
//    }
//    const char* insertSQL = "INSERT INTO exercise_results (step, result, timestamp) VALUES (?, ?, ?)";
//    sqlite3_stmt* stmt;
//    if (sqlite3_prepare_v2(db, insertSQL, -1, &stmt, nullptr) != SQLITE_OK) {
//        sqlite3_close(db);
//        throw std::runtime_error("Errore nella preparazione della query di inserimento");
//    }
//    for (const auto& r : items_) {
//        sqlite3_bind_int(stmt, 1, r.step);
//        sqlite3_bind_int(stmt, 2, r.result);
//        sqlite3_bind_int64(stmt, 3, static_cast<sqlite3_int64>(r.timestamp));
//        if (sqlite3_step(stmt) != SQLITE_DONE) {
//            sqlite3_finalize(stmt);
//            sqlite3_close(db);
//            throw std::runtime_error("Errore nell'inserimento dei dati");
//        }
//        sqlite3_reset(stmt);
//    }
//    sqlite3_finalize(stmt);
//    sqlite3_close(db);
//}
};
