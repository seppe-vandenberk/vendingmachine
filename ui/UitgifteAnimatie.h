#ifndef UITGIFTEANIMATIE_H
#define UITGIFTEANIMATIE_H

#include "Leveringssysteem.h"
#include "Pixelsprite.h"

#include <QString>
#include <QTimer>
#include <QWidget>

#include <optional>
#include <string>

// UI – het uitgiftevak (drop chute) van een automaat, met animatie van het
// bestelde product. Per leveringssysteem een andere beweging:
//  - Spiraal (snoep): de reep kronkelt naar beneden door de spiraal;
//  - Lift (drank): het blikje stijgt op de lift, schuift opzij en valt;
//  - Bereiding (koffie): de kop loopt vol en schuift naar het vak.
// Het product blijft daarna liggen tot de klant het uitneemt (reset()).
//
// Geen businesslogica: enkel tonen. Wie de animatie start, bepaalt de UI.
class UitgifteAnimatie : public QWidget
{
    Q_OBJECT

public:
    explicit UitgifteAnimatie(QWidget *parent = nullptr);

    void setTekst(const QString &tekst); // wat er staat als er niets ligt
    void start(const std::string &productNaam, Leveringssysteem systeem);
    void reset();
    bool isBezig() const;

signals:
    void animatieKlaar();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    static constexpr int kSchaal = 3;
    static constexpr int kAantalStappen = 40;  // × 35 ms ≈ 1,4 s
    static constexpr int kStapMs = 35;

    void volgendeStap();
    // Positie van het product voor voortgang t in [0, 1], linksboven in pixels.
    QPoint positieVoor(double t, const QSize &spriteGrootte) const;
    QImage beeldVoor(double t) const;

    QTimer m_timer;
    QString m_tekst = QStringLiteral("UITGIFTE");
    std::optional<Pixelsprite> m_sprite;
    Leveringssysteem m_systeem = Leveringssysteem::Spiraal;
    int m_stap = 0;
    bool m_bezig = false;
    bool m_ligtProduct = false;
};

#endif // UITGIFTEANIMATIE_H
