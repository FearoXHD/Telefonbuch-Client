#include <string>
#include <iostream>
#include "Socket.hpp"
#include "TelefonClient.h"
using namespace std;

bool TelefonClient::menu(){

	return 0;
}

bool TelefonClient::verbinden(string server, int port){

	// 2) Socket() - erzeugt einen Clientsocket
	client_sock = new Socket(server, port);
	string text="", antwort="";
	cout<<"Warte auf Serververbindung"<<endl;

	// 4) connect() - liefert true, wenn er einen Verbindung zu Server gefunden hat
	if (!client_sock->connect())
	{
		cout << "Verbindung zum Server fehlgeschlagen!" << endl;
		return false;
	}
	cout<<"\nVerbunden mit dem Server"<<endl;

	do{
		cout << "Name eingeben: - um die Telefonnummer abzurufen" << endl;
		cin >> text;

		// 5a) Kommunikation mit read() write()
		client_sock->write(text);

		cout << "Telefonnummer von " << text << " lautet: " <<  antwort << endl;
		cout << endl;
	}while(text != "EXIT");

	return true;
}

bool TelefonClient::abmelden()
{
	if (client_sock == nullptr)
		return false;

	client_sock->close();
	delete client_sock;
	client_sock = nullptr;

	return true;
}

TelefonClient::TelefonClient(void)
{
	client_sock = nullptr;
}


TelefonClient::~TelefonClient(void)
{
	if (client_sock)
		delete client_sock;
}
