#include <Arduino.h>
#include <LibRobus.h>

MegaServo ESC1;
int vitesse_croisiere = 15;

void pente_acceleration(uint8_t v_depart, uint8_t v_fin, int rythme)
{
    // envoiUdp("pente d'accélération");

    for (uint8_t i = v_depart; i <= v_fin; i += 10)
    {
        ESC1.write(i);
        delay(rythme);
        Serial.print("vitesse : ");
        Serial.println(i);
        // envoiUdp("Vitesse: " + String(i));
    }
}

void setup()
{

    ESC1.attach(10, 1000, 2000); // Horaire
    ESC1.write(0);               // Envoie le signal minimum

    delay(5000);
    Serial.println(F("moteur pret"));

    pente_acceleration(15, vitesse_croisiere, 5000);
}

void loop()
{
    ESC1.write(vitesse_croisiere);
    delay(1000);
}
