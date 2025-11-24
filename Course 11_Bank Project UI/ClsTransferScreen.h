#pragma once
#include "ClsBankClient.h"
#include "ClsInputValidate.h"
#include "ClsScreen.h"

class ClsTransferScreen : protected ClsScreen
{

	static void _PrintClientCard(ClsBankClient Client)
	{

		cout << "\n      Client Card\n";
		cout << "----------------------------\n";
		cout << "Full Name     : " << Client.FullName() << endl;
		cout << "Account Number: " << Client.AccountNumber() << endl;
		cout << "Balance       : " << Client.Balance << endl;
		cout << "----------------------------\n";

	}

	static string _ReadAccountNumber(string Message)
	{
		string AccountNumber;

		do
		{

			cout << Message;
			cin >> AccountNumber;

			if (!ClsBankClient::IsClientExist(AccountNumber))
				cout << "Account with [" << AccountNumber << "] is not exist, ";

		} while (!ClsBankClient::IsClientExist(AccountNumber));

		return AccountNumber;

	}

public:

	static void PrintTransferScreen()
	{

		ClsScreen::_ShowHeaderScreen("\t   Transfer screen");


		string AccountNumber = _ReadAccountNumber("Please enter Account Number to transfer from: ");
		ClsBankClient SourceClient = ClsBankClient::Find(AccountNumber);
		_PrintClientCard(SourceClient);

		AccountNumber = _ReadAccountNumber("Please enter Account number to transfer to: ");
		ClsBankClient DestinationClient = ClsBankClient::Find(AccountNumber);
		_PrintClientCard(DestinationClient);

		double Amount = 0;

		cout << "Please enter the amount: ";
		Amount = ClsInputValidate::ReadDblNumberBetween(1, SourceClient.Balance, "Amount exceeded the balance, Please enter amount less than: " + to_string(SourceClient.Balance));

		char Sure = 'n';

		cout << "\nAre you sure you want to do this operation? y/n ";
		cin >> Sure;

		if (tolower(Sure) == 'y')
		{
			if (SourceClient.Transfer(Amount, DestinationClient, CurrentUser.UserName))
			{
				cout << "\nOperation done successfully.";
				_PrintClientCard(SourceClient);
				_PrintClientCard(DestinationClient);
			}
			else
			{
				cout << "\nOperation Failed";
			}

		}
		else
		{
			cout << "\nOperation was canceled.";
		}

	}

};

