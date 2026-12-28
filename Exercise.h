#pragma once
#include "Note.h"
#include <random>
#include <vector>

struct Request {
    int step;
    int result = 0;   // 0 = da fare, 1 = giusta, -1 = sbagliata
};

// Logica dell'esercizio, indipendente da FLTK.
class Exercise {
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
        bool ok = step == items_[current_].step;
        items_[current_++].result = ok ? 1 : -1;
        return ok;
    }
    int current() const { return current_; }
    int score() const {
        int n = 0;
        for (const auto& r : items_) n += r.result == 1;
        return n;
    }
    const std::vector<Request>& items() const { return items_; }
private:
    std::vector<Request> items_;
    int current_ = 0;
    std::mt19937 rng_{std::random_device{}()};
};
