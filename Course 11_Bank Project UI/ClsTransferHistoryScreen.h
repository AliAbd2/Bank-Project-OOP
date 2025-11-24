#pragma once
#include "ClsScreen.h"
#include "ClsBankClient.h"

class ClsTransferHistoryScreen : protected ClsScreen
{
	
	static void _PrintTransferRecord(ClsBankClient::StTransfer Transfer)
	{

		cout << "     " << left << "|" << setw(20) << Transfer.Date << "|" << setw(17) << Transfer.SourceAccountNumber << "|" << setw(17) << Transfer.DestinationAccountNumber << "|"
			<< setw(12) << Transfer.Amount << "|" << setw(12) << Transfer.SourceBalance << "|" << setw(12) << Transfer.DestinationBalance << "|" << setw(10) << Transfer.User << "\n";

	}

public:

	static void PrintTransferHistoryScreen()
	{

		vector <ClsBankClient::StTransfer> TransferHistory = ClsBankClient::ReadTransferHistoryFromFile();

		ClsScreen::_ShowHeaderScreen("      Transfer History screen", "\t  (" + to_string(TransferHistory.size()) + ") Transfer(s)");

		cout << "     --------------------------------------------------------------------------------------------------------------\n";
		cout << "     " << left << "|" << setw(20) << "Date" << "|" << setw(17) << "S.Account Number" << "|" << setw(17) << "D.Account Number" << "|"
			<< setw(12) << "Amount" << "|" << setw(12) << "S.Balance" << "|" << setw(12) << "D.Balance" << "|" << setw(10) << "User\n";
		cout << "--------------------------------------------------------------------------------------------------------------\n";

		if (TransferHistory.size() == 0)
		{
			cout << "     There are zero Transfers in the system.\n";
		}
		else
		{

			for (ClsBankClient::StTransfer Transfer : TransferHistory)
			{
				_PrintTransferRecord(Transfer);
			}

		}
		cout << "     --------------------------------------------------------------------------------------------------------------\n";



	}

};

