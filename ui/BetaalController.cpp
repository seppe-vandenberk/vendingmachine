#include "BetaalController.h"

#include "AutomaatOntwerp.h"
#include "Bedragweergave.h"
#include "BetalingListener.h"
#include "MachineView.h"
#include "Munt.h"

#include <numeric>

BetaalController::BetaalController(MachineView &view,
                                   BetaalTerminal &terminal,
                                   BetalingListener &listener)
    : QObject(&view)
    , m_view(view)
    , m_muntbetaling(m_geldbeheer)
    , m_briefgeldbetaling(m_geldbeheer)
    , m_contactlozeBetaling(terminal)
{
    // Een automaat start met wisselgeld in de buisjes (FR2).
    for (Munt munt : alleMunten) {
        m_geldbeheer.vulBuisjeAan(munt, kStartaantalPerBuisje);
    }

    for (AbstracteBetaling *betaling : std::initializer_list<AbstracteBetaling *>{
             &m_muntbetaling, &m_briefgeldbetaling, &m_contactlozeBetaling}) {
        betaling->voegListenerToe(listener);
    }

    connect(&view, &MachineView::vakGekozen, this, &BetaalController::kiesVak);
    connect(&view, &MachineView::muntIngeworpen, this, &BetaalController::werpMuntIn);
    connect(&view, &MachineView::biljetIngevoerd, this, &BetaalController::voerBiljetIn);
    connect(&view, &MachineView::contactloosGevraagd, this, &BetaalController::betaalContactloos);
    connect(&view, &MachineView::annuleerGevraagd, this, &BetaalController::annuleer);
    connect(&view, &MachineView::buisjesAanvullenGevraagd, this, &BetaalController::vulBuisjesAan);
    connect(&view, &MachineView::kassaLegenGevraagd, this, &BetaalController::legeKassa);

    toonGeld();
}

const Geldbeheer &BetaalController::getGeldbeheer() const
{
    return m_geldbeheer;
}

// ---------------------------------------------------------------------------
// Reacties op de view
// ---------------------------------------------------------------------------

void BetaalController::kiesVak(const QString &code)
{
    if (betalingMetGeld()) {
        m_view.toonMelding(tr("%1\nBetaling bezig\nAnnuleer om te wijzigen").arg(keuzeTekst()));
        return;
    }
    // De voorkant toont zelf al "leeg vak" of "uitverkocht"; enkel onthouden
    // als er echt iets te koop is.
    m_gekozenVak = isBeschikbaar(code) ? code : QString();
}

void BetaalController::werpMuntIn(int bedragCent)
{
    ontvangCash(m_muntbetaling, bedragCent, tr("Munt"));
}

void BetaalController::voerBiljetIn(int bedragCent)
{
    ontvangCash(m_briefgeldbetaling, bedragCent, tr("Biljet"));
}

void BetaalController::betaalContactloos()
{
    if (m_gekozenVak.isEmpty() || !isBeschikbaar(m_gekozenVak)) {
        m_gekozenVak.clear();
        m_view.toonMelding(tr("Kies eerst een product"));
        return;
    }
    if (betalingMetGeld()) {
        m_view.toonMelding(tr("%1\nEr is al geld ingeworpen\nAnnuleer om contactloos te betalen")
                               .arg(keuzeTekst()));
        return;
    }

    const int prijs = prijsVanKeuze();
    m_contactlozeBetaling.start(prijs);
    m_contactlozeBetaling.ontvang(prijs); // vraagt autorisatie aan de terminal

    if (m_contactlozeBetaling.isVoldaan()) {
        rondAf(m_contactlozeBetaling, tr("contactloos"));
        return;
    }

    const auto antwoord = m_contactlozeBetaling.getLaatsteAntwoord();
    m_contactlozeBetaling.annuleer();
    m_view.toonMelding(tr("%1\n%2\nProbeer opnieuw of annuleer")
                           .arg(keuzeTekst(), antwoord == TerminalAntwoord::SaldoTeLaag
                                                  ? tr("Saldo te laag")
                                                  : tr("Kaart geweigerd")));
}

void BetaalController::annuleer()
{
    std::vector<int> terug;
    for (ContanteBetaling *betaling : {static_cast<ContanteBetaling *>(&m_muntbetaling),
                                       static_cast<ContanteBetaling *>(&m_briefgeldbetaling)}) {
        if (betaling->isBezig()) {
            const std::vector<int> geld = betaling->annuleer();
            terug.insert(terug.end(), geld.begin(), geld.end());
        }
    }
    if (m_contactlozeBetaling.isBezig()) {
        m_contactlozeBetaling.annuleer();
    }
    m_gekozenVak.clear();

    if (!terug.empty()) {
        m_view.toonMelding(tr("Geannuleerd\nTeruggegeven: %1").arg(Bedragweergave::alsTekst(som(terug))));
    }
}

void BetaalController::vulBuisjesAan()
{
    int aangevuld = 0;
    for (Munt munt : alleMunten) {
        const int ontbrekend = m_geldbeheer.getCapaciteitPerBuisje() - m_geldbeheer.getAantalInBuisje(munt);
        if (ontbrekend > 0) {
            m_geldbeheer.vulBuisjeAan(munt, ontbrekend);
            aangevuld += ontbrekend * static_cast<int>(munt);
        }
    }
    m_view.voegLogToe(tr("Buisjes aangevuld: %1").arg(Bedragweergave::alsTekst(aangevuld)));
    toonGeld();
}

void BetaalController::legeKassa()
{
    int totaal = 0;
    for (const auto &[coupure, aantal] : m_geldbeheer.legeKassa()) {
        totaal += coupure * aantal;
    }
    m_view.voegLogToe(tr("Kassa geleegd: %1").arg(Bedragweergave::alsTekst(totaal)));
    toonGeld();
}

// ---------------------------------------------------------------------------
// Gedeelde stappen
// ---------------------------------------------------------------------------

void BetaalController::ontvangCash(ContanteBetaling &betaling, int bedragCent, const QString &soort)
{
    const QString teruggegeven = tr("%1 teruggegeven: %2").arg(soort, Bedragweergave::alsTekst(bedragCent));

    if (m_gekozenVak.isEmpty() || !isBeschikbaar(m_gekozenVak)) {
        m_gekozenVak.clear();
        m_view.toonMelding(tr("Kies eerst een product\n%1").arg(teruggegeven));
        return;
    }
    const AbstracteBetaling *bezig = betalingMetGeld();
    if (bezig && bezig != &betaling) {
        m_view.toonMelding(tr("Eén betaalwijze per aankoop\n%1").arg(teruggegeven));
        return;
    }

    if (!betaling.isBezig()) {
        betaling.start(prijsVanKeuze());
    }
    const BetalingControle controle = betaling.controleer(bedragCent);
    if (controle != BetalingControle::Aanvaard) {
        if (betaling.getOntvangenCent() == 0) {
            betaling.annuleer(); // er zat nog niets in: niets "half" laten staan
        }
        m_view.toonMelding(tr("%1\n%2\n%3").arg(keuzeTekst(), reden(controle), teruggegeven));
        return;
    }

    betaling.ontvang(bedragCent); // → BetalingListener: munt- of biljetgeluid
    if (betaling.isVoldaan()) {
        rondAf(betaling, soort == tr("Munt") ? tr("munten") : tr("biljet"));
    } else {
        m_view.toonMelding(tr("%1\nBetaald: %2\nNog te betalen: %3")
                               .arg(keuzeTekst(),
                                    Bedragweergave::alsTekst(betaling.getOntvangenCent()),
                                    Bedragweergave::alsTekst(betaling.getResterendCent())));
    }
}

void BetaalController::rondAf(AbstracteBetaling &betaling, const QString &betaalwijze)
{
    const QString keuze = keuzeTekst();
    const QString prijs = Bedragweergave::alsTekst(prijsVanKeuze());

    const std::vector<int> wisselgeld = betaling.voltooi(); // → succesdeuntje
    const int wisselgeldCent = som(wisselgeld);

    m_view.toonMelding(wisselgeldCent > 0
                           ? tr("%1\nBetaald!\nWisselgeld: %2").arg(keuze, Bedragweergave::alsTekst(wisselgeldCent))
                           : tr("%1\nBetaald!\nBedankt!").arg(keuze));
    m_view.voegLogToe(tr("Verkocht: %1 voor %2 (%3)").arg(keuze, prijs, betaalwijze));
    m_gekozenVak.clear();
    toonGeld();
}

const AbstracteBetaling *BetaalController::betalingMetGeld() const
{
    for (const AbstracteBetaling *betaling : std::initializer_list<const AbstracteBetaling *>{
             &m_muntbetaling, &m_briefgeldbetaling, &m_contactlozeBetaling}) {
        if (betaling->isBezig() && betaling->getOntvangenCent() > 0) {
            return betaling;
        }
    }
    return nullptr;
}

bool BetaalController::isBeschikbaar(const QString &code) const
{
    const AutomaatOntwerp &ontwerp = m_view.getOntwerp();
    const std::string vakCode = code.toStdString();
    if (!ontwerp.heeftVak(vakCode)) {
        return false;
    }
    const VakOntwerp &vak = ontwerp.getVak(vakCode);
    return vak.heeftProduct() && !vak.isUitverkocht();
}

int BetaalController::prijsVanKeuze() const
{
    return m_view.getOntwerp().getVak(m_gekozenVak.toStdString()).getPrijsCent();
}

QString BetaalController::keuzeTekst() const
{
    const VakOntwerp &vak = m_view.getOntwerp().getVak(m_gekozenVak.toStdString());
    return tr("%1  %2").arg(m_gekozenVak, QString::fromStdString(vak.getProductNaam()));
}

void BetaalController::toonGeld()
{
    m_view.toonGeldbeheer(m_geldbeheer);
}

int BetaalController::som(const std::vector<int> &coupures)
{
    return std::accumulate(coupures.begin(), coupures.end(), 0);
}

QString BetaalController::reden(BetalingControle controle)
{
    switch (controle) {
    case BetalingControle::GepastBetalen:
        return tr("Gepast betalen a.u.b.");
    case BetalingControle::OngeldigBedrag:
        return tr("Ongeldig geld");
    case BetalingControle::AlBetaald:
        return tr("Al betaald");
    case BetalingControle::GeenBetalingBezig:
    case BetalingControle::Aanvaard:
        break;
    }
    return tr("Niet aanvaard");
}
