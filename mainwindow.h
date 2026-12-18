#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <memory>
#include <vector>

class AchtergrondMuziek;
class AutomaatOntwerp;
class BetalingGeluiden;
class QtAchtergrondSpeler;
class ConfiguratorPanel;
class QtGeluidSpeler;
class SimulatieTerminal;
class MachineView;
class QTabWidget;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

// UI – hoofdvenster: links de configurator, rechts de automaten in tabbladen.
// Eigenaar van de automaatontwerpen; de widgets tonen en wijzigen ze enkel.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    void voegAutomaatToe(std::unique_ptr<AutomaatOntwerp> ontwerp);
    void toonInConfigurator(int tabIndex);
    void werkTabTitelBij(int tabIndex);
    void maakMuziekbediening();

    std::unique_ptr<Ui::MainWindow> m_ui;

    // Betalen (team A): gedeeld door alle automaten. Moeten langer leven dan
    // de BetaalControllers (kinderen van de views).
    std::unique_ptr<QtGeluidSpeler> m_geluidSpeler;
    std::unique_ptr<BetalingGeluiden> m_betalingGeluiden;
    std::unique_ptr<SimulatieTerminal> m_terminal;

    // Zachte achtergrondmuziek in een lus; aan/uit en intensiteit via de statusbalk.
    std::unique_ptr<AchtergrondMuziek> m_muziek;
    std::unique_ptr<QtAchtergrondSpeler> m_muziekSpeler;

    std::vector<std::unique_ptr<AutomaatOntwerp>> m_ontwerpen;
    std::vector<MachineView *> m_views; // niet-eigenaar: Qt ruimt de widgets op
    ConfiguratorPanel *m_configurator = nullptr;
    QTabWidget *m_tabs = nullptr;
};

#endif // MAINWINDOW_H
