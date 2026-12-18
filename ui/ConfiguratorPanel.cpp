#include "ConfiguratorPanel.h"

#include "AutomaatOntwerp.h"
#include "Bedragweergave.h"

#include <QCheckBox>
#include <QColor>
#include <QColorDialog>
#include <QComboBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QTableWidget>
#include <QVBoxLayout>

#include <exception>
#include <optional>
#include <string>

ConfiguratorPanel::ConfiguratorPanel(QWidget *parent)
    : QWidget(parent)
{
    setFixedWidth(390);

    auto *buiten = new QVBoxLayout(this);
    buiten->setContentsMargins(0, 0, 0, 0);
    buiten->setSpacing(6);

    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    auto *inhoud = new QWidget(scroll);
    auto *layout = new QVBoxLayout(inhoud);
    layout->setContentsMargins(4, 4, 12, 4);
    layout->setSpacing(10);

    auto *titel = new QLabel(tr("Configurator"), inhoud);
    titel->setObjectName(QStringLiteral("configTitel"));
    layout->addWidget(titel);

    auto *uitleg = new QLabel(tr("Stel hier de automaat in die rechts getoond wordt. "
                                 "Elke wijziging is meteen zichtbaar."), inhoud);
    uitleg->setObjectName(QStringLiteral("configUitleg"));
    uitleg->setWordWrap(true);
    layout->addWidget(uitleg);

    layout->addWidget(maakAlgemeen(inhoud));
    layout->addWidget(maakBetaalwijzen(inhoud));
    layout->addWidget(maakOpties(inhoud));
    layout->addWidget(maakInhoud(inhoud), 1);

    scroll->setWidget(inhoud);
    buiten->addWidget(scroll, 1);

    // Buiten de scroll-zone: een foutmelding is altijd zichtbaar.
    m_melding = new QLabel(this);
    m_melding->setObjectName(QStringLiteral("configMelding"));
    m_melding->setWordWrap(true);
    m_melding->hide();
    buiten->addWidget(m_melding);

    setStyleSheet(QStringLiteral(R"(
QLabel#configTitel { font-size: 20px; font-weight: 700; }
QLabel#configUitleg { color: #8a929c; }
QLabel#configHint { color: #8a929c; }
QLabel#configMelding {
    color: #ffffff;
    background: #c0392b;
    border-radius: 4px;
    padding: 6px 8px;
    font-weight: 600;
}
)"));

    setEnabled(false); // tot er een ontwerp is
}

ConfiguratorPanel::~ConfiguratorPanel()
{
    if (m_ontwerp)
        m_ontwerp->verwijderListener(*this);
}

// ---------------------------------------------------------------------------
// Opbouw
// ---------------------------------------------------------------------------

QGroupBox *ConfiguratorPanel::maakAlgemeen(QWidget *ouder)
{
    auto *groep = new QGroupBox(tr("Algemeen"), ouder);
    auto *form = new QFormLayout(groep);

    m_naam = new QLineEdit(groep);
    m_naam->setMaxLength(30);
    connect(m_naam, &QLineEdit::textEdited, this, [this](const QString &tekst) {
        // Niet herladen bij een fout: anders springt een leeggemaakt veld
        // terug naar de oude naam terwijl de gebruiker nog typt.
        voerUit([this, tekst] { m_ontwerp->wijzigNaam(tekst.toStdString()); },
                BijFout::NietHerladen);
    });
    form->addRow(tr("Naam"), m_naam);

    m_leveringssysteem = new QComboBox(groep);
    m_leveringssysteem->addItem(tr("Snoep – spiraal"), static_cast<int>(Leveringssysteem::Spiraal));
    m_leveringssysteem->addItem(tr("Drank – lift"), static_cast<int>(Leveringssysteem::Lift));
    m_leveringssysteem->addItem(tr("Koffie – bereiding"), static_cast<int>(Leveringssysteem::Bereiding));
    connect(m_leveringssysteem, &QComboBox::currentIndexChanged, this, [this] {
        const auto systeem = static_cast<Leveringssysteem>(m_leveringssysteem->currentData().toInt());
        voerUit([this, systeem] { m_ontwerp->wijzigLeveringssysteem(systeem); });
    });
    form->addRow(tr("Levering"), m_leveringssysteem);

    m_kleur = new QPushButton(groep);
    m_kleur->setCursor(Qt::PointingHandCursor);
    m_kleur->setToolTip(tr("Kies de kleur van de behuizing"));
    connect(m_kleur, &QPushButton::clicked, this, &ConfiguratorPanel::kiesKleur);
    form->addRow(tr("Kleur"), m_kleur);

    m_rijen = new QSpinBox(groep);
    m_rijen->setRange(1, AutomaatOntwerp::kMaxRijen);
    connect(m_rijen, &QSpinBox::valueChanged, this, &ConfiguratorPanel::wijzigAfmetingen);
    form->addRow(tr("Rijen (A–F)"), m_rijen);

    m_kolommen = new QSpinBox(groep);
    m_kolommen->setRange(1, AutomaatOntwerp::kMaxKolommen);
    connect(m_kolommen, &QSpinBox::valueChanged, this, &ConfiguratorPanel::wijzigAfmetingen);
    form->addRow(tr("Kolommen (1–6)"), m_kolommen);

    return groep;
}

QGroupBox *ConfiguratorPanel::maakBetaalwijzen(QWidget *ouder)
{
    auto *groep = new QGroupBox(tr("Betaalwijzen"), ouder);
    new QVBoxLayout(groep);
    voegBetaalwijzeToe(groep, Betaalwijze::Munten, tr("Munten"));
    voegBetaalwijzeToe(groep, Betaalwijze::Biljetten, tr("Biljetten"));
    voegBetaalwijzeToe(groep, Betaalwijze::Contactloos, tr("Contactloos (Bancontact / smartphone)"));
    return groep;
}

void ConfiguratorPanel::voegBetaalwijzeToe(QGroupBox *groep, Betaalwijze betaalwijze,
                                           const QString &tekst)
{
    auto *vakje = new QCheckBox(tekst, groep);
    connect(vakje, &QCheckBox::toggled, this, [this, betaalwijze](bool aangeboden) {
        voerUit([this, betaalwijze, aangeboden] {
            m_ontwerp->zetBetaalwijze(betaalwijze, aangeboden);
        });
    });
    groep->layout()->addWidget(vakje);
    m_betaalwijzen.emplace(betaalwijze, vakje);
}

QGroupBox *ConfiguratorPanel::maakOpties(QWidget *ouder)
{
    auto *groep = new QGroupBox(tr("Opties"), ouder);
    auto *layout = new QVBoxLayout(groep);

    m_koffieOpties = new QCheckBox(tr("Klant kiest melk && suiker"), groep);
    connect(m_koffieOpties, &QCheckBox::toggled, this, [this](bool aangeboden) {
        voerUit([this, aangeboden] { m_ontwerp->zetKoffieOpties(aangeboden); });
    });
    layout->addWidget(m_koffieOpties);
    return groep;
}

QGroupBox *ConfiguratorPanel::maakInhoud(QWidget *ouder)
{
    auto *groep = new QGroupBox(tr("Inhoud van de vakken"), ouder);
    auto *layout = new QVBoxLayout(groep);

    m_inhoud = new QTableWidget(0, KolAantal, groep);
    m_inhoud->setHorizontalHeaderLabels(
        {tr("Vak"), tr("Product"), tr("Prijs"), tr("Stuks"), tr("Max")});
    m_inhoud->verticalHeader()->setVisible(false);
    m_inhoud->setSelectionMode(QAbstractItemView::SingleSelection);
    m_inhoud->setEditTriggers(QAbstractItemView::DoubleClicked
                              | QAbstractItemView::EditKeyPressed
                              | QAbstractItemView::AnyKeyPressed);
    m_inhoud->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_inhoud->horizontalHeader()->setSectionResizeMode(KolProduct, QHeaderView::Stretch);
    m_inhoud->setMinimumHeight(260);
    connect(m_inhoud, &QTableWidget::cellChanged, this, &ConfiguratorPanel::celGewijzigd);
    layout->addWidget(m_inhoud);

    auto *hint = new QLabel(tr("Dubbelklik op een cel om ze te wijzigen. "
                               "Een lege productnaam maakt het vak leeg."), groep);
    hint->setObjectName(QStringLiteral("configHint"));
    hint->setWordWrap(true);
    layout->addWidget(hint);

    auto *vulAlles = new QPushButton(tr("Alle vakken vullen"), groep);
    connect(vulAlles, &QPushButton::clicked, this, [this] {
        voerUit([this] { m_ontwerp->vulAllesAan(); });
    });
    layout->addWidget(vulAlles);
    return groep;
}

// ---------------------------------------------------------------------------
// Ontwerp tonen
// ---------------------------------------------------------------------------

void ConfiguratorPanel::setOntwerp(AutomaatOntwerp *ontwerp)
{
    if (m_ontwerp == ontwerp)
        return;
    if (m_ontwerp)
        m_ontwerp->verwijderListener(*this);

    m_ontwerp = ontwerp;
    setEnabled(m_ontwerp != nullptr);
    toonMelding(QString());

    if (m_ontwerp) {
        m_ontwerp->voegListenerToe(*this);
        laadUitOntwerp();
    }
}

void ConfiguratorPanel::automaatGewijzigd()
{
    laadUitOntwerp();
}

void ConfiguratorPanel::laadUitOntwerp()
{
    if (!m_ontwerp)
        return;

    // Signalen blokkeren: dit is geen invoer van de gebruiker.
    const QString naam = QString::fromStdString(m_ontwerp->getNaam());
    if (m_naam->text() != naam) { // anders verspringt de cursor tijdens het typen
        const QSignalBlocker blokkeer(m_naam);
        m_naam->setText(naam);
    }
    {
        const QSignalBlocker blokkeer(m_leveringssysteem);
        m_leveringssysteem->setCurrentIndex(
            m_leveringssysteem->findData(static_cast<int>(m_ontwerp->getLeveringssysteem())));
    }
    {
        const QSignalBlocker blokkeerRijen(m_rijen);
        const QSignalBlocker blokkeerKolommen(m_kolommen);
        m_rijen->setValue(m_ontwerp->getRijen());
        m_kolommen->setValue(m_ontwerp->getKolommen());
    }
    for (const auto &[betaalwijze, vakje] : m_betaalwijzen) {
        const QSignalBlocker blokkeer(vakje);
        vakje->setChecked(m_ontwerp->biedtAan(betaalwijze));
    }
    {
        // Melk & suiker kan je enkel kiezen bij een koffieautomaat.
        const bool koffie = m_ontwerp->getLeveringssysteem() == Leveringssysteem::Bereiding;
        const QSignalBlocker blokkeer(m_koffieOpties);
        m_koffieOpties->setEnabled(koffie);
        m_koffieOpties->setChecked(m_ontwerp->heeftKoffieOpties());
        m_koffieOpties->setToolTip(koffie ? QString()
                                          : tr("Enkel beschikbaar bij levering \"Koffie – bereiding\""));
    }
    toonKleur();
    laadVakken();
}

void ConfiguratorPanel::laadVakken()
{
    const QSignalBlocker blokkeer(m_inhoud);
    const auto &vakken = m_ontwerp->getVakken();
    m_inhoud->setRowCount(static_cast<int>(vakken.size()));
    for (int rij = 0; rij < static_cast<int>(vakken.size()); ++rij) {
        const VakOntwerp &vak = vakken[static_cast<std::size_t>(rij)];
        zetCel(rij, KolVak, QString::fromStdString(vak.getCode()), false);
        zetCel(rij, KolProduct, QString::fromStdString(vak.getProductNaam()), true);
        zetCel(rij, KolPrijs, Bedragweergave::alsTekst(vak.getPrijsCent()), true);
        zetCel(rij, KolVoorraad, QString::number(vak.getVoorraad()), true);
        zetCel(rij, KolCapaciteit, QString::number(vak.getCapaciteit()), true);
    }
}

void ConfiguratorPanel::toonKleur()
{
    const QColor kleur = QColor::fromRgb(m_ontwerp->getKleurRgb());
    const QString tekstkleur = kleur.lightness() > 140 ? QStringLiteral("#000000")
                                                       : QStringLiteral("#ffffff");
    m_kleur->setText(kleur.name().toUpper());
    m_kleur->setStyleSheet(QStringLiteral("QPushButton { background: %1; color: %2;"
                                          " border: 1px solid #555; border-radius: 4px;"
                                          " padding: 5px 10px; font-weight: 600; }")
                               .arg(kleur.name(), tekstkleur));
}

void ConfiguratorPanel::zetCel(int rij, int kolom, const QString &tekst, bool bewerkbaar)
{
    QTableWidgetItem *cel = m_inhoud->item(rij, kolom);
    if (!cel) {
        cel = new QTableWidgetItem; // de tabel wordt eigenaar
        m_inhoud->setItem(rij, kolom, cel);
    }
    Qt::ItemFlags vlaggen = Qt::ItemIsSelectable | Qt::ItemIsEnabled;
    if (bewerkbaar)
        vlaggen |= Qt::ItemIsEditable;
    cel->setFlags(vlaggen);
    cel->setText(tekst);
}

// ---------------------------------------------------------------------------
// Invoer van de gebruiker
// ---------------------------------------------------------------------------

void ConfiguratorPanel::kiesKleur()
{
    if (!m_ontwerp)
        return;
    const QColor gekozen = QColorDialog::getColor(QColor::fromRgb(m_ontwerp->getKleurRgb()),
                                                  this, tr("Kleur van de automaat"));
    if (!gekozen.isValid())
        return; // geannuleerd
    const std::uint32_t rgb = gekozen.rgb() & AutomaatOntwerp::kMaxKleur; // zonder alfa
    voerUit([this, rgb] { m_ontwerp->wijzigKleur(rgb); });
}

void ConfiguratorPanel::wijzigAfmetingen()
{
    const int rijen = m_rijen->value();
    const int kolommen = m_kolommen->value();
    voerUit([this, rijen, kolommen] { m_ontwerp->wijzigAfmetingen(rijen, kolommen); });
}

void ConfiguratorPanel::celGewijzigd(int rij, int kolom)
{
    if (!m_ontwerp)
        return;

    const std::string code = m_inhoud->item(rij, KolVak)->text().toStdString();
    const QString tekst = m_inhoud->item(rij, kolom)->text().trimmed();

    switch (kolom) {
    case KolProduct:
        voerUit([this, code, tekst] { m_ontwerp->wijzigProduct(code, tekst.toStdString()); });
        break;

    case KolPrijs: {
        const std::optional<int> cent = Bedragweergave::leesCent(tekst);
        if (!cent) {
            toonMelding(tr("Geef een bedrag in, bijvoorbeeld 1,50."));
            laadVakken(); // oude waarde terugzetten
            break;
        }
        voerUit([this, code, cent] { m_ontwerp->wijzigPrijs(code, *cent); });
        break;
    }

    case KolVoorraad:
    case KolCapaciteit: {
        bool isGetal = false;
        const int aantal = tekst.toInt(&isGetal);
        if (!isGetal) {
            toonMelding(tr("Geef een geheel getal in."));
            laadVakken();
            break;
        }
        if (kolom == KolVoorraad)
            voerUit([this, code, aantal] { m_ontwerp->wijzigVoorraad(code, aantal); });
        else
            voerUit([this, code, aantal] { m_ontwerp->wijzigCapaciteit(code, aantal); });
        break;
    }

    default:
        break;
    }
}

void ConfiguratorPanel::voerUit(const std::function<void()> &wijziging, BijFout bijFout)
{
    if (!m_ontwerp)
        return;
    try {
        wijziging(); // bij succes verwittigt het ontwerp alle listeners
        toonMelding(QString());
    } catch (const std::exception &fout) {
        toonMelding(QString::fromStdString(fout.what()));
        if (bijFout == BijFout::Herladen)
            laadUitOntwerp(); // ongeldige invoer: toon weer wat er echt in het ontwerp zit
    }
}

void ConfiguratorPanel::toonMelding(const QString &tekst)
{
    m_melding->setText(tekst);
    m_melding->setVisible(!tekst.isEmpty());
}
