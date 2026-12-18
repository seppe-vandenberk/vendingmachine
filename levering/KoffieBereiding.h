#ifndef KOFFIEBEREIDING_H
#define KOFFIEBEREIDING_H

#include "KoffieOpties.h"
#include "LeveringFout.h"
#include "Productuitgifte.h"

#include <QObject>
#include <QString>

class Vak;

// Team C – UC03/UC07; bereidt koffie en verbruikt ingrediënten via
// hetzelfde strategiecontract als de andere leveringssystemen.
class KoffieBereiding : public QObject, public Productuitgifte
{
    Q_OBJECT

public:
    explicit KoffieBereiding(QObject *parent = nullptr);

    bool kanLeveren(const Vak &vak) const override;
    bool lever(Vak &vak) override;

    void setOpties(const KoffieOpties &opties);
    KoffieOpties getOpties() const;
    bool isZetgroepDefect() const;

public slots:
    void vulIngredienten(int waterMl, int bonenGram, int melkMl, int suikerGram);
    void setZetgroepDefect(bool defect);
    void setUitgiftevakVol(bool vol);

signals:
    void koffieBereid(const QString &productNaam, const KoffieOpties &opties);
    void productGeleverd(const QString &vakCode, const QString &productNaam);
    void leveringMislukt(LeveringFout fout, const QString &omschrijving);

private:
    LeveringFout controleerLevering(const Vak &vak) const;
    bool heeftBenodigdeIngredienten(const KoffieOpties &opties) const;
    void verbruikIngredienten(const KoffieOpties &opties);
    void meldFout(LeveringFout fout);

    int m_waterMl;
    int m_bonenGram;
    int m_melkMl;
    int m_suikerGram;
    bool m_zetgroepDefect = false;
    bool m_uitgiftevakVol = false;
    KoffieOpties m_opties;
};

#endif // KOFFIEBEREIDING_H
