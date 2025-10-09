#include "Controller.h"
#include <iostream>

using namespace std;

Controller::Controller(Serial* com){
    comController = com;
    for (int i = 0; i < 24; ++i) werte[i] = 0;
}

int* Controller::ablesenZaehler(int nr) {
    cout << '\n' << "------------- Controller-------------" << endl;

    // Anfrage: SOH | "READ" | STX | <nr ASCII> | ETX | '\n'
    string auftrag;
    // ToDo 
    // 1. Anfrage zusammenbauen
    // 2. Anfrage an Stromzaehler senden
    
    cout << "Sende Auftrag: " << Controller::mitSteuerzeichen(auftrag) << endl;
    

    // Antwort von der Schnittstelle:
    // STX | 0;0;0;2;3;4;5 ... 5;6;2;1;0;P | ETX
    string nachricht;
    // ToDo: Nachricht vom Stromzaehler empfangen
    cout << "Empfange Nachricht vom Stromzaehler	" << Controller::mitSteuerzeichen(nachricht) << endl;

    // ToDo Fehlerabfragen erstellen 
        cout << "Kein STX gefunden! - Abbruch" << endl;
    
        cout << "Kein ETX" << endl;
    

    // ToDo: Nutzdaten ausschneiden
    string daten;
    cout << "Entferne STX, Prueffziffer und ETX         " << Controller::mitSteuerzeichen(daten) << endl; // Es sollten keine Steuerzeichen sichtbar sein!

    // ToDo: Semikolons entfernen und in das int-Feld werte speichern
    
    // Ausgabe
    cout << "Wandel den String in ein Feld von Integern um		"; for (int i : werte) cout << i;
    cout << endl << endl;

    // ToDo: Check Pruefziffer
    int checksumRemote = 0; // checksumRemote aus nachricht entnehen; letzte Stelle
    int checksumLocal = -1;  // checksumLocal aus daten lokal berechnen
        if (checksumLocal != checksumRemote) {
            cout << "Pruefziffer falsch (lokal=" << checksumLocal
                << ", remote=" << checksumRemote << ")" << endl;
            return nullptr;
        }

    return werte;
}

// 2.2 Aufgabe 
int Controller::berechnePruefziffer(const int* werte) {
// ToDo
    
    return -1;
}

// 
string Controller::mitSteuerzeichen(const string& s) {
    string out;

    // „Sichtbar“-Ansicht
    for (int i = 0; i < (int)s.size(); ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c >= 32 && c < 127) {
            out += (char)c;                 // druckbare ASCII
        }
        else {
            out += '<';
            out += to_string((int)c);       // Steuerzeichen als Zahl
            out += '>';
        }
    }
    return out;
}