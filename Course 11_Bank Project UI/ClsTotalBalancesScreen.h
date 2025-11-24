#pragma once
#include <iostream>
#include "ClsBankClient.h"
#include "ClsScreen.h"
#include "ClsUtil.h"
#include "ClsInputValidate.h"


class ClsTotalBalancesScreen : protected ClsScreen
{

	static void _PrintClientRecordBalanceLine(ClsBankClient Client)
	{

		cout << setw(5) << "" << left << "|" << setw(20) << Client.AccountNumber() << "|" << setw(50) << Client.FullName() << "|" << setw(25) << Client.Balance << endl;

	}

public:



	static void PrintTotalBalances()
	{
		vector <ClsBankClient> Clients = ClsBankClient::GetClientsData();

		ClsScreen::_ShowHeaderScreen("       Total Balances screen", "    Clients list (" + to_string(Clients.size()) + ") client(s) ");

		cout << setw(4) << "" << "----------------------------------------------------------------------------------------------------------------" << endl;
		cout << setw(5) << "" << left << "|" << setw(20) << "Account Number" << "|" << setw(50) << "Full Name" << "|" << setw(25) << "Balance" << endl;
		cout << setw(4) << "" << "----------------------------------------------------------------------------------------------------------------" << endl;
		if (Clients.size() == 0)
		{
			cout << setw(5) << "" << "There are zero clients in the system." << endl;
		}
		else
		{
			for (ClsBankClient Client : Clients)
			{
				_PrintClientRecordBalanceLine(Client);
			}
		}
		cout << setw(4) << "" << "----------------------------------------------------------------------------------------------------------------" << endl;
		cout << setw(66) << "" << "The total balances = " << ClsBankClient::GetTotalBalances() << endl;
		cout << setw(65) << "" << "( " << clsUtil::NumberToText(ClsBankClient::GetTotalBalances()) << ")" << endl;


	}


};

