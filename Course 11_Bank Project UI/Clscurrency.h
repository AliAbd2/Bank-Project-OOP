#pragma once

#include <iostream>
#include <vector>
#include <fstream>
#include "ClsString.h"
#include <string>

using namespace std;

class ClsCurrency
{

	enum EnMode { enEmptyMode = 0, enUpdateMode = 1 };
	
	EnMode _mode;

	string _CountryName;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;

	static ClsCurrency _ConvertStringToRecord(string Record, string Separator = "#//#")
	{

		vector <string> SplitRecord = ClsString::Split(Record, Separator);

		return ClsCurrency(enUpdateMode, SplitRecord[0], SplitRecord[1], SplitRecord[2], stof(SplitRecord[3]));

	}

	static string _ConvertRecordToString(ClsCurrency Record, string Separator = "#//#")
	{
		
		return Record._CountryName + Separator + Record._CurrencyCode + Separator + Record._CurrencyName + Separator + to_string(Record._Rate);

	}

	static vector <ClsCurrency> _LoadDataFromFile()
	{

		fstream File;
		vector <ClsCurrency> Currencies;

		File.open("Currencies.txt", ios::in);

		if (File.is_open())
		{
			string Record;
			while (getline(File, Record))
			{

				Currencies.push_back(_ConvertStringToRecord(Record));

			}
			File.close();
		}

		return Currencies;

	}

	static void _SaveDataToFile(vector <ClsCurrency> Currencies)
	{

		fstream File;

		File.open("Currencies.txt", ios::out);

		if (File.is_open())
		{

			for (ClsCurrency& C : Currencies)
			{

				File << _ConvertRecordToString(C) << endl;

			}
			
			File.close();

		}

	}

	void _Update()
	{

		vector <ClsCurrency> Currencies = _LoadDataFromFile();

		for (ClsCurrency& C : Currencies)
		{

			if (C.CurrencyCode() == CurrencyCode())
			{

				C = *this;
				break;
			}

		}

		_SaveDataToFile(Currencies);

	}

	static ClsCurrency _GetEmptyObject()
	{

		return ClsCurrency(enEmptyMode, "", "", "", 0);

	}

public:

	ClsCurrency(EnMode Mode, string CountryName, string CurrencyCode, string CurrencyName, float Rate)
	{

		_mode = Mode;
		_CountryName = CountryName;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;

	}

	string CountryName()
	{
		return _CountryName;
	}

	string CurrencyCode()
	{
		return _CurrencyCode;
	}

	string CurrencyName()
	{
		return _CurrencyName;
	}

	float Rate()
	{
		return _Rate;
	}

	void UpdateRate(float Rate)
	{
		_Rate = Rate;
		_Update();
	}

	static ClsCurrency FindByCurrencyCode(string CurrencyCode)
	{

		vector <ClsCurrency> Currencies = _LoadDataFromFile();
		ClsString::UpperAllLetters(CurrencyCode);

		for (ClsCurrency C : Currencies)
		{


			if (C.CurrencyCode() == CurrencyCode)
			{

				return C;

			}

		}

		return _GetEmptyObject();

	}

	static ClsCurrency FindByCountryName(string CountryName)
	{

		vector <ClsCurrency> Currencies = _LoadDataFromFile();
		ClsString::UpperAllLetters(CountryName);

		for (ClsCurrency C : Currencies)
		{
			string St = C.CountryName();
			ClsString::UpperAllLetters(St);

			if (St == CountryName)
			{

				return C;

			}

		}

		return _GetEmptyObject();

	}

	bool IsEmpty()
	{
		return _mode == enEmptyMode;
	}

	static bool IsCurrencyExist(string CurrencyCode)
	{
		ClsCurrency Currency = ClsCurrency::FindByCurrencyCode(CurrencyCode);
		return (!Currency.IsEmpty());
	}

	static vector <ClsCurrency> GetCurrencyList()
	{
		return _LoadDataFromFile();
	}

	static double Exchange(double Amount, ClsCurrency ExchangeFrom, ClsCurrency ExchangeTo)
	{

		return Amount / ExchangeFrom.Rate() * ExchangeTo.Rate();

	}

};
