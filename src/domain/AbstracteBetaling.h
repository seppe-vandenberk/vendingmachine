#ifndef ABSTRACTEBETALING_H
#define ABSTRACTEBETALING_H

#include "Betaling.h"
#include "BetalingControle.h"

// Team A – gemeenschappelijke basis van alle betaalwijzen.
// Bewaakt het te betalen bedrag en of er een betaling bezig is, en voegt
// controleer() toe zodat de UI elke betaalwijze via dezelfde klasse kan aanspreken.
//
// Hiërarchie:
//   Betaling (interface)
//   └── AbstracteBetaling
//       ├── ContanteBetaling
//       │   ├── Muntbetaling
//       │   └── Briefgeldbetaling
//       └── ContactlozeBetaling
class AbstracteBetaling : public Betaling
{
public:
    // Gooit std::invalid_argument bij een bedrag <= 0 en std::logic_error als
    // er al een betaling bezig is (eerst voltooien of annuleren).
    void start(int teBetalenCent) override;

    bool isVoldaan() const override;
    int getResterendCent() const override;

    // Vraag vóór ontvang() of het bedrag aanvaard wordt.
    virtual BetalingControle controleer(int bedragCent) const = 0;

    bool isBezig() const;
    int getTeBetalenCent() const;

protected:
    AbstracteBetaling() = default;

    // Sluit de huidige betaling af (na voltooien of annuleren).
    void beeindig();

private:
    int m_teBetalenCent = 0;
    bool m_bezig = false;
};

#endif // ABSTRACTEBETALING_H
