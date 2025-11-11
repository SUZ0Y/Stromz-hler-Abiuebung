//controller.cpp
#include "Controller.h"
#include <iostream>
#include <string>

using namespace std;

Controller::Controller(Serial* com){
    comController = com;
    for (int i = 0; i < 24; ++i) werte[i] = 0; //startwerte auf null setzten
} 

int* Controller::ablesenZaehler(int nr) {
    cout << '\n' << "------------- Controller-------------" << endl;

    // Anfrage: SOH | "READ" | STX | <nr ASCII> | ETX | '\n'
    string auftrag;
    // ToDo 
    // 1. Anfrage zusammenbauen
    // 2. Anfrage an Stromzaehler senden

    auftrag += SOH;
    auftrag += "READ";
    auftrag += STX;
	auftrag += to_string(nr); //int zu string , zählerwerte in string
	auftrag += '\n'; //dient als ende der nachricht
    
    cout << "Sende Auftrag: " << Controller::mitSteuerzeichen(auftrag) << endl;
    comController->write(auftrag);

    // Antwort von der Schnittstelle:
    // STX | 0;0;0;2;3;4;5 ... 5;6;2;1;0;P | ETX 
	// readline bis '\n'
    string nachricht = comController->readLine();
    // ToDo: Nachricht vom Stromzaehler empfangen
    cout << "Empfange Nachricht vom Stromzaehler	" << Controller::mitSteuerzeichen(nachricht) << endl;

    // ToDo Fehlerabfragen erstellen 
    if (nachricht.empty()) 
    {
        cout << "Fehler: Keine Antwort vom Zaehler empfangen (Port geschlossen) - Abbruch" << endl;
        return nullptr;
    }
    if (nachricht.front() != STX) {
        cout << "Kein STX gefunden! - Abbruch" << endl;
        return nullptr;
    }
    if (nachricht.back() != ETX) {
        cout << "Kein ETX - Abbruch" << endl;
        return nullptr;
    }
       
    
        

    // ToDo: Nutzdaten ausschneiden
    //string wichtigeDaten = nachricht.substr(1, nachricht.length() - 2);
	string wichtigeDaten = nachricht.substr(1, nachricht.size() - 2); //ohne STX und ETX

    size_t pos_letztes_semikolon = wichtigeDaten.find_last_of(';');
	if (pos_letztes_semikolon == string::npos) {
		cout << "Kein Semikolon gefunden - Abbruch" << endl;
		return nullptr;
	}



    string daten;
	daten = wichtigeDaten.substr(0, pos_letztes_semikolon);

	string pruefziffer_str = wichtigeDaten.substr(pos_letztes_semikolon + 1);


    cout << "Entferne STX, Prueffziffer und ETX         " << Controller::mitSteuerzeichen(daten) << endl; // Es sollten keine Steuerzeichen sichtbar sein!

    string aktuelle_zahl_str;
    int werte_index = 0;

	for (size_t i = 0; i < daten.length(); ++i) {
		char c = daten[i];
		if (c == ';') {
			if (!aktuelle_zahl_str.empty()) {
				werte[werte_index] = stoi(aktuelle_zahl_str);
				werte_index++;
				//aktuelle_zahl_str.clear();
                aktuelle_zahl_str = "";
			}
		}
		else {
			aktuelle_zahl_str += c;
		}
	}

	if (!aktuelle_zahl_str.empty() && werte_index < 24) {
		werte[werte_index] = stoi(aktuelle_zahl_str);
		werte_index++;
	}

    // ToDo: Semikolons entfernen und in das int-Feld werte speichern

    
    // Ausgabe
    cout << "Wandel den String in ein Feld von Integern um		"; 
    for (int i = 0; i < 24; ++i)
    {
        cout << werte[i];
        cout << endl << endl;
    }
    cout << endl << endl;



    // ToDo: Check Pruefziffer
    int checksumRemote = stoi(pruefziffer_str); // checksumRemote aus nachricht entnehen; letzte Stelle
    int checksumLocal = berechnePruefziffer(werte);  // checksumLocal aus daten lokal berechnen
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
     int summe = 0;
    for (int i = 0; i < 24; ++i) {
        summe += werte[i];
    }
    return summe % 10;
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