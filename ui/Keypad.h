#ifndef KEYPAD_H
#define KEYPAD_H

#include <QChar>
#include <QString>
#include <QWidget>

// UI – het toetsenbord op de voorkant (UC01): de klant kiest een rijletter,
// dan een kolomcijfer, en bevestigt met OK. Houdt enkel de invoer bij;
// of de code bestaat, beslist wie codeBevestigd ontvangt.
class Keypad : public QWidget
{
    Q_OBJECT

public:
    Keypad(int rijen, int kolommen, QWidget *parent = nullptr);

public slots:
    void wis();

signals:
    void invoerGewijzigd(const QString &invoer);
    void codeBevestigd(const QString &code);
    void gewist();

private:
    static constexpr int kToetsenPerRij = 4;

    void drukLetter(QChar letter);
    void drukCijfer(int cijfer);
    void bevestig();

    QString m_invoer;
};

#endif // KEYPAD_H
