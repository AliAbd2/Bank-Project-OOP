#pragma once
#include "ClsScreen.h"
#include "ClsInputValidate.h"
#include "ClsUsesList.h"
#include "ClsAddNewUser.h"
#include "ClsDeleteUser.h"
#include "ClsUpdateUser.h"
#include "ClsFindUser.h"


class ClsManageUsersScreen : protected ClsScreen
{

	enum enManageUsers { eUsersList = 1, eAddNewUser = 2, eDeleteUser = 3, eUpdateUser = 4, eFindUser = 5, eBackToMainMenu = 6 };

	static void _UsersList()
	{
		system("cls");
		ClsUsesList::PrintUsersList();
	}

	static void _AddNewUser()
	{
		system("cls");
		ClsAddNewUser::AddNewUser();
	}

	static void _DeleteUser()
	{
		system("cls");
		ClsDeleteUser::DeleteUser();
	}

	static void _UpdateUserInfo()
	{
		system("cls");
		ClsUpdateUser::UpdateUser();
	}

	static void _FindUser()
	{
		system("cls");
		ClsFindUser::FindUser();
	}

	static void _BackToManageUsersScreen()
	{
		cout << "\n\nPress any key to back to manage users menu...";
		system("Pause>0");
		ManageUsersScreen();
	}

	static enManageUsers _ReadManageUsersMenuAction()
	{
		short Choice;
		cout << setw(40) << "" << "Please choose what to do? [1 to 6]: ";
		Choice = ClsInputValidate::ReadIntNumberBetween(1, 6, "Invalid choice, Please choose again: ");
		return (enManageUsers)Choice;
	}

	static void _PreformManageUsersMenuAction(enManageUsers Choice)
	{

		switch (Choice)
		{
		case enManageUsers::eUsersList:
			_UsersList();
			_BackToManageUsersScreen();
			break;
		case enManageUsers::eAddNewUser:
			_AddNewUser();
			_BackToManageUsersScreen();
			break;
		case enManageUsers::eDeleteUser:
			_DeleteUser();
			_BackToManageUsersScreen();
			break;
		case enManageUsers::eUpdateUser:
			_UpdateUserInfo();
			_BackToManageUsersScreen();
			break;
		case enManageUsers::eFindUser:
			_FindUser();
			_BackToManageUsersScreen();
			break;
		case enManageUsers::eBackToMainMenu:
			break;
		}

	}

public:

	static void ManageUsersScreen()
	{

		if (ClsScreen::AccessDenied(ClsBankUser::enPermissions::eManageUsers))
		{
			return;
		}

		system("cls");

		ClsScreen::_ShowHeaderScreen("\tManage users screen");

		cout << setw(40) << "" << "==================================" << endl;
		cout << setw(47) << "" << " Manage Users Minu" << endl;
		cout << setw(40) << "" << "==================================" << endl;
		cout << setw(47) << "" << "[1] Users List." << endl;
		cout << setw(47) << "" << "[2] Add New User." << endl;
		cout << setw(47) << "" << "[3] Delete User." << endl;
		cout << setw(47) << "" << "[4] Update User Info." << endl;
		cout << setw(47) << "" << "[5] Find User." << endl;
		cout << setw(47) << "" << "[6] Main Menu." << endl;
		cout << setw(40) << "" << "==================================" << endl;

		_PreformManageUsersMenuAction(_ReadManageUsersMenuAction());

	}

};

