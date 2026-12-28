#include "Exercise.h"
#include "StaffWidget.h"
#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Browser.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Double_Window.H>
#include <format>

class MainWindow : public Fl_Double_Window {
public:
    MainWindow() : Fl_Double_Window(900, 560, "Note Trainer") {
        clef_ = new Fl_Choice(70, 10, 140, 30, "Chiave:");
        clef_->add("Violino");
        clef_->add("Basso");
        clef_->value(0);
        clef_->callback([](Fl_Widget*, void* p) { static_cast<MainWindow*>(p)->restart(); }, this);

        auto* btn = new Fl_Button(230, 10, 150, 30, "Nuovo esercizio");
        btn->callback([](Fl_Widget*, void* p) { static_cast<MainWindow*>(p)->restart(); }, this);

        score_ = new Fl_Box(690, 5, 200, 30);
        m_tempo = new Fl_Box(690, 20, 200, 30);

        static const int cols[] = {40, 90, 0};
        table_ = new Fl_Browser(10, 50, 220, 450);
        table_->column_widths(cols);
        table_->column_char('\t');
        table_->textsize(18);

        staff_ = new StaffWidget(240, 50, 650, 450);
        staff_->onPlace = [this](int s) { place(s); };

        msg_ = new Fl_Box(FL_DOWN_BOX, 10, 510, 880, 40, "");
        msg_->labelsize(18);

        end();
        resizable(staff_);
        size_range(700, 450);
        restart();
    }
private:
    void restart() {
        Clef c = clef_->value() == 0 ? Clef::Violino : Clef::Basso;
        staff_->setClef(c);
        ex_.generate(c);
        msg_->copy_label("Clicca sul pentagramma per posizionare la nota richiesta");
        refresh();
    }
    void place(int step) {
        if (ex_.finished()) return;
        int correct = ex_.items()[ex_.current()].step;
        bool ok = ex_.answer(step);
        staff_->showAnswer(step, correct);
        std::string m = ok ? "Giusto!" : "Sbagliato: hai messo " + noteName(step)
                                         + ", era " + noteName(correct);
        if (ex_.finished()) m += "  -  Esercizio finito";
        msg_->copy_label(m.c_str());
        refresh();
    }
    void refresh() {
        table_->clear();
        table_->add("@bN.\t@bNota\t@bEsito");
        const auto& v = ex_.items();
        for (int i = 0; i < (int)v.size(); ++i) {
            // le note future restano nascoste
            std::string name = i <= ex_.current() ? noteName(v[i].step) : "?";
            const char* res = v[i].result > 0 ? "OK" : v[i].result < 0 ? "Errore"
                              : i == ex_.current() ? "<--" : "";
            table_->add((std::to_string(i + 1) + "\t" + name + "\t" + res).c_str());
        }
        if (!ex_.finished()) table_->select(ex_.current() + 2);   // riga 1 = intestazione
        std::string s = "Punti: " + std::to_string(ex_.score()) + " / " + std::to_string(v.size());
        score_->copy_label(s.c_str());
		//s = "Tempo medio di risposta: " + std::to_string((float)ex_.tempoMedioRisposta() / 1000.0) + " sec";
        s = "Tempo medio di risposta: " + std::format("{:.2f}", ((float)ex_.tempoMedioRisposta() / 1000.0)) + " sec";
        m_tempo->copy_label(s.c_str());
    }

    Exercise ex_;
    Fl_Choice* clef_;
    Fl_Box *score_, *msg_, *m_tempo;
    Fl_Browser* table_;
    StaffWidget* staff_;
};

int main(int argc, char** argv) {
    Fl::scheme("AB_Modern");
    
    MainWindow win;
    win.show(argc, argv);
    return Fl::run();
}
