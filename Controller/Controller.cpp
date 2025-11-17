//controller.cpp
#include "Controller.h"
#include <iostream>
#include <string>
#include "Socket.h" // Stellen Sie sicher, dass Socket.h im Includepfad ist

//test 

using namespace std;

// --- GEAENDERT: Konstruktor ---
Controller::Controller(Serial* com, string host, int port, int kdNr, int anzZaehler) {
    comController = com;
    this->host = host;
    this->port = port;
    this->kdNr = kdNr;
    this->anzZaehler = anzZaehler;

    for (int i = 0; i < 24; ++i) werte[i] = 0; //startwerte auf null setzten
}

int* Controller::ablesenZaehler(int nr) {
    // ... (Implementierung von 2.1 bleibt unveraendert) ...

    cout << '\n' << "------------- Controller-------------" << endl;

    // Anfrage: SOH | "READ" | STX | <nr ASCII> | ETX | '\n'
    string auftrag;

    // 1. Anfrage zusammenbauen
    auftrag += SOH;
    auftrag += "READ";
    auftrag += STX;
    auftrag += to_string(nr);
    auftrag += ETX; // KORRIGIERT (aus vorherigem Schritt)
    auftrag += '\n';

    // 2. Anfrage an Stromzaehler senden
    cout << "Sende Auftrag: " << Controller::mitSteuerzeichen(auftrag) << endl;
    comController->write(auftrag);

    // Antwort von der Schnittstelle:
    string nachricht = comController->readLine();
    cout << "Empfange Nachricht vom Stromzaehler	" << Controller::mitSteuerzeichen(nachricht) << endl;

    // Fehlerabfragen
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

    string wichtigeDaten = nachricht.substr(1, nachricht.size() - 2); //ohne STX und ETX

    size_t pos_letztes_semikolon = wichtigeDaten.find_last_of(';');
    if (pos_letztes_semikolon == string::npos) {
        cout << "Kein Semikolon gefunden (Formatfehler, P fehlt?) - Abbruch" << endl;
        return nullptr;
    }

    string daten;
    daten = wichtigeDaten.substr(0, pos_letztes_semikolon);
    string pruefziffer_str = wichtigeDaten.substr(pos_letztes_semikolon + 1);

    cout << "Entferne STX, Prueffziffer und ETX         " << Controller::mitSteuerzeichen(daten) << endl;

    string aktuelle_zahl_str;
    int werte_index = 0;

    for (size_t i = 0; i < daten.length(); ++i) {
        char c = daten[i];
        if (c == ';') {
            if (!aktuelle_zahl_str.empty()) {
                werte[werte_index] = stoi(aktuelle_zahl_str);
                werte_index++;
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

    cout << "Wandel den String in ein Feld von Integern um		";
    for (int i = 0; i < 24; ++i)
    {
        cout << werte[i] << " ";
    }
    cout << endl << endl;

    int checksumRemote = stoi(pruefziffer_str);
    int checksumLocal = berechnePruefziffer(werte);

    if (checksumLocal != checksumRemote) {
        cout << "Pruefziffer falsch (lokal=" << checksumLocal
            << ", remote=" << checksumRemote << ")" << endl;
        return nullptr;
    }

    return werte;
}


int Controller::berechnePruefziffer(const int* werte) {
    // ... (Implementierung von 2.2 bleibt unveraendert) ...
    int summe = 0;
    for (int i = 0; i < 24; ++i) {
        summe += werte[i];
    }
    return summe % 10;
}


string Controller::mitSteuerzeichen(const string& s) {
    // ... (Implementierung bleibt unveraendert) ...
    string out;
    for (int i = 0; i < (int)s.size(); ++i) {
        unsigned char c = (unsigned char)s[i];
        if (c >= 32 && c < 127) {
            out += (char)c;
        }
        else {
            out += '<';
            out += to_string((int)c);
            out += '>';
        }
    }
    return out;
}


// --- NEU: Implementierung Aufgabe 2.3 ---
bool Controller::sendeTagesverbrauch(int tag)
{
    cout << "\n--- Starte sendeTagesverbrauch ---" << endl;

    // 1. Serielle Schnittstelle pruefen (gemaess unserer Annahe)
    //    Wir oeffnen/schliessen sie nicht, pruefen nur, ob sie gueltig ist.
    if (comController == nullptr || !comController->isOpen()) {
        cout << "Fehler (2.3): Serielle Schnittstelle nicht geoeffnet." << endl;
        return false;
    }

    // 2. 24-Stunden-Verbrauchswerte aufsummieren
    int tagesSumme[24] = { 0 }; // Array initialisieren

    cout << "Lese Zaehlerwerte..." << endl;
    // Wir nehmen an, die Zaehler sind von 1 bis anzZaehler nummeriert
    for (int nr = 1; nr <= this->anzZaehler; nr++) {
        int* werte = ablesenZaehler(nr); // Aufruf von 2.1

        if (werte != nullptr) {
            // Werte zur tagesSumme addieren
            for (int h = 0; h < 24; h++) {
                tagesSumme[h] += werte[h];
            }
        }
        else {
            cout << "Warnung (2.3): Konnte Zaehler " << nr << " nicht lesen. Ueberspringe." << endl;
            // Die Aufgabe sagt nicht, was bei Fehler passieren soll.
            // Wir fahren fort, anstatt abzubrechen.
        }
    }

    // 3. Serielle Schnittstelle schliessen (ENTFAELLT gemaess unserer Analyse)
    //    Der Aufrufer (main) ist dafuer zustaendig.

    // 4. Verbindung zum Server aufnehmen (Socket)
    cout << "Verbinde mit Server " << host << ":" << port << "..." << endl;
    Socket serverSocket(this->host, this->port); // Gemaess Material 4

    if (!serverSocket.connect()) {
        cout << "Fehler (2.3): Socket-Verbindung fehlgeschlagen." << endl;
        return false; // Gemaess Aufgabe
    }
    cout << "Socket-Verbindung erfolgreich." << endl;


    // 5. Senden des Tagesverbrauchs an den Server
    // Format: "sende <Kundennummer> <Tag> <Werte...> <Pruefziffer>"

    string sendKommando = "sende ";
    sendKommando += to_string(this->kdNr);
    sendKommando += " ";
    sendKommando += to_string(tag);
    sendKommando += " ";

    string werteString;
    int summeFuerPruefziffer = 0;

    for (int h = 0; h < 24; h++) {
        werteString += to_string(tagesSumme[h]);
        summeFuerPruefziffer += tagesSumme[h];
        if (h < 23) {
            werteString += ";"; // Semikolon-getrennt
        }
    }

    // Pruefziffer berechnen (wir nutzen die Logik von 2.2, da nichts anderes spezifiziert)
    int pruefziffer = summeFuerPruefziffer % 10;

    sendKommando += werteString;
    sendKommando += " ";
    sendKommando += to_string(pruefziffer);
    sendKommando += "\n"; // WICHTIG: Damit der Server readLine() nutzen kann

    cout << "Sende an Server: " << sendKommando; // sendKommando enthaelt schon \n
    serverSocket.write(sendKommando);

    // 6. Schliessen des Controller-Sockets
    serverSocket.close();
    cout << "Socket geschlossen. sendeTagesverbrauch beendet." << endl;

    return true;
}