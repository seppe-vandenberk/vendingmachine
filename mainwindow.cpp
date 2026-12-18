#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include "MachineView.h"

#include <QStringList>
#include <QTabWidget>
#include <QVBoxLayout>

namespace {

// DEMO-data om het template te kunnen bekijken.
// Vervangen door echte gegevens uit het domein zodra die klassen bestaan.
void vulDemo(MachineView *view, const MachineConfig &config, const QStringList &producten,
             int basisPrijsCent)
{
    const int capaciteit = 8;
    int i = 0;
    for (int r = 0; r < config.rijen; ++r) {
        for (int k = 0; k < config.kolommen; ++k, ++i) {
            const QString code = QString(QChar(u'A' + r)) + QString::number(k + 1);
            const QString product = i < producten.size() ? producten.at(i) : QString();
            const int voorraad = (i == 2) ? 0 : capaciteit - (i % 4); // vak 3 uitverkocht
            view->setVak(code, product, basisPrijsCent + (i % 4) * 20, voorraad, capaciteit);
        }
    }
    view->setBuisje(5, 20);
    view->setBuisje(10, 18);
    view->setBuisje(20, 15);
    view->setBuisje(50, 12);
    view->setBuisje(100, 10);
    view->setBuisje(200, 6);
    view->setKassa(4350);
    view->voegLogToe(QStringLiteral("2026-12-18 09:12  INFO   Automaat opgestart"));
    view->voegLogToe(QStringLiteral("2026-12-18 10:47  FOUT   E01 Vak A3: uitgifte geblokkeerd"));
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle(tr("Vending machine"));
    resize(1000, 800);

    auto *tabs = new QTabWidget;
    auto *layout = new QVBoxLayout(ui->centralwidget);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->addWidget(tabs);

    const MachineConfig snoep{tr("Snoepautomaat"), QColor(0xc0392b), 4, 4, false};
    const MachineConfig drank{tr("Drankautomaat"), QColor(0x1f6fb2), 3, 4, false};
    const MachineConfig koffie{tr("Koffieautomaat"), QColor(0x6b4226), 2, 3, true};

    auto *snoepView = new MachineView(snoep);
    vulDemo(snoepView, snoep,
            {QStringLiteral("Mars"), QStringLiteral("Twix"), QStringLiteral("Snickers"),
             QStringLiteral("M&M's"), QStringLiteral("Haribo"), QStringLiteral("KitKat"),
             QStringLiteral("Bounty"), QStringLiteral("Lion"), QStringLiteral("Chips paprika"),
             QStringLiteral("Chips zout"), QStringLiteral("Popcorn"), QStringLiteral("Tuc"),
             QStringLiteral("Balisto"), QStringLiteral("Leo"), QStringLiteral("Kinder Bueno"),
             QStringLiteral("Skittles")},
            120);

    auto *drankView = new MachineView(drank);
    vulDemo(drankView, drank,
            {QStringLiteral("Cola"), QStringLiteral("Cola Zero"), QStringLiteral("Fanta"),
             QStringLiteral("Sprite"), QStringLiteral("Ice Tea"), QStringLiteral("Water"),
             QStringLiteral("Spa Rood"), QStringLiteral("Red Bull"), QStringLiteral("Aquarius"),
             QStringLiteral("Minute Maid"), QStringLiteral("Fristi"), QStringLiteral("Cécémel")},
            150);

    auto *koffieView = new MachineView(koffie);
    vulDemo(koffieView, koffie,
            {QStringLiteral("Espresso"), QStringLiteral("Lungo"), QStringLiteral("Cappuccino"),
             QStringLiteral("Latte"), QStringLiteral("Chocolade"), QStringLiteral("Thee")},
            130);

    tabs->addTab(snoepView, snoep.naam);
    tabs->addTab(drankView, drank.naam);
    tabs->addTab(koffieView, koffie.naam);
}

MainWindow::~MainWindow()
{
    delete ui;
}
