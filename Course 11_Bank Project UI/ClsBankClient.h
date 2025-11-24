#pragma once
#include <iostream>
#include "ClsPerson.h"
#include <vector>
#include "ClsInputValidate.h"
#include "ClsString.h"
#include <string>
#include <fstream>

using namespace std;

class ClsBankClient : public ClsPerson
{

	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };

	enMode _Mode;

	string _AccountNumber;
	string _PinCode;
	double _Balance;

	bool _MarkForDelete = false;

	static string _ConvertClientObjectToLine(ClsBankClient BankClient, string Separator = "#//#")
	{
		string Line;

		Line = BankClient.FirstName + Separator;
		Line += BankClient.LastName + Separator;
		Line += BankClient.Email + Separator;
		Line += BankClient.Phone + Separator;
		Line += BankClient.AccountNumber() + Separator;
		Line += BankClient.PinCode + Separator;
		Line += to_string(BankClient.Balance);

		return Line;

	}

	static ClsBankClient _ConvertLineToClientObject(string Line, string Separator = "#//#")
	{

		vector <string> _VClient = ClsString::Split(Line, Separator);

		return ClsBankClient(UpdateMode, _VClient[0], _VClient[1], _VClient[2], _VClient[3], _VClient[4],
			_VClient[5], stof(_VClient[6]));

	}

	static ClsBankClient _GetEmptyObject()
	{
		return ClsBankClient(EmptyMode, "", "", "", "", "", "", 0);
	}

	static vector <ClsBankClient> _ReadClientsFromFile()
	{

		fstream File;
		vector <ClsBankClient> _VClients;
		
		File.open("Clients.txt", ios::in);

		if (File.is_open())
		{

			string Line;
			while (getline(File, Line))
			{

				_VClients.push_back(_ConvertLineToClientObject(Line));

			}
			File.close();
		}

		return _VClients;

	}

	static void _SaveClientsToFile(vector <ClsBankClient> _VClients)
	{

		fstream File;

		File.open("Clients.txt", ios::out);

		if (File.is_open())
		{

			for (ClsBankClient& C : _VClients)
			{
				if (!C.MarkClientForDelete())
				{
					File << _ConvertClientObjectToLine(C) << endl;
				}
			}

			File.close();
		}

	}

	void _AddDataLineToFile(string Line)
	{

		fstream File;

		File.open("Clients.txt", ios::app);

		if (File.is_open())
		{

			File << Line << endl;

		}

		File.close();

	}

	 void _Update()
	{

		vector <ClsBankClient> _VClients = _ReadClientsFromFile();

		for (ClsBankClient& C : _VClients)
		{

			if (C.AccountNumber() == AccountNumber())
			{

				C = *this;
				break;
			}

		}

		_SaveClientsToFile(_VClients);

	}

	 void _AddNew()
	 {
		 _AddDataLineToFile(_ConvertClientObjectToLine(*this));
	 }

	 string _ConvertTransferRecordToString(double Amount, ClsBankClient DestinationClient, string UserName, string Separator = "#//#")
	 {
		 return ClsDate::GetSystemDateAsString() + " - " + ClsDate::GetSystemTimeAsString() + Separator + AccountNumber() + Separator +
			 DestinationClient.AccountNumber() + Separator + to_string(Amount) + Separator + to_string(Balance) + Separator + to_string(DestinationClient.Balance) + Separator + UserName;
	 }

	 void _SaveTransferToFile(double Amount, ClsBankClient DestinationClient, string UserName, string Separator = "#//#")
	 {

		 fstream File;

		 File.open("TransferHistory.txt", ios::out | ios::app);

		 if (File.is_open())
		 {

			 File << _ConvertTransferRecordToString(Amount, DestinationClient, UserName, Separator) << endl;

		 }

		 File.close();

	 }

	 struct StTransfer;

	static StTransfer _ConvertStringToTransferRecord(string Line, string Separator = "#//#")
	 {

		 vector <string> Record = ClsString::Split(Line, Separator);

		 StTransfer Tr;

		 Tr.Date = Record[0];
		 Tr.SourceAccountNumber = Record[1];
		 Tr.DestinationAccountNumber = Record[2];
		 Tr.Amount = stof(Record[3]);
		 Tr.SourceBalance = stof(Record[4]);
		 Tr.DestinationBalance = stof(Record[5]);
		 Tr.User = Record[6];


		 return Tr;

	 }

public:

	ClsBankClient(enMode Mode, string FirstName, string LastName, string Email, string Phone,string AccountNumber, string PinCode, float Balance) :
		ClsPerson(FirstName, LastName, Email, Phone)
	{

		_Mode = Mode;
		_AccountNumber = AccountNumber;
		_PinCode = PinCode;
		_Balance = Balance;

	}

	struct StTransfer
	{

		string Date;
		string SourceAccountNumber;
		string DestinationAccountNumber;
		float Amount;
		float SourceBalance;
		float DestinationBalance;
		string User;

	};

	string AccountNumber()
	{
		return _AccountNumber;
	}

	bool MarkClientForDelete()
	{
		return _MarkForDelete;
	}

	bool IsEmpty()
	{
		return (_Mode == EmptyMode);
	}

	void SetPinCode(string PinCode)
	{
		_PinCode = PinCode;
	}

	string GetPinCode()
	{
		return _PinCode;
	}

	__declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;

	void SetBalance(float Balance)
	{
		_Balance = Balance;
	}

	double GetBalance()
	{
		return _Balance;
	}

	__declspec(property(get = GetBalance, put = SetBalance)) double Balance;

	static ClsBankClient Find(string AccountNumber)
	{

		fstream File;

		File.open("Clients.txt", ios::in);

		if (File.is_open())
		{
			string Line;
			while (getline(File, Line))
			{

				if (_ConvertLineToClientObject(Line).AccountNumber() == AccountNumber)
					return _ConvertLineToClientObject(Line);

			}

			File.close();

		}

		return _GetEmptyObject();

	}

	static ClsBankClient Find(string AccountNumber, string PinCode)
	{

		fstream File;

		File.open("Clients.txt", ios::in);

		if (File.is_open())
		{
			string Line;
			while (getline(File, Line))
			{

				if (_ConvertLineToClientObject(Line).AccountNumber() == AccountNumber && _ConvertLineToClientObject(Line).PinCode == PinCode)
					return _ConvertLineToClientObject(Line);

			}

			File.close();

		}

		return _GetEmptyObject();

	}

	static ClsBankClient GetAddNewObject(string AccountNumber)
	{

		return ClsBankClient(AddNewMode, "", "", "", "", AccountNumber, "", 0);

	}

	static bool IsClientExist(string AccountNumber)
	{
		ClsBankClient Client = Find(AccountNumber);
		return (!Client.IsEmpty());
	}

	enum enSaveResult { svFaildEmptyObject = 0, svSucceeded = 1, svFailAccountNumberExist = 2 };

	enSaveResult Save()
	{

		switch (_Mode)
		{
		case enMode::EmptyMode:
			return enSaveResult::svFaildEmptyObject;

		case enMode::UpdateMode:
			_Update();
			return enSaveResult::svSucceeded;

		case enMode::AddNewMode:
			if (ClsBankClient::IsClientExist(_AccountNumber))
			{
				return enSaveResult::svFailAccountNumberExist;
			}
			else
			{
				_AddNew();

				_Mode = enMode::UpdateMode;
				return enSaveResult::svSucceeded;
			}

		}

	}

	bool Delete()
	{

		vector < ClsBankClient> _VClients = _ReadClientsFromFile();

		for (ClsBankClient& C : _VClients)
		{

			if (C.AccountNumber() == AccountNumber())
			{

				C._MarkForDelete = true;
				break;

			}

		}

		_SaveClientsToFile(_VClients);
		*this = _GetEmptyObject();

		return true;

	}

	static vector <ClsBankClient> GetClientsData()
	{
		return _ReadClientsFromFile();
	}

	static double GetTotalBalances()
	{

		vector <ClsBankClient> Clients = _ReadClientsFromFile();
		double Total = 0;

		for (ClsBankClient& Client : Clients)
		{

			Total += Client.Balance;

		}

		return Total;

	}

	void Deposit(double Amount)
	{

		_Balance += Amount;
		Save();

	}

	void Withdraw(double Amount)
	{

		_Balance -= Amount;
		Save();

	}

	bool Transfer(double Amount, ClsBankClient& DestinationClient, string UserName)
	{

		if (Amount > Balance)
			return false;

		Withdraw(Amount);
		DestinationClient.Deposit(Amount);
		_SaveTransferToFile(Amount, DestinationClient, UserName);
		return true;

	}

	static vector <StTransfer> ReadTransferHistoryFromFile()
	{

		vector <StTransfer> TransferHistory;

		fstream File;

		File.open("TransferHistory.txt", ios::in);
		
		if (File.is_open())
		{
			string Line;

			while (getline(File, Line))
			{

				TransferHistory.push_back(_ConvertStringToTransferRecord(Line));

			}

			File.close();

		}

		return TransferHistory;

	}

};
