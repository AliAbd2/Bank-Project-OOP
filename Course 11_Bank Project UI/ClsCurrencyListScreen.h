#pragma once
#include "Clscurrency.h"
#include "ClsScreen.h"

class ClsCurrencyListScreen : protected ClsScreen
{

	static void _PrintCurrencyLine(ClsCurrency Currency)
	{
		cout << "     " << left << "|" << setw(35) << Currency.CountryName() << "|" << setw(15) << Currency.CurrencyCode() << "|" << setw(30) << Currency.CurrencyName() << "|"
			<< setw(15) << Currency.Rate() << endl;
	}

public:

	static void PrintCurrencyList()
	{

		vector < ClsCurrency> Currencies = ClsCurrency::GetCurrencyList();

		string Title, Subtitle;

		Title = "\t   Currencies List";
		Subtitle = "\t   (" + to_string(Currencies.size()) + ") Currency(s)";

		ClsScreen::_ShowHeaderScreen(Title, Subtitle);

		cout << "     ---------------------------------------------------------------------------------------------------------------" << endl;
		cout << "     " << left << "|" << setw(35) << "Country Name" << "|" << setw(15) << "Currency Code" << "|" << setw(30) << "Currency Name" << "|"
			<< setw(15) << "Rate/1$" << endl;
		cout << "     ---------------------------------------------------------------------------------------------------------------" << endl;

		for (ClsCurrency Currency : Currencies)
		{
			_PrintCurrencyLine(Currency);
		}

		cout << "     ---------------------------------------------------------------------------------------------------------------" << endl;

	}


};

