#include "MuntDeuntje.h"

#include "Toon.h"
#include "Trommel.h"

MuntDeuntje::MuntDeuntje()
{
    // Kling: een hoge toon met niet-harmonische boventonen klinkt metalig.
    voegToe(0.00, std::make_unique<Toon>(2637.0, 0.35, 0.55, Golfvorm::Sinus, 14.0, 0.001));
    voegToe(0.00, std::make_unique<Toon>(3951.0, 0.25, 0.30, Golfvorm::Sinus, 20.0, 0.001));
    voegToe(0.00, std::make_unique<Toon>(5274.0, 0.15, 0.15, Golfvorm::Sinus, 30.0, 0.001));

    // Stuiter: dezelfde kling, korter en stiller.
    voegToe(0.09, std::make_unique<Toon>(2637.0, 0.25, 0.28, Golfvorm::Sinus, 18.0, 0.001));
    voegToe(0.09, std::make_unique<Toon>(3951.0, 0.18, 0.15, Golfvorm::Sinus, 25.0, 0.001));

    // Tik in de muntbak.
    voegToe(0.20, std::make_unique<Trommel>(Trommel::Soort::Kick, 0.30));
}

std::string MuntDeuntje::getNaam() const
{
    return "Munt ingeworpen";
}
