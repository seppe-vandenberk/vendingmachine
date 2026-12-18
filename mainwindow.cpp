#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "AchtergrondMuziek.h"
#include "AutomaatOntwerp.h"
#include "BetaalController.h"
#include "QtAchtergrondSpeler.h"
#include "BetalingGeluiden.h"
#include "ConfiguratorPanel.h"
#include "MachineView.h"
#include "QtGeluidSpeler.h"
#include "SimulatieTerminal.h"
#include "Voorbeeldontwerpen.h"

#include <QCheckBox>
#include <QHBoxLayout>
#include <QStatusBar>
#include <QTabWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_ui(std::make_unique<Ui::MainWindow>())
    , m_geluidSpeler(std::make_unique<QtGeluidSpeler>())
    , m_betalingGeluiden(std::make_unique<BetalingGeluiden>(*m_geluidSpeler))
    , m_terminal(std::make_unique<SimulatieTerminal>())
    , m_muziek(std::make_unique<AchtergrondMuziek>())
    , m_muziekSpeler(std::make_unique<QtAchtergrondSpeler>())
{
    m_ui->setupUi(this);
    setWindowTitle(tr("Vending machine – configurator"));
    resize(1320, 820);

    auto *layout = new QHBoxLayout(m_ui->centralwidget);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(12);

    m_configurator = new ConfiguratorPanel(m_ui->centralwidget);
    m_tabs = new QTabWidget(m_ui->centralwidget);
    layout->addWidget(m_configurator);
    layout->addWidget(m_tabs, 1);

    voegAutomaatToe(Voorbeeldontwerpen::snoepautomaat());
    voegAutomaatToe(Voorbeeldontwerpen::drankautomaat());
    voegAutomaatToe(Voorbeeldontwerpen::koffieautomaat());

    connect(m_tabs, &QTabWidget::currentChanged, this, &MainWindow::toonInConfigurator);
    toonInConfigurator(m_tabs->currentIndex());

    maakMuziekschakelaar();
}

void MainWindow::maakMuziekschakelaar()
{
    auto *schakelaar = new QCheckBox(tr("Achtergrondmuziek"), this);
    connect(schakelaar, &QCheckBox::toggled, this, [this](bool aan) {
        if (aan)
            m_muziekSpeler->start(*m_muziek);
        else
            m_muziekSpeler->stop();
    });
    statusBar()->addPermanentWidget(schakelaar);
    schakelaar->setChecked(true); // start meteen, heel zachtjes
}

MainWindow::~MainWindow()
{
    // Eerst de widgets opruimen: ze melden zich af bij de ontwerpen, die pas
    // daarna (als datamembers) verdwijnen.
    const std::unique_ptr<QWidget> widgets(takeCentralWidget());
}

void MainWindow::voegAutomaatToe(std::unique_ptr<AutomaatOntwerp> ontwerp)
{
    auto *view = new MachineView(*ontwerp, m_tabs);
    m_ontwerpen.push_back(std::move(ontwerp));
    m_views.push_back(view);

    // Betaalzone (munten, biljetten, contactloos) → echte betaling met geluid (kind van de view).
    new BetaalController(*view, *m_terminal, *m_betalingGeluiden);

    werkTabTitelBij(m_tabs->addTab(view, QString()));
    connect(view, &MachineView::ontwerpGewijzigd, this,
            [this, view] { werkTabTitelBij(m_tabs->indexOf(view)); });
}

void MainWindow::toonInConfigurator(int tabIndex)
{
    if (tabIndex < 0 || tabIndex >= static_cast<int>(m_views.size())) {
        m_configurator->setOntwerp(nullptr);
        return;
    }
    m_configurator->setOntwerp(&m_views[static_cast<std::size_t>(tabIndex)]->getOntwerp());
}

void MainWindow::werkTabTitelBij(int tabIndex)
{
    if (tabIndex < 0 || tabIndex >= static_cast<int>(m_views.size()))
        return;
    QString naam = QString::fromStdString(m_views[static_cast<std::size_t>(tabIndex)]
                                              ->getOntwerp().getNaam()).trimmed();
    naam.replace(QLatin1Char('&'), QStringLiteral("&&")); // geen sneltoets-teken
    m_tabs->setTabText(tabIndex, naam);
}
