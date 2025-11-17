#include "Server.h"

Server::Server(int port)
{
	serverSocket = new ServerSocket(port);
}

Server::~Server(void)
{
	delete serverSocket;
	delete arbeitsSocket;
}

Kunde* Server::findeKunde(int kdNr)
{
	for (Kunde* k : kunden) {
		if (k->getKdNr() == kdNr) return k;
	}
	return nullptr;
}


void Server::empfangeVomController()
{
	cout << "------------- Server Verbindung ------------- " << endl;
	cout << "Warte auf eine Clientanfrage mit accept() - blockierent!" << endl;
	

	Socket* client = serverSocket->accept();
	if (!client) {
		cout << "client socket ist nullptr";
		return;
	}

	cout << "Controller verbunden." << endl;

	string nachricht = client->readLine();
	cout << "Empfangen: " << nachricht << endl;

	string temp;
	int kundennr = 0;
	int tag = 0;
	string werteStr;
	int pruef = 0;
	int w = 0;
	nachricht.erase(0, 6);

	for (char c : nachricht) {
		if (c == ' ') {
			switch (w) {
			case 0:
				kundennr = stoi(temp);
				break;
			case 1:
				tag = stoi(temp);
				break;

			case 2:
				werteStr = temp;
				break;

			case 3:
				pruef = stoi(temp);
				break;

			default:
				break;
			}
			temp.clear();
			w++;
		}
		temp += c;
	}
	switch (w) {
	case 0:
		kundennr = stoi(temp);
		break;
	case 1:
		tag = stoi(temp);
		break;

	case 2:
		werteStr = temp;
		break;

	case 3:
		pruef = stoi(temp);
		break;

	default:
		break;
	}
	temp.clear();

	cout << "Debug werteString: " << werteStr << endl;

	string g;
	int count = 0;
	int werte[24] = {};
	for (char c : werteStr) {
		if (c == ';') {
			werte[count] = stoi(g);
			g.clear();
			count++;
		}
		else {
			g += c;
		}
	}

	if(!g.empty()) werte[23] = stoi(g);
	cout << "KundenNummer: " << kundennr << endl;
	cout << "Tag: " << tag << endl;
	cout << "Werte: " << endl;
	for (int i = 0; i < 24; i++) {
		cout << "Wert Nr " << i << " : " << werte[i] << endl;
	}
	cout << "Pruefsumme: " << pruef << endl;
	
	
}

