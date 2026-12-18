#include "MachineAchterkant.h"

#include "AutomaatOntwerp.h"
#include "Bedragweergave.h"
#include "Geldbeheer.h"
#include "Munt.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QSignalBlocker>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>

#include <exception>
#include <optional>

MachineAchterkant::MachineAchterkant(AutomaatOntwerp &ontwerp, QWidget *parent)
    : QFrame(parent)
    , m_ontwerp(ontwerp)
{
    setObjectName(QStringLiteral("machineAchter"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(18, 14, 18, 18);
    layout->setSpacing(12);

    m_titel = new QLabel(this);
    m_titel->setObjectName(QStringLiteral("machineTitel"));
    m_titel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_titel);

    auto *tabs = new QTabWidget(this);
    tabs->addTab(maakVoorraadPagina(tabs), tr("Voorraad && prijzen"));
    tabs->addTab(maakGeldPagina(tabs), tr("Geldbeheer"));
    tabs->addTab(maakLogPagina(tabs), tr("Foutcodes"));
    layout->addWidget(tabs, 1);

    werkBij();
}

// ---------------------------------------------------------------------------
// Opbouw
// ---------------------------------------------------------------------------

QWidget *MachineAchterkant::maakVoorraadPagina(QWidget *ouder)
{
    auto *pagina = new QWidget(ouder);
    auto *layout = new QVBoxLayout(pagina);

    m_voorraad = new QTableWidget(0, KolAantal, pagina);
    m_voorraad->setHorizontalHeaderLabels(
        {tr("Vak"), tr("Product"), tr("Voorraad"), tr("Capaciteit"), tr("Prijs")});
    m_voorraad->verticalHeader()->setVisible(false);
    m_voorraad->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_voorraad->setSelectionMode(QAbstractItemView::SingleSelection);
    m_voorraad->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    m_voorraad->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_voorraad->horizontalHeader()->setSectionResizeMode(KolProduct, QHeaderView::Stretch);
    connect(m_voorraad, &QTableWidget::cellChanged, this, &MachineAchterkant::prijsGewijzigd);
    layout->addWidget(m_voorraad);

    auto *hint = new QLabel(tr("Dubbelklik op een prijs om ze aan te passen."), pagina);
    hint->setObjectName(QStringLiteral("hint"));
    layout->addWidget(hint);

    m_melding = new QLabel(pagina);
    m_melding->setObjectName(QStringLiteral("melding"));
    m_melding->setWordWrap(true);
    m_melding->hide();
    layout->addWidget(m_melding);

    auto *bijvullen = new QPushButton(tr("Geselecteerd vak bijvullen"), pagina);
    connect(bijvullen, &QPushButton::clicked, this, &MachineAchterkant::vulGeselecteerdVakAan);
    layout->addWidget(bijvullen);
    return pagina;
}

QWidget *MachineAchterkant::maakGeldPagina(QWidget *ouder)
{
    auto *pagina = new QWidget(ouder);
    auto *layout = new QVBoxLayout(pagina);

    m_kassa = new QLabel(tr("In kassa: —"), pagina);
    m_kassa->setObjectName(QStringLiteral("kassa"));
    layout->addWidget(m_kassa);

    m_geld = new QTableWidget(static_cast<int>(alleMunten.size()), 2, pagina);
    m_geld->setHorizontalHeaderLabels({tr("Munt"), tr("In buisje")});
    m_geld->verticalHeader()->setVisible(false);
    m_geld->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_geld->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    for (int rij = 0; rij < static_cast<int>(alleMunten.size()); ++rij) {
        const int waarde = static_cast<int>(alleMunten[static_cast<std::size_t>(rij)]);
        m_geld->setItem(rij, 0, new QTableWidgetItem(Bedragweergave::alsTekst(waarde)));
        m_geld->setItem(rij, 1, new QTableWidgetItem(QStringLiteral("—")));
    }
    layout->addWidget(m_geld);

    auto *knoppen = new QHBoxLayout;
    auto *aanvullen = new QPushButton(tr("Buisjes aanvullen"), pagina);
    connect(aanvullen, &QPushButton::clicked, this, &MachineAchterkant::buisjesAanvullenGevraagd);
    auto *legen = new QPushButton(tr("Kassa legen"), pagina);
    connect(legen, &QPushButton::clicked, this, &MachineAchterkant::kassaLegenGevraagd);
    knoppen->addWidget(aanvullen);
    knoppen->addWidget(legen);
    layout->addLayout(knoppen);
    return pagina;
}

QWidget *MachineAchterkant::maakLogPagina(QWidget *ouder)
{
    auto *pagina = new QWidget(ouder);
    auto *layout = new QVBoxLayout(pagina);

    m_log = new QListWidget(pagina);
    layout->addWidget(m_log);

    auto *herladen = new QPushButton(tr("Logbestand herladen"), pagina);
    connect(herladen, &QPushButton::clicked, this, &MachineAchterkant::logHerladenGevraagd);
    layout->addWidget(herladen);
    return pagina;
}

// ---------------------------------------------------------------------------
// Tonen
// ---------------------------------------------------------------------------

void MachineAchterkant::werkBij()
{
    m_titel->setText(tr("%1 · ACHTERKANT")
                         .arg(QString::fromStdString(m_ontwerp.getNaam()).trimmed().toUpper()));

    // Signalen blokkeren: dit is geen bewerking door de gebruiker.
    const QSignalBlocker blokkeer(m_voorraad);
    const auto &vakken = m_ontwerp.getVakken();
    m_voorraad->setRowCount(static_cast<int>(vakken.size()));
    for (int rij = 0; rij < static_cast<int>(vakken.size()); ++rij) {
        const VakOntwerp &vak = vakken[static_cast<std::size_t>(rij)];
        const QString product = QString::fromStdString(vak.getProductNaam());
        zetCel(rij, KolVak, QString::fromStdString(vak.getCode()), false);
        zetCel(rij, KolProduct, product.isEmpty() ? QStringLiteral("—") : product, false);
        zetCel(rij, KolVoorraad, QString::number(vak.getVoorraad()), false);
        zetCel(rij, KolCapaciteit, QString::number(vak.getCapaciteit()), false);
        zetCel(rij, KolPrijs, Bedragweergave::alsTekst(vak.getPrijsCent()), true); // UC09
    }
}

void MachineAchterkant::toonGeldbeheer(const Geldbeheer &geldbeheer)
{
    for (int rij = 0; rij < static_cast<int>(alleMunten.size()); ++rij) {
        const Munt munt = alleMunten[static_cast<std::size_t>(rij)];
        m_geld->item(rij, 1)->setText(QStringLiteral("%1 / %2")
                                          .arg(geldbeheer.getAantalInBuisje(munt))
                                          .arg(geldbeheer.getCapaciteitPerBuisje()));
    }
    m_kassa->setText(tr("In kassa: %1").arg(Bedragweergave::alsTekst(geldbeheer.getKassaTotaalCent())));
}

void MachineAchterkant::voegLogToe(const QString &regel)
{
    m_log->addItem(regel);
    m_log->scrollToBottom();
}

void MachineAchterkant::zetCel(int rij, int kolom, const QString &tekst, bool bewerkbaar)
{
    QTableWidgetItem *cel = m_voorraad->item(rij, kolom);
    if (!cel) {
        cel = new QTableWidgetItem; // de tabel wordt eigenaar
        m_voorraad->setItem(rij, kolom, cel);
    }
    Qt::ItemFlags vlaggen = Qt::ItemIsSelectable | Qt::ItemIsEnabled;
    if (bewerkbaar)
        vlaggen |= Qt::ItemIsEditable;
    cel->setFlags(vlaggen);
    cel->setText(tekst);
}

void MachineAchterkant::toonMelding(const QString &tekst)
{
    m_melding->setText(tekst);
    m_melding->setVisible(!tekst.isEmpty());
}

// ---------------------------------------------------------------------------
// Beheeracties
// ---------------------------------------------------------------------------

void MachineAchterkant::prijsGewijzigd(int rij, int kolom)
{
    if (kolom != KolPrijs)
        return;

    const std::string code = m_voorraad->item(rij, KolVak)->text().toStdString();
    const std::optional<int> cent = Bedragweergave::leesCent(m_voorraad->item(rij, KolPrijs)->text());
    if (!cent) {
        toonMelding(tr("Geef een bedrag in, bijvoorbeeld 1,50."));
        werkBij(); // oude prijs terugzetten
        return;
    }

    try {
        m_ontwerp.wijzigPrijs(code, *cent); // verwittigt → werkBij() via MachineView
        toonMelding(QString());
    } catch (const std::exception &fout) {
        toonMelding(QString::fromStdString(fout.what()));
        werkBij();
    }
}

void MachineAchterkant::vulGeselecteerdVakAan()
{
    const int rij = m_voorraad->currentRow();
    if (rij < 0) {
        toonMelding(tr("Kies eerst een vak in de tabel."));
        return;
    }

    const QString code = m_voorraad->item(rij, KolVak)->text();
    if (!m_ontwerp.getVak(code.toStdString()).heeftProduct()) {
        toonMelding(tr("Vak %1 is leeg: kies eerst een product in de configurator.").arg(code));
        return;
    }
    m_ontwerp.vulAan(code.toStdString()); // UC08
    toonMelding(QString());
}
