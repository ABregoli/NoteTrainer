#pragma once
#include "Note.h"
#include <FL/Fl_Widget.H>
#include <functional>
#include <optional>

class StaffWidget : public Fl_Widget {
public:
    StaffWidget(int X, int Y, int W, int H) : Fl_Widget(X, Y, W, H) {}
    std::function<void(int)> onPlace;              // passo diatonico cliccato

    void setClef(Clef c) { clef_ = c; clearMarks(); }
    void showAnswer(int placed, int correct) { placed_ = placed; correct_ = correct; redraw(); }
    void clearMarks() { placed_.reset(); correct_.reset(); redraw(); }

    int handle(int event) override;
    void draw() override;
private:
    static constexpr int GAP = 24;                 // distanza tra le righe
    int bottomY() const { return y() + h() / 2 + 2 * GAP; }
    int yFromStep(int s) const { return bottomY() - (s - bottomLineStep(clef_)) * GAP / 2; }
    int stepFromY(int py) const;
    void drawNote(int step, int cx, Fl_Color color);

    Clef clef_ = Clef::Violino;
    std::optional<int> hover_, placed_, correct_;
};
