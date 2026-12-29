#include "Exercise.h"
#include "StaffWidget.h"
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Browser.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Double_Window.H>
#include <format>

/**
* @brief Finestra principale dell'applicazione.
*/
class MainWindow : public Fl_Double_Window {
private:
    Exercise m_ex;
    Fl_Choice* m_clef;
    Fl_Box* m_score;
    Fl_Box* m_msg;
    Fl_Box* m_m_tempo;
    Fl_Browser* m_table;
    StaffWidget* m_staff;

public:
    /**
    * @brief Costruttore della finestra principale.
    * @param argc Numero di argomenti.
    * @param argv Vettore di argomenti.
    */
    MainWindow() : Fl_Double_Window(900, 560, "Note Trainer") {
        m_clef = new Fl_Choice(70, 10, 140, 30, "Chiave:");
        m_clef->add("Violino");
        m_clef->add("Basso");
        m_clef->value(0);
        m_clef->callback([](Fl_Widget*, void* p) { static_cast<MainWindow*>(p)->restart(); }, this);

        Fl_Button* btn = new Fl_Button(230, 10, 150, 30, "Nuovo esercizio");
        btn->callback([](Fl_Widget*, void* p) { static_cast<MainWindow*>(p)->restart(); }, this);

        m_score = new Fl_Box(690, 5, 200, 30);
        m_m_tempo = new Fl_Box(690, 20, 200, 30);

        static const int cols[] = {40, 90, 0};
        m_table = new Fl_Browser(10, 50, 220, 450);
        m_table->column_widths(cols);
        m_table->column_char('\t');
        m_table->textsize(18);

        m_staff = new StaffWidget(240, 50, 650, 450);
        m_staff->onPlace = [this](int s) { place(s); };

        m_msg = new Fl_Box(FL_DOWN_BOX, 10, 510, 880, 40, "");
        m_msg->labelsize(18);

        end();
        resizable(m_staff);
        size_range(700, 450);
        restart();
    }

    /**
    * @brief Chiude l'esercizio e aggiorna le statistiche.
    */
    void closeExercise() {
        m_ex.close();
        refresh();
    }

private:
    void restart() {
        Clef c = m_clef->value() == 0 ? Clef::Violino : Clef::Basso;
        m_staff->setClef(c);
        m_ex.generate(c);
        m_msg->copy_label("Clicca sul pentagramma per posizionare la nota richiesta");
        refresh();
    }

    void place(int step) {
        if (m_ex.finished()) return;
        int correct = m_ex.items()[m_ex.current()].step;
        bool ok = m_ex.answer(step);
        m_staff->showAnswer(step, correct);
        std::string m = ok ? "Giusto!" : "Sbagliato: hai messo " + noteName(step)
                                         + ", era " + noteName(correct);
        if (m_ex.finished()) {
            m += "  -  Esercizio finito";
            m_ex.close();
        }
        m_msg->copy_label(m.c_str());
        refresh();
    }

    void refresh() {
        m_table->clear();
        m_table->add("@bN.\t@bNota\t@bEsito");
        const auto& v = m_ex.items();
        for (int i = 0; i < (int)v.size(); ++i) {
            // le note future restano nascoste
            std::string name = i <= m_ex.current() ? noteName(v[i].step) : "?";
            const char* res = v[i].result > 0 ? "OK" : v[i].result < 0 ? "Errore"
                              : i == m_ex.current() ? "<--" : "";
            m_table->add((std::to_string(i + 1) + "\t" + name + "\t" + res).c_str());
        }
        if (!m_ex.finished()) m_table->select(m_ex.current() + 2);   // riga 1 = intestazione
        std::string s = "Punti: " + std::to_string(m_ex.score()) + " / " + std::to_string(v.size());
        m_score->copy_label(s.c_str());
        s = "Tempo medio di risposta: " + std::format("{:.2f}", ((float)m_ex.tempoMedioRisposta() / 1000.0)) + " sec";
        m_m_tempo->copy_label(s.c_str());
    }
};

int main(int argc, char** argv) {
    Fl::scheme("AB_Modern");
    
    MainWindow win;
    win.show(argc, argv);
    return Fl::run();
}
