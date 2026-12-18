#ifndef BETALINGLISTENER_H
#define BETALINGLISTENER_H

#include "Betaalwijze.h"

// Team A – Observer: wordt verwittigd bij gebeurtenissen van een betaling.
// Registreren met AbstracteBetaling::voegListenerToe().
// Voorbeelden van luisteraars: geluidseffecten, UI-updates, logboek.
class BetalingListener
{
public:
    virtual ~BetalingListener() = default;

    // Een munt of biljet werd aanvaard, of een contactloze betaling goedgekeurd.
    virtual void bedragOntvangen(Betaalwijze wijze, int bedragCent) = 0;

    // De betaling werd succesvol afgerond (UC02).
    virtual void betalingVoltooid(Betaalwijze wijze) = 0;
};

#endif // BETALINGLISTENER_H
