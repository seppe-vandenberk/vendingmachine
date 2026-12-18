#include "MachineView.h"

#include "AutomaatOntwerp.h"
#include "MachineAchterkant.h"
#include "MachineVoorkant.h"

#include <QColor>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QToolButton>

MachineView::MachineView(AutomaatOntwerp &ontwerp, QWidget *parent)
    : QWidget(parent)
    , m_ontwerp(ontwerp)
{
    m_stapel = new QStackedWidget(this);
    // Groeit tot 540x680, maar krimpt mee op kleinere schermen.
    m_stapel->setMinimumSize(480, 580);
    m_stapel->setMaximumSize(540, 680);
    m_stapel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    m_achterkant = new MachineAchterkant(m_ontwerp, m_stapel);
    m_stapel->addWidget(m_achterkant);
    connect(m_achterkant, &MachineAchterkant::buisjesAanvullenGevraagd,
            this, &MachineView::buisjesAanvullenGevraagd);
    connect(m_achterkant, &MachineAchterkant::kassaLegenGevraagd,
            this, &MachineView::kassaLegenGevraagd);
    connect(m_achterkant, &MachineAchterkant::logHerladenGevraagd,
            this, &MachineView::logHerladenGevraagd);

    m_pijlNaarVoor = maakPijl(QStringLiteral("◀"), tr("Terug naar de voorkant"));
    m_pijlNaarAchter = maakPijl(QStringLiteral("▶"), tr("Naar de achterkant (beheer)"));
    connect(m_pijlNaarVoor, &QToolButton::clicked, this, &MachineView::toonVoorkant);
    connect(m_pijlNaarAchter, &QToolButton::clicked, this, &MachineView::toonAchterkant);

    // Automaat centraal, pijlen aan weerszijden. De verborgen pijl houdt zijn
    // plaats, zodat de automaat niet verspringt bij het omdraaien.
    auto *layout = new QHBoxLayout(this);
    layout->setSpacing(16);
    layout->addStretch();
    layout->addWidget(m_pijlNaarVoor);
    layout->addWidget(m_stapel);
    layout->addWidget(m_pijlNaarAchter);
    layout->addStretch();

    m_structuur = structuur();
    maakNieuweVoorkant();
    pasStijlToe();
    toonVoorkant();

    m_ontwerp.voegListenerToe(*this);
}

MachineView::~MachineView()
{
    m_ontwerp.verwijderListener(*this);
}

AutomaatOntwerp &MachineView::getOntwerp() const
{
    return m_ontwerp;
}

// ---------------------------------------------------------------------------
// Doorgeven
// ---------------------------------------------------------------------------

void MachineView::toonMelding(const QString &tekst)
{
    m_voorkant->toonMelding(tekst);
}

void MachineView::toonInUitgiftevak(const QString &tekst)
{
    m_voorkant->toonInUitgiftevak(tekst);
}

void MachineView::toonGeldbeheer(const Geldbeheer &geldbeheer)
{
    m_achterkant->toonGeldbeheer(geldbeheer);
}

void MachineView::voegLogToe(const QString &regel)
{
    m_achterkant->voegLogToe(regel);
}

// ---------------------------------------------------------------------------
// Observer
// ---------------------------------------------------------------------------

void MachineView::automaatGewijzigd()
{
    const QString nieuweStructuur = structuur();
    if (nieuweStructuur != m_structuur) {
        m_structuur = nieuweStructuur;
        maakNieuweVoorkant(); // toont meteen alles
    } else {
        m_voorkant->werkBij();
    }
    m_achterkant->werkBij();

    if (m_ontwerp.getKleurRgb() != m_kleur)
        pasStijlToe();

    emit ontwerpGewijzigd();
}

void MachineView::maakNieuweVoorkant()
{
    const bool achterkantZichtbaar = m_voorkant && m_stapel->currentWidget() == m_achterkant;

    auto *nieuw = new MachineVoorkant(m_ontwerp, m_stapel);
    connect(nieuw, &MachineVoorkant::vakGekozen, this, &MachineView::vakGekozen);
    connect(nieuw, &MachineVoorkant::supplementenGewijzigd, this, &MachineView::supplementenGewijzigd);
    connect(nieuw, &MachineVoorkant::muntIngeworpen, this, &MachineView::muntIngeworpen);
    connect(nieuw, &MachineVoorkant::biljetIngevoerd, this, &MachineView::biljetIngevoerd);
    connect(nieuw, &MachineVoorkant::contactloosGevraagd, this, &MachineView::contactloosGevraagd);
    connect(nieuw, &MachineVoorkant::annuleerGevraagd, this, &MachineView::annuleerGevraagd);
    connect(nieuw, &MachineVoorkant::productUitgenomen, this, &MachineView::productUitgenomen);
    m_stapel->insertWidget(0, nieuw);

    if (m_voorkant) {
        m_stapel->removeWidget(m_voorkant);
        m_voorkant->deleteLater(); // veilig, ook als we vanuit een van zijn signals komen
    }
    m_voorkant = nieuw;

    if (achterkantZichtbaar)
        m_stapel->setCurrentWidget(m_achterkant);
    else
        m_stapel->setCurrentWidget(m_voorkant);
}

QString MachineView::structuur() const
{
    return QStringLiteral("%1x%2|%3%4%5|%6")
        .arg(m_ontwerp.getRijen())
        .arg(m_ontwerp.getKolommen())
        .arg(static_cast<int>(m_ontwerp.biedtAan(Betaalwijze::Munten)))
        .arg(static_cast<int>(m_ontwerp.biedtAan(Betaalwijze::Biljetten)))
        .arg(static_cast<int>(m_ontwerp.biedtAan(Betaalwijze::Contactloos)))
        .arg(static_cast<int>(m_ontwerp.heeftKoffieOpties()));
}

// ---------------------------------------------------------------------------
// Omdraaien
// ---------------------------------------------------------------------------

void MachineView::toonVoorkant()
{
    m_stapel->setCurrentWidget(m_voorkant);
    m_pijlNaarVoor->hide();
    m_pijlNaarAchter->show();
}

void MachineView::toonAchterkant()
{
    m_stapel->setCurrentWidget(m_achterkant);
    m_pijlNaarAchter->hide();
    m_pijlNaarVoor->show();
}

QToolButton *MachineView::maakPijl(const QString &symbool, const QString &uitleg)
{
    auto *pijl = new QToolButton(this);
    pijl->setObjectName(QStringLiteral("pijl"));
    pijl->setText(symbool);
    pijl->setToolTip(uitleg);
    pijl->setCursor(Qt::PointingHandCursor);
    pijl->setFixedSize(48, 140);

    QSizePolicy beleid = pijl->sizePolicy();
    beleid.setRetainSizeWhenHidden(true);
    pijl->setSizePolicy(beleid);
    return pijl;
}

// ---------------------------------------------------------------------------
// Stijl
// ---------------------------------------------------------------------------

void MachineView::pasStijlToe()
{
    m_kleur = m_ontwerp.getKleurRgb();
    const QColor basis = QColor::fromRgb(m_kleur);
    const QString kleur = basis.name();
    const QString licht = basis.lighter(125).name();
    const QString donker = basis.darker(160).name();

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
QLabel#machineTitel {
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
QToolButton#gleuf {
    background: #15181c;
    color: #c9d1d9;
    border: 1px solid #0b0e11;
    border-radius: 4px;
    padding: 5px 2px;
}
QToolButton#gleuf:hover {
    border-color: %1;
}
QToolButton#gleuf::menu-indicator {
    image: none;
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
    color: #8a929c;
}
QLabel#melding {
    color: #e74c3c;
    font-weight: 600;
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
