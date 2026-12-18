#ifndef MUZIEKBEDIENING_H
#define MUZIEKBEDIENING_H

#include <QWidget>

class AchtergrondSpeler;
class Deuntje;
class QCheckBox;
class QLabel;
class QSlider;

// UI – bediening van de achtergrondmuziek in de statusbalk:
// een vinkje (aan/uit) en een slider voor de intensiteit (0–100 %).
// Kent enkel de interface AchtergrondSpeler, niet Qt Multimedia.
// Speler en muziek moeten langer leven dan deze widget.
class MuziekBediening : public QWidget
{
    Q_OBJECT

public:
    MuziekBediening(AchtergrondSpeler &speler, const Deuntje &muziek, QWidget *parent = nullptr);

    // Zet de muziek aan of uit (zoals het vinkje).
    void zetAan(bool aan);
    // Intensiteit in procent, 0–100 (zoals de slider).
    void zetIntensiteit(int procent);

    bool isAan() const;
    int getIntensiteit() const;

private:
    void toonIntensiteit(int procent);

    AchtergrondSpeler &m_speler;
    const Deuntje &m_muziek;
    QCheckBox *m_aan = nullptr;
    QSlider *m_intensiteit = nullptr;
    QLabel *m_procent = nullptr;
};

#endif // MUZIEKBEDIENING_H
