#ifndef UITGIFTEVAK_H
#define UITGIFTEVAK_H

#include <QObject>
#include <QString>

// Team C – UC03; bewaakt het uitgiftevak en meldt statuswijzigingen via signals.
// Geen UI: deze QObject vormt de domeinlaag voor het fysieke aflevervak.
class Uitgiftevak : public QObject
{
    Q_OBJECT

public:
    explicit Uitgiftevak(QObject *parent = nullptr);

    bool bevatProduct() const;
    QString getProductNaam() const;
    QString getVakCode() const;
    QString getDetailMelding() const;

public slots:
    bool plaatsProduct(const QString &vakCode,
                       const QString &productNaam,
                       const QString &detailMelding = QString());
    QString neemUit();
    void leegVak();

signals:
    void vakStatusGewijzigd(bool bevatProduct, const QString &productNaam);
    void volStatusGewijzigd(bool vol);

private:
    bool m_bevatProduct = false;
    QString m_vakCode;
    QString m_productNaam;
    QString m_detailMelding;
};

#endif // UITGIFTEVAK_H
