#include "GeluidDemoVenster.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

GeluidDemoVenster::GeluidDemoVenster(QWidget *parent)
    : QWidget(parent)
    , m_geluiden(m_speler)
    , m_muntbetaling(m_geldbeheer)
    , m_briefgeldbetaling(m_geldbeheer)
    , m_contactlozeBetaling(m_terminal)
{
    setWindowTitle(tr("Betaalgeluiden – demo"));

    // Genoeg wisselgeld, zodat biljetten aanvaard worden (FR2).
    for (Munt munt : alleMunten) {
        m_geldbeheer.vulBuisjeAan(munt, 20);
    }

    m_muntbetaling.voegListenerToe(m_geluiden);
    m_briefgeldbetaling.voegListenerToe(m_geluiden);
    m_contactlozeBetaling.voegListenerToe(m_geluiden);

    auto *layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel(tr("Elke knop doet een echte betaling en speelt de geluiden af."), this));

    auto *munt = new QPushButton(tr("Munt van € 1 ingooien  (product van € 2: 2× klikken)"), this);
    auto *biljet = new QPushButton(tr("Biljet van € 5 invoeren  (product van € 3,50)"), this);
    auto *contactloos = new QPushButton(tr("Contactloos € 2,50 – goedgekeurd"), this);
    auto *geweigerd = new QPushButton(tr("Contactloos € 2,50 – geweigerd (geen geluid)"), this);

    connect(munt, &QPushButton::clicked, this, &GeluidDemoVenster::gooiMuntIn);
    connect(biljet, &QPushButton::clicked, this, &GeluidDemoVenster::voerBiljetIn);
    connect(contactloos, &QPushButton::clicked, this,
            [this] { betaalContactloos(TerminalAntwoord::Goedgekeurd); });
    connect(geweigerd, &QPushButton::clicked, this,
            [this] { betaalContactloos(TerminalAntwoord::Geweigerd); });

    for (QPushButton *knop : {munt, biljet, contactloos, geweigerd}) {
        knop->setMinimumHeight(40);
        layout->addWidget(knop);
    }

    m_status = new QLabel(this);
    m_status->setWordWrap(true);
    layout->addWidget(m_status);
    toonStatus(tr("Klaar."));
    resize(420, 300);
}

void GeluidDemoVenster::gooiMuntIn()
{
    if (!m_muntbetaling.isBezig()) {
        m_muntbetaling.start(muntPrijsCent);
    }
    m_muntbetaling.ontvang(100);
    if (m_muntbetaling.isVoldaan()) {
        m_muntbetaling.voltooi();
        toonStatus(tr("Munten: betaling gelukt!"));
    } else {
        toonStatus(tr("Munten: nog € %1 te betalen.")
                       .arg(m_muntbetaling.getResterendCent() / 100.0, 0, 'f', 2));
    }
}

void GeluidDemoVenster::voerBiljetIn()
{
    m_briefgeldbetaling.start(biljetPrijsCent);
    m_briefgeldbetaling.ontvang(500);
    const std::vector<int> wisselgeld = m_briefgeldbetaling.voltooi();
    toonStatus(tr("Biljet: betaling gelukt, %1 munt(en) wisselgeld.").arg(wisselgeld.size()));
}

void GeluidDemoVenster::betaalContactloos(TerminalAntwoord antwoord)
{
    m_terminal.setVolgendAntwoord(antwoord);
    m_contactlozeBetaling.start(contactloosPrijsCent);
    m_contactlozeBetaling.ontvang(contactloosPrijsCent);

    if (m_contactlozeBetaling.isVoldaan()) {
        m_contactlozeBetaling.voltooi();
        toonStatus(tr("Contactloos: betaling gelukt!"));
    } else {
        m_contactlozeBetaling.annuleer();
        toonStatus(tr("Contactloos: kaart geweigerd."));
    }
}

void GeluidDemoVenster::toonStatus(const QString &tekst)
{
    m_status->setText(tekst);
}
