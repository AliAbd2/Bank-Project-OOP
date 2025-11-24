#pragma once
#include "Clscurrency.h"
#include "ClsScreen.h"
#include "ClsInputValidate.h"
#include "ClsCurrencyListScreen.h"
#include "ClsFindCurrencyScreen.h"
#include "ClsUpdateCurrencyRateScreen.h"
#include "ClsCurrencyCalculatorScreen.h"

class ClsCurrencyExchangeScreen :protected ClsScreen
{
	
	enum enCurrencyExchange { eListCurrencies = 1, eFindCurrency = 2, eUpdateRate = 3, eCurrencyCalculator = 4, eMainMenu = 5 };

	static void _ShowCurrenciesListScreen()
	{
		system("cls");
		ClsCurrencyListScreen::PrintCurrencyList();
	}

	static void _ShowFindCurrencyScreen()
	{
		system("cls");
		ClsFindCurrencyScreen::FindCurrencyScreen();
	}

	static void _ShowUpdateRateScreen()
	{
		system("cls");
		ClsUpdateCurrencyRateScreen::UpdateCurrencyRateScreen();
	}

	static void _ShowCurrencyCalculatorScreen()
	{
		system("cls");
		ClsCurrencyCalculatorScreen::CurrencyCalculatorScreen();
	}

	static void _ShowCurrencyExchangeScreen()
	{
		cout << "\n\nPress any key to go back to currency exchange screen...";
		system("pause>0");
		CurrencyExchangeScreen();

	}

	static enCurrencyExchange _ReadCurrencyExchangeMenuAction()
	{
		cout << setw(40) << "" << "Please enter what to do? [1 to 5] ";
		int Choice = ClsInputValidate::ReadIntNumberBetween(1, 5, "Invalid number, Please enter another.");
		return (enCurrencyExchange)Choice;

	}

	static void _PreformCurrencyExchangeMenuAction(enCurrencyExchange Action)
	{

		switch (Action)
		{
		case enCurrencyExchange::eListCurrencies:
			_ShowCurrenciesListScreen();
			_ShowCurrencyExchangeScreen();
			break;
		case enCurrencyExchange::eFindCurrency:
			_ShowFindCurrencyScreen();
			_ShowCurrencyExchangeScreen();
			break;
		case enCurrencyExchange::eUpdateRate:
			_ShowUpdateRateScreen();
			_ShowCurrencyExchangeScreen();
			break;
		case enCurrencyExchange::eCurrencyCalculator:
			_ShowCurrencyCalculatorScreen();
			_ShowCurrencyExchangeScreen();
			break;
		case enCurrencyExchange::eMainMenu:
		{



		}
		}

	}

public:

	static void CurrencyExchangeScreen()
	{


		if (ClsScreen::AccessDenied(ClsBankUser::enPermissions::eManageUsers))
		{
			return;
		}

		system("cls");

		ClsScreen::_ShowHeaderScreen("     Currency Exchange screen");

		cout << setw(40) << "" << "==================================" << endl;
		cout << setw(46) << "" << "Currency Exchange Minu" << endl;
		cout << setw(40) << "" << "==================================" << endl;
		cout << setw(47) << "" << "[1] List Currencies." << endl;
		cout << setw(47) << "" << "[2] Find Currency." << endl;
		cout << setw(47) << "" << "[3] Update Rate." << endl;
		cout << setw(47) << "" << "[4] Currency Calculator." << endl;
		cout << setw(47) << "" << "[5] Main Menu." << endl;
		cout << setw(40) << "" << "==================================" << endl;

		_PreformCurrencyExchangeMenuAction(_ReadCurrencyExchangeMenuAction());
	}

};

