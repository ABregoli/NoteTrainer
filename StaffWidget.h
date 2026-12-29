#pragma once
#include "Note.h"
#include <FL/Fl_Widget.H>
#include <functional>
#include <optional>

/**
* @brief Widget FLTK per disegnare un pentagramma e le note.
*/
class StaffWidget : public Fl_Widget {
private:
    static constexpr int GAP = 24; /**< distanza tra le righe */
    int m_bottomY() const { return y() + h() / 2 + 2 * GAP; }
    int m_yFromStep(int s) const { return m_bottomY() - (s - bottomLineStep(m_clef)) * GAP / 2; }
    int m_stepFromY(int py) const;

    void m_drawNote(int step, int cx, Fl_Color color);

    Clef m_clef = Clef::Violino;
    std::optional<int> m_hover;
    std::optional<int> m_placed;
    std::optional<int> m_correct;

public:
    std::function<void(int)> onPlace; /**< passo diatonico cliccato */

    /**
    * @brief Costruttore del widget.
    * @param X Coordinata X del widget.
    * @param Y Coordinata Y del widget.
    * @param W Larghezza del widget.
    * @param H Altezza del widget.
    */
    StaffWidget(int X, int Y, int W, int H) : Fl_Widget(X, Y, W, H) {}

    /**
    * @brief Imposta la chiave per il pentagramma.
    * @param c Il tipo di chiave (Violino o Basso).
    */
    void setClef(Clef c) { m_clef = c; clearMarks(); }

    /**
    * @brief Mostra la risposta alla fine dell'esercizio.
    * @param placed Il passo posizionato dall'utente.
    * @param correct Il passo corretto.
    */
    void showAnswer(int placed, int correct) { m_placed = placed; m_correct = correct; redraw(); }

    /**
    * @brief Pulisce i marcatori e ridisegna il widget.
    */
    void clearMarks() { m_hover.reset(); m_placed.reset(); m_correct.reset(); redraw(); }

    int handle(int event) override;
    void draw() override;
};
