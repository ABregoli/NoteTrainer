#include "StaffWidget.h"
#include <FL/Fl.H>
#include <FL/fl_draw.H>
#include <algorithm>
#include <cmath>

int StaffWidget::m_stepFromY(int py) const {
    int rel = (int)std::lround((m_bottomY() - py) * 2.0 / GAP);
    return bottomLineStep(m_clef) + std::clamp(rel, -4, 12);   // max 2 tagli addizionali
}

int StaffWidget::handle(int event) {
    switch (event) {
        case FL_ENTER:
        case FL_MOVE: {
            m_hover = m_stepFromY(Fl::event_y());
            redraw();
            return 1;
        }
        case FL_LEAVE: {
            m_hover.reset();
            redraw();
            return 1;
        }
        case FL_PUSH: {
            if (onPlace) onPlace(m_stepFromY(Fl::event_y()));
            return 1;
        }
        default: {
            return Fl_Widget::handle(event);
        }
    }
}

void StaffWidget::m_drawNote(int step, int cx, Fl_Color color) {
    int cy = m_yFromStep(step), rel = step - bottomLineStep(m_clef);
    fl_color(FL_BLACK);
    for (int r = -2; r >= rel; r -= 2) {           // tagli sotto
        int ly = m_yFromStep(bottomLineStep(m_clef) + r);
        fl_line(cx - 24, ly, cx + 24, ly);
    }
    for (int r = 10; r <= rel; r += 2) {           // tagli sopra
        int ly = m_yFromStep(bottomLineStep(m_clef) + r);
        fl_line(cx - 24, ly, cx + 24, ly);
    }
    fl_color(color);
    fl_pie(cx - 15, cy - GAP / 2 + 1, 30, GAP - 2, 0, 360);
}

void StaffWidget::draw() {
    fl_push_clip(x(), y(), w(), h());
    fl_rectf(x(), y(), w(), h(), FL_WHITE);

    fl_color(FL_BLACK);
    for (int i = 0; i < 5; ++i)
        fl_line(x() + 20, m_bottomY() - i * GAP, x() + w() - 20, m_bottomY() - i * GAP);

    // Fase 1: chiave indicata a testo (il simbolo arriva nella fase 2)
    fl_font(FL_HELVETICA_BOLD, 16);
    fl_draw(m_clef == Clef::Violino ? "Chiave di violino" : "Chiave di basso",
            x() + 20, y() + 28);

    int cx = x() + w() / 2;

    if (m_hover) {
        m_drawNote(*m_hover, cx, fl_rgb_color(170, 170, 170));   // anteprima
    }

    if (m_placed) {
        bool ok = *m_placed == *m_correct;
        m_drawNote(*m_placed, cx, ok ? FL_DARK_GREEN : FL_RED);
        if (!ok) m_drawNote(*m_correct, cx + 80, FL_DARK_GREEN);
    } 

    fl_pop_clip();
}
