#ifndef VAKKNOP_H
#define VAKKNOP_H

#include <QString>
#include <QToolButton>

class QResizeEvent;
class VakOntwerp;

// UI – één vak in de vitrine van de voorkant (UC01): toont code, product en
// prijs. Niet klikbaar: kiezen gebeurt met de code op het keypad.
// Kort de productnaam in tot wat er werkelijk in de knop past, ook
// nadat het venster herschaald is. Een leeg of uitverkocht vak wordt grijs.
class VakKnop : public QToolButton
{
    Q_OBJECT

public:
    explicit VakKnop(const QString &code, QWidget *parent = nullptr);

    const QString &getCode() const;
    void toon(const VakOntwerp &vak);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    static constexpr int kMarge = 10;       // padding en rand van de knop
    static constexpr int kIconGrootte = 24; // pixel-art van het product

    void schrijfTekst();

    QString m_code;
    QString m_product; // leeg = geen product
    QString m_prijs;
};

#endif // VAKKNOP_H
