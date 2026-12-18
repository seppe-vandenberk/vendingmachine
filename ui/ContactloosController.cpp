#include "ContactloosController.h"

#include "AutomaatOntwerp.h"
#include "Bedragweergave.h"
#include "BetalingListener.h"
#include "MachineView.h"

ContactloosController::ContactloosController(MachineView &view,
                                             BetaalTerminal &terminal,
                                             BetalingListener &listener)
    : QObject(&view)
    , m_view(view)
    , m_betaling(terminal)
{
    m_betaling.voegListenerToe(listener);

    connect(&view, &MachineView::vakGekozen, this, &ContactloosController::kiesVak);
    connect(&view, &MachineView::contactloosGevraagd, this, &ContactloosController::betaal);
    connect(&view, &MachineView::annuleerGevraagd, this, &ContactloosController::annuleer);
}

void ContactloosController::kiesVak(const QString &code)
{
    // De voorkant toont zelf al "leeg vak" of "uitverkocht"; enkel onthouden
    // als er echt iets te koop is.
    m_gekozenVak = isBeschikbaar(code) ? code : QString();
}

void ContactloosController::betaal()
{
    if (m_gekozenVak.isEmpty() || !isBeschikbaar(m_gekozenVak)) {
        m_gekozenVak.clear();
        m_view.toonMelding(tr("Kies eerst een product"));
        return;
    }

    const VakOntwerp &vak = m_view.getOntwerp().getVak(m_gekozenVak.toStdString());
    const int prijsCent = vak.getPrijsCent();
    const QString product = QString::fromStdString(vak.getProductNaam());

    m_betaling.start(prijsCent);
    m_betaling.ontvang(prijsCent); // vraagt autorisatie aan de terminal

    if (m_betaling.isVoldaan()) {
        m_betaling.voltooi(); // → BetalingListener: akkoord + succesdeuntje
        m_view.toonMelding(tr("%1  %2\nBetaald: %3\nBedankt!")
                               .arg(m_gekozenVak, product, Bedragweergave::alsTekst(prijsCent)));
        m_gekozenVak.clear();
        return;
    }

    const auto antwoord = m_betaling.getLaatsteAntwoord();
    m_betaling.annuleer();
    m_view.toonMelding(tr("%1  %2\n%3\nProbeer opnieuw of annuleer")
                           .arg(m_gekozenVak, product,
                                weigeringsreden(antwoord.value_or(TerminalAntwoord::Geweigerd))));
}

void ContactloosController::annuleer()
{
    if (m_betaling.isBezig()) {
        m_betaling.annuleer();
    }
    m_gekozenVak.clear();
}

bool ContactloosController::isBeschikbaar(const QString &code) const
{
    const AutomaatOntwerp &ontwerp = m_view.getOntwerp();
    const std::string vakCode = code.toStdString();
    if (!ontwerp.heeftVak(vakCode)) {
        return false;
    }
    const VakOntwerp &vak = ontwerp.getVak(vakCode);
    return vak.heeftProduct() && !vak.isUitverkocht();
}

QString ContactloosController::weigeringsreden(TerminalAntwoord antwoord)
{
    return antwoord == TerminalAntwoord::SaldoTeLaag ? tr("Saldo te laag") : tr("Kaart geweigerd");
}
