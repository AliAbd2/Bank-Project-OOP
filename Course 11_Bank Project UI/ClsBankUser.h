#pragma once
#include <iostream>
#include <vector>
#include "ClsPerson.h"
#include <fstream>
#include <string>
#include "ClsString.h"
#include "ClsDate.h"
#include "Global.h"
#include "ClsUtil.h"

using namespace std;

class ClsBankUser : public ClsPerson
{


	enum enMode { EmptyMode = 0, UpdateMode = 1, AddNewMode = 2 };

	enMode _Mode;

	static const short EncryptionKey = 5;

	string _UserName;
	string _Password;
	int _Permissions;

	bool _MarkForDelete = false;

	static string _ConvertUserObjectToLine(ClsBankUser User, string Separator = "#//#")
	{
		string Line;

		Line = User.FirstName + Separator;
		Line += User.LastName + Separator;
		Line += User.Email + Separator;
		Line += User.Phone + Separator;
		Line += User.UserName + Separator;
		Line += clsUtil::EncryptText((User.Password), EncryptionKey) +Separator;
		Line += to_string(User.Permissions);

		return Line;

	}

	static ClsBankUser _ConvertLineToUserObject(string Line, string Separator = "#//#")
	{

		vector <string> _VUser = ClsString::Split(Line, Separator);

		return ClsBankUser(UpdateMode, _VUser[0], _VUser[1], _VUser[2], _VUser[3], _VUser[4],
			clsUtil::DecryptText(_VUser[5], EncryptionKey), stoi(_VUser[6]));

	}

	static ClsBankUser _GetEmptyObject()
	{
		return ClsBankUser(EmptyMode, "", "", "", "", "", "", 0);
	}

	static vector <ClsBankUser> _ReadUsersFromFile()
	{

		fstream File;
		vector <ClsBankUser> _VUsers;

		File.open("Users.txt", ios::in);

		if (File.is_open())
		{

			string Line;
			while (getline(File, Line))
			{

				_VUsers.push_back(_ConvertLineToUserObject(Line));

			}
			File.close();
		}

		return _VUsers;

	}

	static void _SaveUsersToFile(vector <ClsBankUser> _VUsers)
	{

		fstream File;

		File.open("Users.txt", ios::out);

		if (File.is_open())
		{

			for (ClsBankUser& C : _VUsers)
			{
				if (!C.MarkUserForDelete())
				{
					File << _ConvertUserObjectToLine(C) << endl;
				}
			}

			File.close();
		}

	}

	void _AddDataLineToFile(string Line)
	{

		fstream File;

		File.open("Users.txt", ios::app);

		if (File.is_open())
		{

			File << Line << endl;

		}

		File.close();

	}

	void _Update()
	{

		vector <ClsBankUser> _VUsers = _ReadUsersFromFile();

		for (ClsBankUser& U : _VUsers)
		{

			if (U.UserName == UserName)
			{

				U = *this;
				break;
			}

		}

		_SaveUsersToFile(_VUsers);

	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertUserObjectToLine(*this));
	}

	string _LogInInfoToString(string Separator = "#//#")
	{

		return ClsDate::GetSystemDateAsString() + " - " + ClsDate::GetSystemTimeAsString() +
			Separator + UserName + Separator + Password + Separator + to_string(Permissions);

	}

	struct StLoginRegister;

	static StLoginRegister _LogInInStringToRecord(string Record,string Separator = "#//#")
	{

		vector <string> R = ClsString::Split(Record, Separator);
		StLoginRegister LogIn;

		LogIn.Date = R[0];
		LogIn.UserName = R[1];
		LogIn.Password = R[2];
		LogIn.Permissions = stoi(R[3]);


		return LogIn;
	}

public:

	enum enPermissions { eAll = -1, eShowClientsList = 1, eAddNewClient = 2, eDeleteClient = 4, eUpdateClient = 8, eFindClient = 16, eTransactionsMenu = 32, eManageUsers = 64 , eLogInRegister = 128, eCurrencyExchange = 256};

	struct StLoginRegister
	{

		string Date;
		string UserName;
		string Password;
		int Permissions;

	};

	ClsBankUser(enMode Mode, string FirstName, string LastName, string Email, string Phone, string UserName, string Password, int Permissions) :
		ClsPerson(FirstName, LastName, Email, Phone)
	{

		_Mode = Mode;
		_UserName = UserName;
		_Password = Password;
		_Permissions = Permissions;

	}

	void SetUserName(string UserName)
	{
		_UserName = UserName;
	}

	string GetUserName()
	{
		return _UserName;
	}

	__declspec(property(get = GetUserName, put = SetUserName)) string UserName;

	void SetPassword(string password)
	{
		_Password = password;
	}

	string GetPassword()
	{
		return _Password;
	}

	__declspec(property(get = GetPassword, put = SetPassword)) string Password;

	void SetPermissions(int Permissions)
	{
		_Permissions = Permissions;
	}

	int GetPermissions()
	{
		return _Permissions;
	}

	__declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;

	bool MarkUserForDelete()
	{
		return _MarkForDelete;
	}

	bool IsEmpty()
	{
		return (_Mode == EmptyMode);
	}

	static ClsBankUser Find(string UserName)
	{

		fstream File;

		File.open("Users.txt", ios::in);

		if (File.is_open())
		{
			string Line;
			while (getline(File, Line))
			{

				if (_ConvertLineToUserObject(Line).UserName == UserName)
					return _ConvertLineToUserObject(Line);

			}

			File.close();

		}

		return _GetEmptyObject();

	}

	static ClsBankUser Find(string UserName, string Password)
	{

		fstream File;

		File.open("Users.txt", ios::in);

		if (File.is_open())
		{
			string Line;
			while (getline(File, Line))
			{

				if (_ConvertLineToUserObject(Line).UserName == UserName && _ConvertLineToUserObject(Line).Password == Password)
					return _ConvertLineToUserObject(Line);

			}

			File.close();

		}

		return _GetEmptyObject();

	}

	static ClsBankUser GetAddNewObject(string UserName)
	{

		return ClsBankUser(AddNewMode, "", "", "", "", UserName, "", 0);

	}

	static bool IsUserExist(string UserName)
	{
		ClsBankUser User = Find(UserName);
		return (!User.IsEmpty());
	}

	enum enSaveResult { svFaildEmptyObject = 0, svSucceeded = 1, svFailUserNameExist = 2 };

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
			if (ClsBankUser::IsUserExist(_UserName))
			{
				return enSaveResult::svFailUserNameExist;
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

		vector < ClsBankUser> _VUsers = _ReadUsersFromFile();

		for (ClsBankUser& U : _VUsers)
		{

			if (U.UserName == UserName)
			{

				U._MarkForDelete = true;
				break;

			}

		}

		_SaveUsersToFile(_VUsers);
		*this = _GetEmptyObject();

		return true;

	}

	static vector <ClsBankUser> GetUsersList()
	{
		return _ReadUsersFromFile();
	}

	bool IsHaveAccess(enPermissions Permission)
	{

		if (this->Permissions == enPermissions::eAll)
			return true;

		if ((this->Permissions & Permission) == Permission)
			return true;
		else
			return false;

	}

	 void RegisterLogIn()
	{

		fstream File;

		File.open("LogRegister.txt", ios::out | ios::app);

		if (File.is_open())
		{

			File << _LogInInfoToString() << endl;

		}
		File.close();
	}

	 static vector <StLoginRegister> ReadRegisterLogInFromFile()
	 {

		 vector <StLoginRegister> Records;

		 fstream File;

		 File.open("LogRegister.txt", ios::in);

		 if (File.is_open())
		 {
			 string Record;

			 while (getline(File, Record))
			 {

				 Records.push_back(_LogInInStringToRecord(Record));

			 }
			 
			 File.close();
		 }

		 return Records;

	 }

};

