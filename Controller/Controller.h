#pragma once
#include <string>
#include "Serial.h"
#include "Socket.h"

using namespace std;

// Steuerklasse für die serielle Übung (2.1) und Prüfziffer (2.2)
// ... (Protokoll-Kommentar bleibt) ...
// NEU: Erweiterung fuer Aufgabe 2.3 (Socket-Kommunikation)

class Controller {
public:
    static const unsigned char SOH = 0x01;
    static const unsigned char STX = 0x02;
    static const unsigned char ETX = 0x03;

    // --- GEAENDERT: Konstruktor ---
    // Nimmt jetzt alle Parameter gemaess Klassendiagramm (image_3a3959.png)
    Controller(Serial* com, string host, int port, int kdNr, int anzZaehler);

    // 2.1: 24 Stundenwerte vom Zaehlers "nr" lesen
    int* ablesenZaehler(int nr);

    // 2.2: Pruefziffer berechnen
    static int berechnePruefziffer(const int* werte);

  
    bool sendeTagesverbrauch(int tag);

    // Optional: Steuerzeichen sichtbar machen
    string mitSteuerzeichen(const string& s);

private:
    Serial* comController;       // Zeiger auf geoeffnete serielle Schnittstelle
    int     werte[24];           // interner Puffer fuer ablesenZaehler

    // --- NEUE ATTRIBUTE (gemaess Diagramm image_3a3959.png) ---
    string  host;                // Server-Hostname (z.B. "localhost")
    int     port;                // Server-Port (z.B. 54321)
    int     kdNr;                // Kundennummer (z.B. 4711)
    int     anzZaehler;          // Anzahl der angeschlossenen Zaehler (z.B. 3)
};