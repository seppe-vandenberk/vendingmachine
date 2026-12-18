#include "MachineVoorkant.h"

#include "AutomaatOntwerp.h"
#include "Bedragweergave.h"
#include "Biljet.h"
#include "Keypad.h"
#include "Munt.h"
#include "VakKnop.h"

#include <QGridLayout>
#include <QParallelAnimationGroup>
#include <QPropertyAnimation>
#include <QSequentialAnimationGroup>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QPushButton>
#include <QSlider>
#include <QToolButton>
#include <QVBoxLayout>

MachineVoorkant::MachineVoorkant(const AutomaatOntwerp &ontwerp, QWidget *parent)
    : QFrame(parent)
    , m_ontwerp(ontwerp)
{
    setObjectName(QStringLiteral("machineBody"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(18, 14, 18, 18);
    layout->setSpacing(12);

    m_titel = new QLabel(this);
    m_titel->setObjectName(QStringLiteral("machineTitel"));
    m_titel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_titel);

    auto *midden = new QHBoxLayout;
    midden->setSpacing(12);
    midden->addWidget(maakVitrine(), 1);
    midden->addWidget(maakBedieningspaneel());
    layout->addLayout(midden, 1);
    layout->addLayout(maakUitgiftezone());

    werkBij();
    toonMelding(tr("Kies een product"));
    toonInUitgiftevak(QString());
}

// ---------------------------------------------------------------------------
// Opbouw
// ---------------------------------------------------------------------------

QWidget *MachineVoorkant::maakVitrine()
{
    auto *vitrine = new QFrame(this);
    vitrine->setObjectName(QStringLiteral("vitrine"));

    auto *grid = new QGridLayout(vitrine);
    grid->setContentsMargins(8, 8, 8, 8);
    grid->setSpacing(6);

    for (int rij = 0; rij < m_ontwerp.getRijen(); ++rij) {
        for (int kolom = 0; kolom < m_ontwerp.getKolommen(); ++kolom) {
            const QString code = QString::fromStdString(AutomaatOntwerp::codeVoor(rij, kolom));
            auto *knop = new VakKnop(code, vitrine); // enkel weergave
            grid->addWidget(knop, rij, kolom);
            m_vakKnoppen.insert(code, knop);
        }
    }
    return vitrine;
}

QWidget *MachineVoorkant::maakBedieningspaneel()
{
    auto *paneel = new QFrame(this);
    paneel->setObjectName(QStringLiteral("paneel"));
    paneel->setFixedWidth(175);

    auto *layout = new QVBoxLayout(paneel);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->setSpacing(8);

    m_display = new QLabel(paneel);
    m_display->setObjectName(QStringLiteral("display"));
    m_display->setWordWrap(true);
    m_display->setMinimumHeight(56);
    m_display->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    layout->addWidget(m_display);

    if (m_ontwerp.heeftKoffieOpties())
        layout->addLayout(maakKoffieOpties(paneel));

    m_keypad = new Keypad(m_ontwerp.getRijen(), m_ontwerp.getKolommen(), paneel);
    connect(m_keypad, &Keypad::invoerGewijzigd, this,
            [this](const QString &invoer) { toonMelding(tr("Code: %1").arg(invoer)); });
    connect(m_keypad, &Keypad::gewist, this, [this] { toonMelding(tr("Kies een product")); });
    connect(m_keypad, &Keypad::codeBevestigd, this, &MachineVoorkant::codeIngevoerd);
    layout->addWidget(m_keypad);

    layout->addWidget(maakBetaalzone(paneel));

    auto *annuleer = new QPushButton(tr("Annuleer"), paneel);
    annuleer->setObjectName(QStringLiteral("annuleer"));
    annuleer->setCursor(Qt::PointingHandCursor);
    connect(annuleer, &QPushButton::clicked, this, [this] {
        m_keypad->wis();
        emit annuleerGevraagd();
    });
    layout->addWidget(annuleer);

    layout->addStretch();

    auto *wisselgeld = new QLabel(tr("Wisselgeld"), paneel);
    wisselgeld->setObjectName(QStringLiteral("bakje"));
    wisselgeld->setAlignment(Qt::AlignCenter);
    wisselgeld->setFixedHeight(36);
    layout->addWidget(wisselgeld);

    return paneel;
}

QGridLayout *MachineVoorkant::maakKoffieOpties(QWidget *ouder)
{
    auto *grid = new QGridLayout;
    grid->setHorizontalSpacing(6);
    grid->setVerticalSpacing(2);

    auto *melk = new QSlider(Qt::Horizontal, ouder);
    melk->setRange(0, kMaxMelk);
    auto *suiker = new QSlider(Qt::Horizontal, ouder);
    suiker->setRange(0, kMaxSuiker);
    for (QSlider *schuif : {melk, suiker}) {
        schuif->setPageStep(1);
        connect(schuif, &QSlider::valueChanged, this, [this, melk, suiker] {
            emit supplementenGewijzigd(melk->value(), suiker->value());
        });
    }

    grid->addWidget(new QLabel(tr("Melk"), ouder), 0, 0);
    grid->addWidget(melk, 0, 1);
    grid->addWidget(new QLabel(tr("Suiker"), ouder), 1, 0);
    grid->addWidget(suiker, 1, 1);
    return grid;
}

QWidget *MachineVoorkant::maakBetaalzone(QWidget *ouder)
{
    auto *zone = new QWidget(ouder);
    auto *layout = new QVBoxLayout(zone);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(6);

    auto *titel = new QLabel(tr("Betalen"), zone);
    titel->setObjectName(QStringLiteral("sectieTitel"));
    layout->addWidget(titel);

    auto *gleuven = new QHBoxLayout;
    gleuven->setSpacing(4);
    if (m_ontwerp.biedtAan(Betaalwijze::Munten)) {
        std::vector<int> munten;
        for (Munt munt : alleMunten)
            munten.push_back(static_cast<int>(munt));
        gleuven->addWidget(maakGleuf(tr("Munten"), munten, &MachineVoorkant::muntIngeworpen, zone));
    }
    if (m_ontwerp.biedtAan(Betaalwijze::Biljetten)) {
        std::vector<int> biljetten;
        for (Biljet biljet : alleBiljetten)
            biljetten.push_back(static_cast<int>(biljet));
        gleuven->addWidget(maakGleuf(tr("Biljetten"), biljetten, &MachineVoorkant::biljetIngevoerd, zone));
    }
    layout->addLayout(gleuven);

    if (m_ontwerp.biedtAan(Betaalwijze::Contactloos)) {
        auto *contactloos = new QPushButton(tr("Contactloos"), zone);
        contactloos->setCursor(Qt::PointingHandCursor);
        connect(contactloos, &QPushButton::clicked, this, &MachineVoorkant::contactloosGevraagd);
        layout->addWidget(contactloos);
    }
    return zone;
}

QToolButton *MachineVoorkant::maakGleuf(const QString &tekst,
                                        const std::vector<int> &coupuresCent,
                                        void (MachineVoorkant::*signaal)(int),
                                        QWidget *ouder)
{
    auto *gleuf = new QToolButton(ouder);
    gleuf->setObjectName(QStringLiteral("gleuf"));
    gleuf->setText(tekst);
    gleuf->setToolTip(tr("Klik om geld in te werpen"));
    gleuf->setCursor(Qt::PointingHandCursor);
    gleuf->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    gleuf->setPopupMode(QToolButton::InstantPopup);

    auto *menu = new QMenu(gleuf);
    for (int bedrag : coupuresCent) {
        menu->addAction(Bedragweergave::alsTekst(bedrag), this,
                        [this, signaal, bedrag] { emit (this->*signaal)(bedrag); });
    }
    gleuf->setMenu(menu);
    return gleuf;
}

QHBoxLayout *MachineVoorkant::maakUitgiftezone()
{
    auto *zone = new QHBoxLayout;
    zone->setSpacing(8);

    m_uitgifte = new QLabel(this);
    m_uitgifte->setObjectName(QStringLiteral("uitgifte"));
    m_uitgifte->setAlignment(Qt::AlignCenter);
    m_uitgifte->setFixedHeight(64);
    zone->addWidget(m_uitgifte, 1);

    auto *uitnemen = new QPushButton(tr("Uitnemen"), this);
    uitnemen->setObjectName(QStringLiteral("uitnemen"));
    uitnemen->setCursor(Qt::PointingHandCursor);
    uitnemen->setFixedHeight(64);
    connect(uitnemen, &QPushButton::clicked, this, [this] {
        toonInUitgiftevak(QString());
        emit productUitgenomen();
    });
    zone->addWidget(uitnemen);
    return zone;
}

// ---------------------------------------------------------------------------
// Tonen
// ---------------------------------------------------------------------------

void MachineVoorkant::werkBij()
{
    m_titel->setText(QString::fromStdString(m_ontwerp.getNaam()).trimmed().toUpper());
    for (const VakOntwerp &vak : m_ontwerp.getVakken()) {
        VakKnop *knop = m_vakKnoppen.value(QString::fromStdString(vak.getCode()));
        if (knop)
            knop->toon(vak);
    }
}

void MachineVoorkant::toonMelding(const QString &tekst)
{
    m_display->setText(tekst);
}

void MachineVoorkant::toonInUitgiftevak(const QString &tekst)
{
    if (tekst.isEmpty()) {
        m_uitgifte->setText(tr("UITGIFTE"));
        return;
    }

    // Het product wordt als visueel object van het gekozen vak naar het
    // uitgifteluik verplaatst. De twee animaties vormen samen het liftplatform.
    m_uitgifte->setText(tr("PRODUCT ONDERWEG…"));

    const QSize productFormaat(48, 30);
    const QSize platformFormaat(64, 8);
    const QPoint startPunt = m_geselecteerdVak
        ? m_geselecteerdVak->mapTo(this, m_geselecteerdVak->rect().center())
        : m_uitgifte->mapTo(this, m_uitgifte->rect().center());
    const QPoint eindPunt = m_uitgifte->mapTo(this, m_uitgifte->rect().center());

    auto *product = new QLabel(tekst, this);
    product->setAlignment(Qt::AlignCenter);
    product->setWordWrap(true);
    product->setStyleSheet(QStringLiteral(
        "QLabel { background: #e8f3ff; color: #17212b; border: 2px solid #6da6d8;"
        " border-radius: 7px; font-weight: 800; padding: 2px; }"));
    product->setGeometry(QRect(startPunt - QPoint(productFormaat.width()/2,
                                                  productFormaat.height()/2),
                               productFormaat));
    product->show();
    product->raise();

    auto *platform = new QFrame(this);
    platform->setStyleSheet(QStringLiteral(
        "QFrame { background: #8b969f; border: 2px solid #d5dce2; border-radius: 3px; }"));
    platform->setGeometry(QRect(startPunt - QPoint(platformFormaat.width()/2, -8),
                                platformFormaat));
    platform->show();
    platform->raise();
    product->raise();

    const QPoint tussenPunt(eindPunt.x(),
                            qMax(startPunt.y(), eindPunt.y()) - 18);
    const QPoint productStart = product->pos();
    const QPoint platformStart = platform->pos();
    const QPoint productTussen = tussenPunt - QPoint(productFormaat.width()/2,
                                                       productFormaat.height()/2);
    const QPoint platformTussen = tussenPunt - QPoint(platformFormaat.width()/2, -8);
    const QPoint productEind = eindPunt - QPoint(productFormaat.width()/2,
                                                  productFormaat.height()/2);
    const QPoint platformEind = eindPunt - QPoint(platformFormaat.width()/2, -8);

    auto *beweging = new QSequentialAnimationGroup(this);
    auto *daalFase = new QParallelAnimationGroup(beweging);
    auto *productDaal = new QPropertyAnimation(product, "pos", daalFase);
    productDaal->setDuration(420);
    productDaal->setStartValue(productStart);
    productDaal->setEndValue(productTussen);
    auto *platformDaal = new QPropertyAnimation(platform, "pos", daalFase);
    platformDaal->setDuration(420);
    platformDaal->setStartValue(platformStart);
    platformDaal->setEndValue(platformTussen);
    daalFase->addAnimation(productDaal);
    daalFase->addAnimation(platformDaal);

    auto *naarLuikFase = new QParallelAnimationGroup(beweging);
    auto *productNaarLuik = new QPropertyAnimation(product, "pos", naarLuikFase);
    productNaarLuik->setDuration(520);
    productNaarLuik->setStartValue(productTussen);
    productNaarLuik->setEndValue(productEind);
    auto *platformNaarLuik = new QPropertyAnimation(platform, "pos", naarLuikFase);
    platformNaarLuik->setDuration(520);
    platformNaarLuik->setStartValue(platformTussen);
    platformNaarLuik->setEndValue(platformEind);
    naarLuikFase->addAnimation(productNaarLuik);
    naarLuikFase->addAnimation(platformNaarLuik);

    beweging->addAnimation(daalFase);
    beweging->addAnimation(naarLuikFase);
    connect(beweging, &QSequentialAnimationGroup::finished, this,
            [this, product, platform, beweging, tekst] {
        product->deleteLater();
        platform->deleteLater();
        beweging->deleteLater();
        m_uitgifte->setText(tekst);
        m_geselecteerdVak = nullptr;
    });
    beweging->start();
}

// ---------------------------------------------------------------------------
// Klantacties
// ---------------------------------------------------------------------------

void MachineVoorkant::kiesVak(const QString &code)
{
    m_geselecteerdVak = m_vakKnoppen.value(code, nullptr);
    const VakOntwerp &vak = m_ontwerp.getVak(code.toStdString());
    const QString product = QString::fromStdString(vak.getProductNaam());

    if (!vak.heeftProduct())
        toonMelding(tr("%1\nLeeg vak").arg(code));
    else if (vak.isUitverkocht())
        toonMelding(tr("%1  %2\nUitverkocht").arg(code, product));
    else
        toonMelding(tr("%1  %2\n%3").arg(code, product, Bedragweergave::alsTekst(vak.getPrijsCent())));

    emit vakGekozen(code);
}

void MachineVoorkant::codeIngevoerd(const QString &code)
{
    if (m_ontwerp.heeftVak(code.toStdString()))
        kiesVak(code);
    else
        toonMelding(tr("Ongeldige code\n%1").arg(code.isEmpty() ? QStringLiteral("—") : code));
}
