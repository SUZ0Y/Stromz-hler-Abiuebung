#pragma once
#include <string>
#include "Serial.h"

using namespace std;

// Steuerklasse für die serielle Übung (2.1) und Prüfziffer (2.2)
// Protokoll (aus Aufgabenstellung):
//  Anfrage: SOH | "READ" | STX | <nr ASCII> | ETX | '\n'
//  Antwort: STX | "v1;v2;...;v24" ODER "ERROR" | ETX | ['\n']
//  (24 ganzzahlige Stundenwerte)
//  Siehe Serial.h/Serial.cpp: readLine() liefert "" bei nicht geöffnetem Port.

class Controller {
public:
    static const unsigned char SOH = 0x01;
	static const unsigned char STX = 0x02;
	static const unsigned char ETX = 0x03;


	Controller(Serial* com);


    // 2.1: 24 Stundenwerte vom Zaehlers "nr" lesen
    // Erwartetes Format der Antwort: STX v1;...;v24;P=x ETX (P= optional)
    int* ablesenZaehler(int nr);

    // 2.2: Pruefziffer berechnen (Standard: 24 Werte)
    static int berechnePruefziffer(const int* werte);

    // Optional: Steuerzeichen werden auf der Konsole nicht gedruckt. Diese Funktion macht sie sichtbar.
    string mitSteuerzeichen(const string& s);

private:
    Serial* comController;       // Zeiger auf geoeffnete serielle Schnittstelle (extern verwaltet)
    int     werte[24];           // interner Puffer
};
