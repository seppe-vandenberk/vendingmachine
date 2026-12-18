#include "UitgifteAnimatie.h"

#include "Productsprites.h"

#include <QPainter>
#include <QPaintEvent>

#include <algorithm>
#include <cmath>

namespace {
constexpr double kPi = 3.14159265358979323846;
} // namespace

UitgifteAnimatie::UitgifteAnimatie(QWidget *parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("uitgifte"));
    setMinimumHeight(90);
    m_timer.setInterval(kStapMs);
    connect(&m_timer, &QTimer::timeout, this, &UitgifteAnimatie::volgendeStap);
}

void UitgifteAnimatie::setTekst(const QString &tekst)
{
    m_tekst = tekst;
    update();
}

void UitgifteAnimatie::start(const std::string &productNaam, Leveringssysteem systeem)
{
    m_sprite.emplace(Productsprites::voorProduct(productNaam));
    m_systeem = systeem;
    m_stap = 0;
    m_bezig = true;
    m_ligtProduct = false;
    m_timer.start();
    update();
}

void UitgifteAnimatie::reset()
{
    m_timer.stop();
    m_sprite.reset();
    m_bezig = false;
    m_ligtProduct = false;
    update();
}

bool UitgifteAnimatie::isBezig() const
{
    return m_bezig;
}

void UitgifteAnimatie::volgendeStap()
{
    ++m_stap;
    if (m_stap >= kAantalStappen) {
        m_timer.stop();
        m_bezig = false;
        m_ligtProduct = true;
        update();
        emit animatieKlaar();
        return;
    }
    update();
}

// t = 0 → begin van de beweging, t = 1 → product ligt in het vak.
QPoint UitgifteAnimatie::positieVoor(double t, const QSize &spriteGrootte) const
{
    const int w = width();
    const int h = height();
    const int sw = spriteGrootte.width();
    const int sh = spriteGrootte.height();
    const int bodem = h - sh - 6;
    const int midden = (w - sw) / 2;
    const double lineair = std::clamp(t, 0.0, 1.0);

    switch (m_systeem) {
    case Leveringssysteem::Spiraal: {
        // Kronkelen door de spiraal: heen en weer terwijl het naar beneden zakt.
        const double val = std::min(1.0, lineair / 0.8);
        const int x = midden + static_cast<int>(std::sin(lineair * 10.0 * kPi) * (w * 0.3));
        const int y = static_cast<int>(-sh + (bodem + sh) * val);
        return {std::clamp(x, 0, w - sw), y};
    }
    case Leveringssysteem::Lift: {
        // Omhoog op de lift (links), dan naar rechts en naar het vak vallen.
        const int links = 6;
        if (lineair < 0.4) {
            const double val = lineair / 0.4;
            return {links, static_cast<int>((h - sh - 6) - (h - sh - 6) * val)};
        }
        if (lineair < 0.7) {
            const double val = (lineair - 0.4) / 0.3;
            return {static_cast<int>(links + (midden - links) * val), 0};
        }
        const double val = (lineair - 0.7) / 0.3;
        return {midden, static_cast<int>(bodem * val)};
    }
    case Leveringssysteem::Bereiding:
        // Kop blijft onder de tuit staan tot hij vol is, dan naar het vak.
        if (lineair < 0.7)
            return {midden, bodem - 10};
        return {midden, static_cast<int>((bodem - 10) + (bodem - (bodem - 10)) * ((lineair - 0.7) / 0.3))};
    }
    return {midden, bodem};
}

QImage UitgifteAnimatie::beeldVoor(double t) const
{
    if (m_systeem == Leveringssysteem::Bereiding && t < 0.7)
        return m_sprite->gevuldTot(t / 0.7); // koffie loopt vol
    return m_sprite->afbeelding();
}

void UitgifteAnimatie::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, false);

    // Het vak zelf: donker, met een tuit (koffie) of opening (spiraal/lift).
    painter.fillRect(rect(), QColor(0x14, 0x18, 0x1D));
    painter.setPen(QPen(QColor(0x0B, 0x0E, 0x11), 3));
    painter.drawRect(rect().adjusted(1, 1, -2, -2));

    if (!m_sprite) {
        painter.setPen(QColor(0xC9, 0xD1, 0xD9));
        QFont font = painter.font();
        font.setPixelSize(14);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(rect(), Qt::AlignCenter, m_tekst);
        return;
    }

    const double t = m_bezig ? static_cast<double>(m_stap) / kAantalStappen
                             : (m_ligtProduct ? 1.0 : 0.0);
    const QImage beeld = beeldVoor(t);
    const QSize grootte = beeld.size() * kSchaal;
    const QPoint positie = positieVoor(t, grootte);

    if (m_systeem == Leveringssysteem::Bereiding) {
        painter.fillRect(QRect(width() / 2 - 6, 2, 12, 10), QColor(0x7B, 0x84, 0x8E)); // tuit
    }
    Pixelsprite::teken(painter, beeld, positie, kSchaal);
}
