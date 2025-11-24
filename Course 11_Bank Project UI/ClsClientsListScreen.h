#pragma once
#include <iostream>
#include <iomanip>
#include "ClsBankClient.h"
#include "ClsScreen.h"

class ClsClientsListScreen : protected ClsScreen
{

	static void _PrintClientLine(ClsBankClient Client)
	{
		cout << "     " << left << "|" << setw(15) << Client.AccountNumber() << "|" << setw(20) << Client.FullName() << "|" << setw(30) << Client.Email << "|"
			<< setw(20) << Client.Phone << "|" << setw(12) << Client.PinCode << "|" << setw(12) << Client.Balance << endl;
	}

public:

	static void PrintClientsList()
	{

		if (ClsScreen::AccessDenied(ClsBankUser::enPermissions::eShowClientsList))
		{
			return;
		}

		vector < ClsBankClient> Clients = ClsBankClient::GetClientsData();

		string Title, Subtitle;

		Title = "\t   Clients List";
		Subtitle = "\t   (" + to_string(Clients.size()) + ") Client(s)";

		ClsScreen::_ShowHeaderScreen(Title, Subtitle);

		cout << "     ---------------------------------------------------------------------------------------------------------------" << endl;
		cout << "     " << left << "|" << setw(15) << "Account Number" << "|" << setw(20) << "Full Name" << "|" << setw(30) << "Email" << "|"
			<< setw(20) << "phone" << "|" << setw(12) << "Pin Code" << "|" << setw(12) << "Balance" << endl;
		cout << "     ---------------------------------------------------------------------------------------------------------------" << endl;

		if (Clients.size() == 0)
		{
			cout << "     There are zero clients in the system." << endl;
		}
		else
		{

			for (ClsBankClient Client : Clients)
			{
				_PrintClientLine(Client);
			}

		}
		cout << "     ---------------------------------------------------------------------------------------------------------------" << endl;

	}

};

