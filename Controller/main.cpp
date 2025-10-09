#include <iostream>
#include "Controller.h"
#include "Serial.h"


using namespace std;


int main() {
	// Beispiel-Setup: COM1 (Controller) <-> COM2 (Stromzaehler)
	Serial comController("COM1", 115200, 8, ONESTOPBIT, NOPARITY);
	if (!comController.open()) {
		cout << "Konnte comController nicht oeffnen." << endl;
		return 1;
	}


	Controller ctrl(&comController);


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

	comController.close();
	return 0;
}