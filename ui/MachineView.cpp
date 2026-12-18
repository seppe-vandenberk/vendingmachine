#include "MachineView.h"

#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSlider>
#include <QStackedWidget>
#include <QStyle>
#include <QTabWidget>
#include <QTableWidget>
#include <QToolButton>
#include <QVBoxLayout>

#include <iterator>

namespace {

// Munten in de wisselgeldbuisjes, in eurocent.
constexpr int kMunten[] = {5, 10, 20, 50, 100, 200};

// Speciale keypad-toetsen.
const QString kToetsWis = QStringLiteral("Wis");
const QString kToetsOk = QStringLiteral("OK");

// Kolommen van de voorraadtabel op de achterkant.
enum VoorraadKolom { KolVak, KolProduct, KolVoorraad, KolCapaciteit, KolPrijs, KolAantal };

QString euro(int cent)
{
    return QStringLiteral("€ %1,%2").arg(cent / 100).arg(cent % 100, 2, 10, QLatin1Char('0'));
}

QString vakCode(int rij, int kolom)
{
    return QString(QChar(u'A' + rij)) + QString::number(kolom + 1);
}

void herpolijst(QWidget *widget)
{
    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
}

} // namespace

MachineView::MachineView(const MachineConfig &config, QWidget *parent)
    : QWidget(parent)
    , m_config(config)
{
    // Eerst alle vakken registreren: voor- en achterkant verwijzen ernaar.
    for (int r = 0; r < m_config.rijen; ++r)
        for (int k = 0; k < m_config.kolommen; ++k)
            m_vakken.insert(vakCode(r, k), VakInfo{});

    m_stack = new QStackedWidget;
    // Groeit tot 540x680, maar krimpt mee op kleinere schermen.
    m_stack->setMinimumSize(480, 580);
    m_stack->setMaximumSize(540, 680);
    m_stack->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    m_stack->addWidget(maakVoorkant());
    m_stack->addWidget(maakAchterkant());

    m_pijlTerug = maakPijl(QStringLiteral("◀"), tr("Terug naar de voorkant"));
    m_pijlAchter = maakPijl(QStringLiteral("▶"), tr("Naar de achterkant (beheer)"));
    connect(m_pijlTerug, &QToolButton::clicked, this, &MachineView::toonVoorkant);
    connect(m_pijlAchter, &QToolButton::clicked, this, &MachineView::toonAchterkant);

    // Automaat centraal, pijlen aan weerszijden (de verborgen pijl houdt zijn
    // plaats, zodat de automaat niet verspringt bij het omdraaien).
    auto *layout = new QHBoxLayout(this);
    layout->setSpacing(16);
    layout->addStretch();
    layout->addWidget(m_pijlTerug);
    layout->addWidget(m_stack);
    layout->addWidget(m_pijlAchter);
    layout->addStretch();

    pasStijlToe();
    for (auto it = m_vakken.cbegin(); it != m_vakken.cend(); ++it)
        werkVakBij(it.key());
    setDisplay(tr("Kies een product"));
    setUitgifte(QString());
    setKassa(0);
    toonVoorkant();
}

// ---------------------------------------------------------------------------
// Opbouw
// ---------------------------------------------------------------------------

QWidget *MachineView::maakVoorkant()
{
    auto *body = new QFrame;
    body->setObjectName(QStringLiteral("machineBody"));
    auto *v = new QVBoxLayout(body);
    v->setContentsMargins(18, 14, 18, 18);
    v->setSpacing(12);

    auto *titel = new QLabel(m_config.naam.toUpper());
    titel->setObjectName(QStringLiteral("machineTitel"));
    titel->setAlignment(Qt::AlignCenter);
    v->addWidget(titel);

    auto *midden = new QHBoxLayout;
    midden->setSpacing(12);

    // --- Vitrine met de vakken (UC01) ---
    auto *vitrine = new QFrame;
    vitrine->setObjectName(QStringLiteral("vitrine"));
    auto *grid = new QGridLayout(vitrine);
    grid->setContentsMargins(8, 8, 8, 8);
    grid->setSpacing(6);
    for (int r = 0; r < m_config.rijen; ++r) {
        for (int k = 0; k < m_config.kolommen; ++k) {
            const QString code = vakCode(r, k);
            auto *knop = new QToolButton;
            knop->setObjectName(QStringLiteral("vak"));
            // Ignored: alle vakken even groot, ongeacht de lengte van de tekst.
            knop->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
            knop->setMinimumSize(40, 40);
            knop->setCursor(Qt::PointingHandCursor);
            connect(knop, &QToolButton::clicked, this, [this, code] { kiesVak(code); });
            grid->addWidget(knop, r, k);
            m_vakken[code].knop = knop;
        }
    }
    midden->addWidget(vitrine, 1);

    // --- Bedieningspaneel ---
    auto *paneel = new QFrame;
    paneel->setObjectName(QStringLiteral("paneel"));
    paneel->setFixedWidth(165);
    auto *pv = new QVBoxLayout(paneel);
    pv->setContentsMargins(10, 10, 10, 10);
    pv->setSpacing(8);

    m_display = new QLabel;
    m_display->setObjectName(QStringLiteral("display"));
    m_display->setWordWrap(true);
    m_display->setMinimumHeight(64);
    m_display->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    pv->addWidget(m_display);

    // Melk & suiker, enkel bij de koffieautomaat (UC07).
    if (m_config.supplementen) {
        auto *opties = new QGridLayout;
        opties->setHorizontalSpacing(6);
        auto *melk = new QSlider(Qt::Horizontal);
        auto *suiker = new QSlider(Qt::Horizontal);
        for (QSlider *s : {melk, suiker}) {
            s->setRange(0, 3);
            s->setPageStep(1);
            connect(s, &QSlider::valueChanged, this, [this, melk, suiker] {
                emit supplementenGewijzigd(melk->value(), suiker->value());
            });
        }
        opties->addWidget(new QLabel(tr("Melk")), 0, 0);
        opties->addWidget(melk, 0, 1);
        opties->addWidget(new QLabel(tr("Suiker")), 1, 0);
        opties->addWidget(suiker, 1, 1);
        pv->addLayout(opties);
    }

    // Keypad: rijletters, kolomcijfers, Wis en OK.
    // (Niet "C" voor wissen: dat botst met rij C.)
    QStringList toetsen;
    for (int r = 0; r < m_config.rijen; ++r)
        toetsen << QString(QChar(u'A' + r));
    for (int k = 0; k < m_config.kolommen; ++k)
        toetsen << QString::number(k + 1);
    toetsen << kToetsWis << kToetsOk;

    auto *keypad = new QGridLayout;
    keypad->setSpacing(4);
    for (int i = 0; i < toetsen.size(); ++i) {
        const QString toets = toetsen.at(i);
        auto *knop = new QPushButton(toets);
        knop->setCursor(Qt::PointingHandCursor);
        connect(knop, &QPushButton::clicked, this, [this, toets] { drukToets(toets); });
        keypad->addWidget(knop, i / 3, i % 3);
    }
    pv->addLayout(keypad);

    // Betaalzone (UC02): plaats voor munten, biljetten en contactloos.
    auto *betaalTitel = new QLabel(tr("Betalen"));
    betaalTitel->setObjectName(QStringLiteral("sectieTitel"));
    pv->addWidget(betaalTitel);
    for (const QString &tekst : {tr("▭  Munten"), tr("▭  Biljetten")}) {
        auto *gleuf = new QLabel(tekst);
        gleuf->setObjectName(QStringLiteral("gleuf"));
        pv->addWidget(gleuf);
    }
    auto *contactloos = new QPushButton(tr("Contactloos"));
    contactloos->setCursor(Qt::PointingHandCursor);
    connect(contactloos, &QPushButton::clicked, this, &MachineView::contactloosGevraagd);
    pv->addWidget(contactloos);

    // Annuleren (UC05).
    auto *annuleer = new QPushButton(tr("Annuleer"));
    annuleer->setObjectName(QStringLiteral("annuleer"));
    annuleer->setCursor(Qt::PointingHandCursor);
    connect(annuleer, &QPushButton::clicked, this, [this] {
        m_invoer.clear();
        emit annuleerGevraagd();
    });
    pv->addWidget(annuleer);

    pv->addStretch();

    // Wisselgeldbakje (UC04).
    auto *wisselgeld = new QLabel(tr("Wisselgeld"));
    wisselgeld->setObjectName(QStringLiteral("bakje"));
    wisselgeld->setAlignment(Qt::AlignCenter);
    wisselgeld->setFixedHeight(40);
    pv->addWidget(wisselgeld);

    midden->addWidget(paneel);
    v->addLayout(midden, 1);

    // --- Uitgiftevak (UC03) ---
    auto *uitgifteRij = new QHBoxLayout;
    uitgifteRij->setSpacing(8);
    m_uitgifte = new QLabel;
    m_uitgifte->setObjectName(QStringLiteral("uitgifte"));
    m_uitgifte->setAlignment(Qt::AlignCenter);
    m_uitgifte->setFixedHeight(64);
    uitgifteRij->addWidget(m_uitgifte, 1);
    auto *uitnemen = new QPushButton(tr("Uitnemen"));
    uitnemen->setObjectName(QStringLiteral("uitnemen"));
    uitnemen->setCursor(Qt::PointingHandCursor);
    uitnemen->setFixedHeight(64);
    connect(uitnemen, &QPushButton::clicked, this, [this] {
        setUitgifte(QString());
        emit productUitgenomen();
    });
    uitgifteRij->addWidget(uitnemen);
    v->addLayout(uitgifteRij);

    return body;
}

QWidget *MachineView::maakAchterkant()
{
    auto *achter = new QFrame;
    achter->setObjectName(QStringLiteral("machineAchter"));
    auto *v = new QVBoxLayout(achter);
    v->setContentsMargins(18, 14, 18, 18);
    v->setSpacing(12);

    auto *titel = new QLabel(tr("%1 · ACHTERKANT").arg(m_config.naam.toUpper()));
    titel->setObjectName(QStringLiteral("machineTitel"));
    titel->setAlignment(Qt::AlignCenter);
    v->addWidget(titel);

    auto *tabs = new QTabWidget;
    tabs->setObjectName(QStringLiteral("beheerTabs"));
    v->addWidget(tabs, 1);

    // --- Voorraad & prijzen (UC08, UC09) ---
    auto *voorraadPagina = new QWidget;
    auto *vv = new QVBoxLayout(voorraadPagina);
    m_voorraadTabel = new QTableWidget(int(m_vakken.size()), KolAantal);
    m_voorraadTabel->setHorizontalHeaderLabels(
        {tr("Vak"), tr("Product"), tr("Voorraad"), tr("Capaciteit"), tr("Prijs")});
    m_voorraadTabel->verticalHeader()->setVisible(false);
    m_voorraadTabel->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_voorraadTabel->setSelectionMode(QAbstractItemView::SingleSelection);
    m_voorraadTabel->setEditTriggers(QAbstractItemView::DoubleClicked
                                     | QAbstractItemView::EditKeyPressed);
    m_voorraadTabel->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_voorraadTabel->horizontalHeader()->setSectionResizeMode(KolProduct, QHeaderView::Stretch);

    int rij = 0;
    for (int r = 0; r < m_config.rijen; ++r) {
        for (int k = 0; k < m_config.kolommen; ++k, ++rij) {
            m_vakken[vakCode(r, k)].tabelRij = rij;
            for (int kol = 0; kol < KolAantal; ++kol) {
                auto *item = new QTableWidgetItem;
                Qt::ItemFlags vlaggen = Qt::ItemIsSelectable | Qt::ItemIsEnabled;
                if (kol == KolPrijs)
                    vlaggen |= Qt::ItemIsEditable; // prijs aanpassen (UC09)
                item->setFlags(vlaggen);
                m_voorraadTabel->setItem(rij, kol, item);
            }
        }
    }
    connect(m_voorraadTabel, &QTableWidget::cellChanged, this, &MachineView::prijsCelGewijzigd);
    vv->addWidget(m_voorraadTabel);

    auto *hint = new QLabel(tr("Dubbelklik op een prijs om ze aan te passen."));
    hint->setObjectName(QStringLiteral("hint"));
    vv->addWidget(hint);

    auto *bijvullen = new QPushButton(tr("Geselecteerd vak bijvullen"));
    connect(bijvullen, &QPushButton::clicked, this, [this] {
        const int r = m_voorraadTabel->currentRow();
        if (r < 0)
            return;
        emit bijvullenGevraagd(m_voorraadTabel->item(r, KolVak)->text());
    });
    vv->addWidget(bijvullen);
    tabs->addTab(voorraadPagina, tr("Voorraad && prijzen"));

    // --- Geldbeheer (UC10) ---
    auto *geldPagina = new QWidget;
    auto *gv = new QVBoxLayout(geldPagina);
    m_kassaLabel = new QLabel;
    m_kassaLabel->setObjectName(QStringLiteral("kassa"));
    gv->addWidget(m_kassaLabel);

    m_geldTabel = new QTableWidget(int(std::size(kMunten)), 2);
    m_geldTabel->setHorizontalHeaderLabels({tr("Munt"), tr("Aantal in buisje")});
    m_geldTabel->verticalHeader()->setVisible(false);
    m_geldTabel->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_geldTabel->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    for (int i = 0; i < int(std::size(kMunten)); ++i) {
        m_geldTabel->setItem(i, 0, new QTableWidgetItem(euro(kMunten[i])));
        m_geldTabel->setItem(i, 1, new QTableWidgetItem(QStringLiteral("0")));
    }
    gv->addWidget(m_geldTabel);

    auto *geldKnoppen = new QHBoxLayout;
    auto *aanvullen = new QPushButton(tr("Buisjes aanvullen"));
    connect(aanvullen, &QPushButton::clicked, this, &MachineView::buisjesAanvullenGevraagd);
    auto *legen = new QPushButton(tr("Kassa legen"));
    connect(legen, &QPushButton::clicked, this, &MachineView::kassaLegenGevraagd);
    geldKnoppen->addWidget(aanvullen);
    geldKnoppen->addWidget(legen);
    gv->addLayout(geldKnoppen);
    tabs->addTab(geldPagina, tr("Geldbeheer"));

    // --- Foutcodes (UC11) ---
    auto *logPagina = new QWidget;
    auto *lv = new QVBoxLayout(logPagina);
    m_log = new QListWidget;
    lv->addWidget(m_log);
    auto *herladen = new QPushButton(tr("Logbestand herladen"));
    connect(herladen, &QPushButton::clicked, this, &MachineView::logHerladenGevraagd);
    lv->addWidget(herladen);
    tabs->addTab(logPagina, tr("Foutcodes"));

    return achter;
}

QToolButton *MachineView::maakPijl(const QString &symbool, const QString &tip)
{
    auto *pijl = new QToolButton;
    pijl->setObjectName(QStringLiteral("pijl"));
    pijl->setText(symbool);
    pijl->setToolTip(tip);
    pijl->setCursor(Qt::PointingHandCursor);
    pijl->setFixedSize(48, 140);

    QSizePolicy beleid = pijl->sizePolicy();
    beleid.setRetainSizeWhenHidden(true);
    pijl->setSizePolicy(beleid);
    return pijl;
}

void MachineView::pasStijlToe()
{
    const QString kleur = m_config.kleur.name();
    const QString licht = m_config.kleur.lighter(125).name();
    const QString donker = m_config.kleur.darker(160).name();

    setStyleSheet(QStringLiteral(R"(
#machineBody {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 %2, stop:1 %1);
    border: 4px solid %3;
    border-radius: 22px;
}
#machineAchter {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #9aa2ab, stop:1 #737b84);
    border: 4px solid #4b525a;
    border-radius: 22px;
}
#machineTitel {
    color: white;
    font-size: 20px;
    font-weight: 800;
    letter-spacing: 3px;
}
#vitrine {
    background: #1d2733;
    border: 3px solid #0e141b;
    border-radius: 10px;
}
QToolButton#vak {
    background: #eef2f6;
    border: 1px solid #b8c2cc;
    border-radius: 6px;
    color: #1d2733;
    font-size: 11px;
    padding: 2px;
}
QToolButton#vak:hover {
    background: #ffffff;
    border: 2px solid %1;
}
QToolButton#vak[leeg="true"] {
    background: #4a5663;
    border-color: #3a444f;
    color: #a5b0bb;
}
#paneel {
    background: #2b2f36;
    border-radius: 10px;
}
#paneel QLabel {
    color: #d0d5dc;
}
#paneel QPushButton {
    background: #454b55;
    color: white;
    border: none;
    border-radius: 4px;
    min-height: 26px;
    font-weight: 600;
}
#paneel QPushButton:hover {
    background: #5a616d;
}
#paneel QPushButton#annuleer {
    background: #c0392b;
}
#paneel QPushButton#annuleer:hover {
    background: #d64a3b;
}
QLabel#display {
    background: #0f2a18;
    color: #6dff9a;
    font-family: Consolas, "Courier New", monospace;
    font-size: 13px;
    border: 2px solid #0a1a0f;
    border-radius: 4px;
    padding: 6px;
}
QLabel#sectieTitel {
    color: #ffffff;
    font-weight: 700;
}
QLabel#gleuf {
    background: #15181c;
    color: #8a929c;
    border-radius: 4px;
    padding: 4px 6px;
}
QLabel#bakje {
    background: #15181c;
    color: #6b737c;
    border: 2px solid #0b0e11;
    border-radius: 6px;
}
QLabel#uitgifte {
    background: #14181d;
    color: #c9d1d9;
    border: 3px solid #0b0e11;
    border-radius: 8px;
    font-size: 14px;
    font-weight: 700;
    letter-spacing: 2px;
}
QPushButton#uitnemen {
    background: %3;
    color: white;
    border: none;
    border-radius: 8px;
    padding: 0 14px;
    font-weight: 700;
}
QPushButton#uitnemen:hover {
    background: %1;
}
QLabel#kassa {
    font-size: 15px;
    font-weight: 700;
}
QLabel#hint {
    color: #6b737c;
}
QToolButton#pijl {
    background: %3;
    color: white;
    border: none;
    border-radius: 24px;
    font-size: 30px;
}
QToolButton#pijl:hover {
    background: %1;
}
)").arg(kleur, licht, donker));
}

// ---------------------------------------------------------------------------
// Gegevens tonen
// ---------------------------------------------------------------------------

void MachineView::setVak(const QString &code, const QString &product, int prijsCent,
                         int voorraad, int capaciteit)
{
    auto it = m_vakken.find(code);
    if (it == m_vakken.end())
        return;
    it->product = product;
    it->prijsCent = prijsCent;
    it->voorraad = voorraad;
    it->capaciteit = capaciteit;
    werkVakBij(code);
}

void MachineView::setDisplay(const QString &tekst)
{
    m_display->setText(tekst);
}

void MachineView::setUitgifte(const QString &tekst)
{
    m_uitgifte->setText(tekst.isEmpty() ? tr("UITGIFTE") : tekst);
}

void MachineView::setBuisje(int coupureCent, int aantal)
{
    for (int i = 0; i < int(std::size(kMunten)); ++i) {
        if (kMunten[i] == coupureCent) {
            m_geldTabel->item(i, 1)->setText(QString::number(aantal));
            return;
        }
    }
}

void MachineView::setKassa(int totaalCent)
{
    m_kassaLabel->setText(tr("In kassa: %1").arg(euro(totaalCent)));
}

void MachineView::voegLogToe(const QString &regel)
{
    m_log->addItem(regel);
    m_log->scrollToBottom();
}

void MachineView::automaatGewijzigd()
{
    // Team B: haal hier de nieuwe toestand uit het domein en roep setVak(),
    // setBuisje(), setKassa(), ... aan. Voorlopig enkel opnieuw tekenen.
    for (auto it = m_vakken.cbegin(); it != m_vakken.cend(); ++it)
        werkVakBij(it.key());
}

void MachineView::toonVoorkant()
{
    m_stack->setCurrentIndex(0);
    m_pijlTerug->hide();
    m_pijlAchter->show();
}

void MachineView::toonAchterkant()
{
    m_stack->setCurrentIndex(1);
    m_pijlAchter->hide();
    m_pijlTerug->show();
}

// ---------------------------------------------------------------------------
// Interne afhandeling
// ---------------------------------------------------------------------------

void MachineView::drukToets(const QString &toets)
{
    if (toets == kToetsWis) {
        m_invoer.clear();
        setDisplay(tr("Kies een product"));
        return;
    }
    if (toets == kToetsOk) {
        const QString code = m_invoer;
        m_invoer.clear();
        if (m_vakken.contains(code))
            kiesVak(code);
        else
            setDisplay(tr("Ongeldige code\n%1").arg(code.isEmpty() ? QStringLiteral("—") : code));
        return;
    }

    if (toets.at(0).isLetter())
        m_invoer = toets;          // nieuwe rij-letter: begin opnieuw
    else if (m_invoer.size() == 1)
        m_invoer += toets;         // letter + cijfer, bv. "A1"
    else
        return;                    // cijfer zonder letter ervoor: negeren
    setDisplay(tr("Code: %1").arg(m_invoer));
}

void MachineView::kiesVak(const QString &code)
{
    const VakInfo &vak = m_vakken.value(code);
    if (vak.product.isEmpty())
        setDisplay(tr("%1\nLeeg vak").arg(code));
    else if (vak.voorraad <= 0)
        setDisplay(tr("%1  %2\nUitverkocht").arg(code, vak.product));
    else
        setDisplay(tr("%1  %2\n%3").arg(code, vak.product, euro(vak.prijsCent)));
    emit vakGekozen(code);
}

void MachineView::werkVakBij(const QString &code)
{
    const VakInfo &vak = m_vakken.value(code);
    const bool leeg = vak.product.isEmpty() || vak.voorraad <= 0;

    if (vak.knop) {
        QString product = vak.knop->fontMetrics().elidedText(vak.product, Qt::ElideRight, 66);
        product.replace(QLatin1Char('&'), QStringLiteral("&&")); // geen sneltoets-teken
        vak.knop->setText(vak.product.isEmpty()
                              ? code + QStringLiteral("\n—")
                              : QStringLiteral("%1\n%2\n%3").arg(code, product, euro(vak.prijsCent)));
        vak.knop->setToolTip(vak.product.isEmpty()
                                 ? tr("Vak %1 is leeg").arg(code)
                                 : tr("%1 – nog %2 stuks").arg(vak.product).arg(vak.voorraad));
        vak.knop->setProperty("leeg", leeg);
        herpolijst(vak.knop);
    }

    if (m_voorraadTabel && vak.tabelRij >= 0) {
        const QSignalBlocker blokkeer(m_voorraadTabel);
        const int r = vak.tabelRij;
        m_voorraadTabel->item(r, KolVak)->setText(code);
        m_voorraadTabel->item(r, KolProduct)->setText(vak.product.isEmpty() ? QStringLiteral("—")
                                                                            : vak.product);
        m_voorraadTabel->item(r, KolVoorraad)->setText(QString::number(vak.voorraad));
        m_voorraadTabel->item(r, KolCapaciteit)->setText(QString::number(vak.capaciteit));
        m_voorraadTabel->item(r, KolPrijs)->setText(euro(vak.prijsCent));
    }
}

void MachineView::prijsCelGewijzigd(int rij, int kolom)
{
    if (kolom != KolPrijs)
        return;
    const QString code = m_voorraadTabel->item(rij, KolVak)->text();
    if (!m_vakken.contains(code))
        return;

    // Aanvaardt "1,50", "1.50", "€ 1,50", ...
    QString tekst = m_voorraadTabel->item(rij, KolPrijs)->text();
    tekst.remove(QStringLiteral("€")).replace(QLatin1Char(','), QLatin1Char('.'));
    bool ok = false;
    const double euros = tekst.trimmed().toDouble(&ok);

    if (ok && euros >= 0.0) { // geen negatieve prijzen (UC09)
        const int cent = qRound(euros * 100.0);
        m_vakken[code].prijsCent = cent;
        emit prijsGewijzigd(code, cent);
    }
    werkVakBij(code); // ongeldige invoer: oude prijs terugzetten
}
