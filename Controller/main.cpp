#include <iostream>
#include "Controller.h"
#include "Serial.h"

using namespace std;

int main() {
	// Beispiel-Setup: COM1 (Controller) <-> COM2 (Stromzaehler)
	// HINWEIS: Gemaess Aufgabe 2.3 waere 2400 Baud korrekt.
	// Wir behalten 115200 bei, da Ihr Code so konfiguriert war
	// und 2.3 evtl. eine andere serielle Schnittstelle meint als 2.1.
	// FÜR DIE PRÜFUNG: Baudrate auf 2400 aendern, wenn 2.3 das vorschreibt.
	Serial comController("COM1", 115200, 8, ONESTOPBIT, NOPARTY);
	if (!comController.open()) {
		cout << "Konnte comController nicht oeffnen." << endl;
		return 1;
	}


	// --- GEAENDERT: Konstruktor-Aufruf ---
	// (Werte gemaess Aufgabe 2.3 und Annahmen)
	// Controller(Serial* com, string host, int port, int kdNr, int anzZaehler);
	// Wir nehmen an, der Server laeuft auf demselben PC (localhost) auf Port 54321.
	// Kundennummer 4711 und 3 Zaehler (gemaess Ihrem alten Test-Array).
	Controller ctrl(&comController, "localhost", 54321, 4711, 3);


	// Test fuer 2.1 / 2.2 (bleibt gleich)
	int liste[3] = { 1, 2, 3 }; // mehrere Stromzaehler-IDs
	for (int z = 0; z < 3; ++z) {
		int nr = liste[z];
		int* werte = ctrl.ablesenZaehler(nr);
		if (werte == nullptr) {
			cout << "Fehler beim Ablesen von Zaehler " << nr << "." << endl;
			continue;
		}

		cout << "Zaehler " << nr << " - Werte (24): ";
		for (int i = 0; i < 24; ++i) {
			cout << werte[i];
			if (i + 1 < 24) {
				cout << ' ';
			}
		}
		cout << " " << endl;

		int pruef = Controller::berechnePruefziffer(werte);
		cout << "Pruefziffer: " << pruef << " " << endl;
	}

	// --- NEU: Test fuer 2.3 ---
	// Wir rufen den Versand auf, gemaess Beispiel fuer Tag 15.
	// HINWEIS: Dies funktioniert nur, wenn ein Server (Aufgabe 2.4/2.5)
	// auf localhost:54321 lauscht!
	cout << "\n--- Starte Test fuer Aufgabe 2.3 ---" << endl;
	if (!ctrl.sendeTagesverbrauch(15)) {
		cout << "Test 2.3 fehlgeschlagen." << endl;
	}
	else {
		cout << "Test 2.3 (Aufruf) erfolgreich." << endl;
	}


	comController.close();
	return 0;
}