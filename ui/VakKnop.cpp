#include "VakKnop.h"

#include "Bedragweergave.h"
#include "Productsprites.h"
#include "VakOntwerp.h"

#include <QIcon>
#include <QPixmap>
#include <QResizeEvent>
#include <QStyle>

#include <algorithm>

VakKnop::VakKnop(const QString &code, QWidget *parent)
    : QToolButton(parent)
    , m_code(code)
{
    setObjectName(QStringLiteral("vak"));
    // Ignored: alle vakken even groot, ongeacht de lengte van de tekst.
    setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    setMinimumSize(36, 36);
    // Enkel weergave: de klant kiest een product door de code op het keypad
    // in te geven, niet door op het vak te klikken.
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setFocusPolicy(Qt::NoFocus);
    setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    setIconSize(QSize(kIconGrootte, kIconGrootte));
    schrijfTekst();
}

const QString &VakKnop::getCode() const
{
    return m_code;
}

void VakKnop::toon(const VakOntwerp &vak)
{
    m_product = QString::fromStdString(vak.getProductNaam());
    m_prijs = vak.heeftProduct() ? Bedragweergave::alsTekst(vak.getPrijsCent()) : QString();
    setToolTip(vak.heeftProduct()
                   ? tr("%1 – nog %2 van %3")
                         .arg(m_product, QString::number(vak.getVoorraad()),
                              QString::number(vak.getCapaciteit()))
                   : tr("Vak %1 is leeg").arg(m_code));

    // Pixel-art van het product als icoon; leeg vak: geen icoon.
    if (vak.heeftProduct()) {
        const QImage beeld = Productsprites::voorProduct(vak.getProductNaam())
                                 .afbeelding()
                                 .scaled(QSize(kIconGrootte, kIconGrootte), Qt::KeepAspectRatio,
                                         Qt::FastTransformation);
        setIcon(QIcon(QPixmap::fromImage(beeld)));
    } else {
        setIcon(QIcon());
    }

    // Stylesheet-selector [leeg="true"]: opnieuw toepassen na een wijziging.
    const bool leeg = !vak.heeftProduct() || vak.isUitverkocht();
    if (property("leeg").toBool() != leeg) {
        setProperty("leeg", leeg);
        style()->unpolish(this);
        style()->polish(this);
    }
    schrijfTekst();
}

void VakKnop::resizeEvent(QResizeEvent *event)
{
    QToolButton::resizeEvent(event);
    schrijfTekst(); // de beschikbare breedte is veranderd
}

void VakKnop::schrijfTekst()
{
    if (m_product.isEmpty()) {
        setText(m_code + QStringLiteral("\n—"));
        return;
    }
    const int breedte = std::max(0, width() - kMarge);
    QString kort = fontMetrics().elidedText(m_product, Qt::ElideRight, breedte);
    kort.replace(QLatin1Char('&'), QStringLiteral("&&")); // geen sneltoets-teken
    setText(QStringLiteral("%1\n%2\n%3").arg(m_code, kort, m_prijs));
}
