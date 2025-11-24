#pragma once
#include <iostream>
#include "ClsScreen.h"
#include "ClsInputValidate.h"
#include "ClsClientsListScreen.h"
#include "ClsAddNewClient.h"
#include "ClsDeleteClient.h"
#include "ClsUpdateClientScreen.h"
#include "ClsFindClient.h"
#include "ClsTransactionMenu.h"
#include "ClsManageUsersScreen.h"
#include "Global.h"
#include "ClsBankUser.h"
#include "ClsLogInRegister.h"
#include "ClsCurrencyExchangeScreen.h"

using namespace std;

class ClsMainScreen : protected ClsScreen
{

	enum enMainMenu { eShowClientsList = 1, eAddNemwClient = 2, eDeleteClient = 3, eUpdateClientInfo = 4, eFindClient = 5, eTransactions = 6, eMangeUsers = 7, eLogInRegister = 8, eCurrencyExchange = 9, eLongout = 10 };

	static void _ShowClientsListScreen()
	{
		system("cls");
		ClsClientsListScreen::PrintClientsList();
	}

	static void _ShowAddNewClientScreen()
	{
		system("cls");
		ClsAddNewClient::AddNewClient();
	}

	static void _ShowDeleteClientScreen()
	{
		system("cls");
		ClsDeleteClient::DeleteClient();
	}

	static void _ShowUpdateClientInfoScreen()
	{
		system("cls");
		ClsUpdateClientScreen::UpdateClient();

	}

	static void _ShowFindClientScreen()
	{
		system("cls");
		ClsFindClient::FindClient();
	}

	static void _ShowTransactionsScreen()
	{
		system("cls");
		ClsTransactionMenu::ShowTransactionMenu();
	}

	static void _ShowMangeUsersScreen()
	{
		system("cls");
		ClsManageUsersScreen::ManageUsersScreen();
	}

	static void _ShowLogInRegisterScreen()
	{
		system("cls");
		ClsLogInRegister::PrintLogInRegisterScreen();
	}

	static void _ShowCurrencyExchangeScreen()
	{
		system("cls");
		ClsCurrencyExchangeScreen::CurrencyExchangeScreen();
	}

	static void _LongOut()
	{
		system("cls");
		CurrentUser = ClsBankUser::Find("", "");
	}

	static void _BackToMainMenu()
	{
		cout << "\n\n\nPress any key to go back to main menu...\n";
		system("pause>0");

		ShowMainMenu();
	}

	static int _ReadMainMenuAction()
	{
		int chose;
		cout << setw(40) << "" << "Please choose what to do: [1 to 10] ";
		return chose = ClsInputValidate::ReadIntNumberBetween(1, 10, "Invalid chose, Please choose again");
	}

	static void _PerformMainMenuAction(enMainMenu Action)
	{

		switch (Action)
		{
		case enMainMenu::eShowClientsList:
			_ShowClientsListScreen();
			_BackToMainMenu();
			break;
		case enMainMenu::eAddNemwClient:
			_ShowAddNewClientScreen();
			_BackToMainMenu();
			break;
		case enMainMenu::eDeleteClient:
			_ShowDeleteClientScreen();
			_BackToMainMenu();
			break;
		case enMainMenu::eUpdateClientInfo:
			_ShowUpdateClientInfoScreen();
			_BackToMainMenu();
			break;
		case enMainMenu::eFindClient:
			_ShowFindClientScreen();
			_BackToMainMenu();
			break;
		case enMainMenu::eTransactions:
			_ShowTransactionsScreen();
			_BackToMainMenu();
			break;
		case enMainMenu::eMangeUsers:
			_ShowMangeUsersScreen();
			_BackToMainMenu();
			break;
		case enMainMenu::eLogInRegister:
			_ShowLogInRegisterScreen();
			_BackToMainMenu();
		case enMainMenu::eCurrencyExchange:
			_ShowCurrencyExchangeScreen();
			_BackToMainMenu();
		case enMainMenu::eLongout:
			_LongOut();
			break;
		}

	}

public:

	static void ShowMainMenu()
	{
	
		system("cls");
		_ShowHeaderScreen("\t     Main menu");

		cout << setw(40) << "" << "==================================" << endl;
		cout << setw(50) << "" << "Main menu screen" << endl;
		cout << setw(40) << "" << "==================================" << endl;
		cout << setw(47) << "" << "[1] Show clients list" << endl;
		cout << setw(47) << "" << "[2] Add new client" << endl;
		cout << setw(47) << "" << "[3] Delete client" << endl;
		cout << setw(47) << "" << "[4] Update client info" << endl;
		cout << setw(47) << "" << "[5] Find Client" << endl;
		cout << setw(47) << "" << "[6] Transactions" << endl;
		cout << setw(47) << "" << "[7] Mange Users" << endl;
		cout << setw(47) << "" << "[8] LogIn Register" << endl;
		cout << setw(47) << "" << "[9] Currency Exchange" << endl;
		cout << setw(47) << "" << "[10] Long out" << endl;
		cout << setw(40) << "" << "==================================" << endl;

		_PerformMainMenuAction((enMainMenu)_ReadMainMenuAction());

		

	}

};

