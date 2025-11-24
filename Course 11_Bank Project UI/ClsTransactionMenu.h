#pragma once
#include"ClsScreen.h"
#include <iostream>
#include <iomanip>
#include "ClsInputValidate.h"
#include "ClsDepositScreen.h"
#include "ClsWithdrawScreen.h"
#include "ClsTotalBalancesScreen.h"
#include "ClsTransferScreen.h"
#include "ClsTransferHistoryScreen.h"

using namespace std;

class ClsTransactionMenu : protected ClsScreen
{

	enum enTransactions { enDeposit = 1, enWithdraw = 2, enTotalBalance = 3, enTransfer = 4, enTransferHistory = 5, enBackToMainMenu = 6 };

	static void _ShowDepositScreen()
	{
		system("cls");
		ClsDepositScreen::ShowDepositScreen();
	}

	static void _ShowWithdrawScreen()
	{
		system("cls");
		ClsWithdrawScreen::ShowWithdrawScreen();
	}

	static void _ShowTotalBalances()
	{
		system("cls");
		ClsTotalBalancesScreen::PrintTotalBalances();
	}

	static void _ShowTransferScreen()
	{
		system("cls");
		ClsTransferScreen::PrintTransferScreen();
	}

	static void _ShowTransferHistoryScreen()
	{
		system("cls");
		ClsTransferHistoryScreen::PrintTransferHistoryScreen();
	}

	static void _BackToTransactionsMenu()
	{
		cout << "\n\n\nPress any key to back to transactions menu..." << endl;
		system("pause>0");
		ShowTransactionMenu();
	}

	static int _ReadTransactionMenuAction()
	{
		cout << setw(40) << "" << "Please choose what to do: [1 to 6] ";
		int Num = ClsInputValidate::ReadIntNumberBetween(1,6,"\nInvalid chose, Pleas choose again.");
		return Num;
	}

	static void _PreformTransactionMenuAction(enTransactions Chose)
	{

		switch (Chose)
		{
		case enTransactions::enDeposit:
			_ShowDepositScreen();
			_BackToTransactionsMenu();
			break;
		case enTransactions::enWithdraw:
			_ShowWithdrawScreen();
			_BackToTransactionsMenu();
			break;
		case enTransactions::enTotalBalance:
			_ShowTotalBalances();
			_BackToTransactionsMenu();
			break;
		case enTransactions::enTransfer:
			_ShowTransferScreen();
			_BackToTransactionsMenu();
			break;
		case enTransactions::enTransferHistory:
			_ShowTransferHistoryScreen();
			_BackToTransactionsMenu();
			break;
		case enTransactions::enBackToMainMenu:
		{

		}

		}

	}

public:

	static void ShowTransactionMenu()
	{

		if (ClsScreen::AccessDenied(ClsBankUser::enPermissions::eTransactionsMenu))
		{
			return;
		}

		system("cls");

		ClsScreen::_ShowHeaderScreen("\tTransaction Menu");

		cout << setw(40) << "" << "==================================\n";
		cout << setw(47) << "" << "[1] Deposit.\n";
		cout << setw(47) << "" << "[2] Withdraw.\n";
		cout << setw(47) << "" << "[3] Total Balances.\n";
		cout << setw(47) << "" << "[4] Transfer.\n";
		cout << setw(47) << "" << "[5] Transfer history.\n";
		cout << setw(47) << "" << "[6] Back to main menu.\n";
		cout << setw(40) << "" << "==================================\n";

		_PreformTransactionMenuAction((enTransactions)_ReadTransactionMenuAction());

	}

};

