#pragma once
#include <string>

// Una nota e' un "passo diatonico": ottava*7 + indice (Do=0 ... Si=6).
// Do4 (do centrale) = 28.
enum class Clef { Violino, Basso };

// Nota sulla prima riga (quella in basso): Mi4 in violino, Sol2 in basso.
inline int bottomLineStep(Clef c) { return c == Clef::Violino ? 30 : 18; }

inline std::string noteName(int step) {
    static const char* n[] = {"Do", "Re", "Mi", "Fa", "Sol", "La", "Si"};
    return std::string(n[step % 7]) + std::to_string(step / 7);
}
