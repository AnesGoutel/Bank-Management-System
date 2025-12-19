#include <iostream>
#include<string>
#include<iomanip>
#include<vector>
#include<fstream>

using namespace std;

const string FileName = "Document.txt";


//=================================================================================


string ReadStringNumber(string message) {

	string N;

	cout << message << " ";
	cin >> N;

	return N;
}

int ReadIntegerNumber(string message) {

	int N;

	cout << message << " ";
	cin >> N;

	return N;
}

double ReadAmountToDeposit(string message) {

	double Amount;

	cout << message << " ";
	cin >> Amount;

	return Amount;
}

//=================================================================================


enum enMenueChoice {
	eShowClientList = 1, eAddNewClient = 2, eDeleteOneClient = 3,
	eUpdateClientInfo = 4, eFindClient = 5, eTransactions = 6, eExit = 7
};

enum enTransactionChoice { eDeposit = 1, eWithdraw = 2, eTotalBalance = 3, eExitTransactionMenu = 4 };

struct stClientData {

	string AccountNumber;
	string PinCode;
	string Name;
	string PhoneNumber = "";
	double AccountBalance;
	bool DeleteMark = false;

};




//=================================================================================

stClientData ReadClientData(vector<stClientData>& vClientsData) {

	stClientData Anes;

	cout << "Enter Account Number ?  ";
	getline(cin >> ws, Anes.AccountNumber);

	for (stClientData& C : vClientsData) {

		while (Anes.AccountNumber == C.AccountNumber) {
			cout << "This Account Number already exists, please enter another one ! ";
			getline(cin >> ws, Anes.AccountNumber);
		}

	}



	cout << "Enter PinCode ?  ";
	getline(cin, Anes.PinCode);


	cout << "Enter FullName ?  ";
	getline(cin, Anes.Name);


	cout << "Enter Phone Number ?  ";
	getline(cin, Anes.PhoneNumber);

	cout << "Enter Account Balance ?  ";
	cin >> Anes.AccountBalance;



	vClientsData.push_back(Anes);

	return Anes;
}

void PrintClientData(stClientData Anes) {

	cout << "\n\nThe following are the client details :  \n";
	cout << "-----------------------------------------\n";

	cout << "Account Number :  " << Anes.AccountNumber << endl;
	cout << "Pin Code       :  " << Anes.PinCode << endl;
	cout << "Name           :  " << Anes.Name << endl;
	cout << "Phone Number   :  " << Anes.PhoneNumber << endl;
	cout << "Account Balance:  " << Anes.AccountBalance << endl;
	cout << "-----------------------------------------\n\n";


}

//=================================================================================

void PerformMainMenueOption(enMenueChoice Option, vector<stClientData> V);  //This is a declaration
void TransationMenue(vector<stClientData>& vClientsData);              //This is a declaration
void BackToTransactionMenue(vector<stClientData> vClientsData);       //This is a declaration

//=================================================================================


vector<string> StoreWordsInVector(string Sentence, string Delimiter) {

	vector<string> vWords;


	size_t Pos = 0;
	string Word;

	while ((Pos = Sentence.find(Delimiter)) != std::string::npos) {

		Word = Sentence.substr(0, Pos);

		if (Word != "")
			vWords.push_back(Word);

		Sentence.erase(0, Pos + Delimiter.length());
	}

	if (Sentence != "")
		vWords.push_back(Sentence);

	return vWords;
}

stClientData ConvertLineToRecord(string Line, string Delimiter = "#//#") {

	/*stClientData Anes;

	short pos = Line.find(Delimiter);
	Anes.AccountNumber = Line.substr(0, pos);
	Line.erase(0, pos + Delimiter.length());

	pos = Line.find(Delimiter);
	Anes.PinCode = Line.substr(0, pos);
	Line.erase(0, pos + Delimiter.length());

	pos = Line.find(Delimiter);
	Anes.Name = Line.substr(0, pos);
	Line.erase(0, pos + Delimiter.length());

	pos = Line.find(Delimiter);
	Anes.PhoneNumber = Line.substr(0, pos);
	Line.erase(0, pos + Delimiter.length());

	pos = Line.find(Delimiter);
	Anes.AccountBalance = stod(Line.substr(0, pos));
	Line.erase(0, pos + Delimiter.length());

	return Anes;*/



	stClientData Anes;
	vector<string> vClientData = StoreWordsInVector(Line, Delimiter);



	Anes.AccountNumber = vClientData[0];
	Anes.PinCode = vClientData[1];
	Anes.Name = vClientData[2];
	Anes.PhoneNumber = vClientData[3];
	Anes.AccountBalance = stod(vClientData[4]);

	return Anes;
}

string ConvertRecordToLine(stClientData Anes, string Delimiter = "#//#") {

	string Line = "";


	Line += Anes.AccountNumber + Delimiter;
	Line += Anes.PinCode + Delimiter;
	Line += Anes.Name + Delimiter;
	Line += Anes.PhoneNumber + Delimiter;
	Line += to_string(Anes.AccountBalance);

	return Line;

}

vector<stClientData> vAllClientsData(string FileName) {

	vector<stClientData> vAllClientsData;

	fstream MyFile;

	MyFile.open(FileName, ios::in);

	if (MyFile.is_open()) {

		string Line;
		stClientData Client;

		while (getline(MyFile, Line)) {

			Client = ConvertLineToRecord(Line);
			vAllClientsData.push_back(Client);

		}

	}

	MyFile.close();

	return vAllClientsData;
}




//=================================================================================

void ShowClientsList(vector<stClientData>& vClientsData) {



	cout << "\t\t\t\tClient List (" << vClientsData.size() << ") Clients.\t\t\n\n";

	cout << "----------------------------------------------------------------------------------------\n";
	cout << "| " << setw(15) << left << "Account Number" << "| " << setw(9) << left << "PinCode" << "| " << setw(25) << left << "Client Name" << "| " << setw(12) << left << "Phone" << "| " << setw(12) << left << "Balance" << endl;
	cout << "----------------------------------------------------------------------------------------\n";




	for (stClientData& Client : vClientsData) {

		cout << "| " << setw(15) << left << Client.AccountNumber << "| " << setw(9) << left << Client.PinCode << "| " << setw(25) << left << Client.Name << "| " << setw(12) << left << Client.PhoneNumber << "| " << setw(12) << left << Client.AccountBalance << endl;
	}
	cout << "----------------------------------------------------------------------------------------\n\n";



}

//=================================================================================

void AddClient(vector<stClientData>& vClientsData) {



	cout << "==============================================================\n";
	cout << "                        Add New Number Screen\n";
	cout << "==============================================================\n\n";


	bool Repeat = true;
	fstream MyFile;
	MyFile.open(FileName, ios::out | ios::app);

	do {

		cout << "You want to add a new Client ! welcome : \n\n";

		stClientData NewClient = ReadClientData(vClientsData);
		string Line = ConvertRecordToLine(NewClient);

		if (MyFile.is_open()) {

			MyFile << Line << endl;
		}

		cout << "\n\nDo you want to add New Client ? (1:Yes  /  0:No)  : ";
		cin >> Repeat;

	} while (Repeat == true);

	MyFile.close();



}

//=================================================================================


bool IsClientFound(vector<stClientData> vClientsData, string AccountNumber, stClientData& Client) {

	for (stClientData& C : vClientsData) {

		if (C.AccountNumber == AccountNumber) {

			Client = C;
			return true;
		}
	}

	return false;
}

void SaveClientsDataToFile(string FileName, vector<stClientData>& vAllClientsData) {

	fstream MyFile;
	MyFile.open(FileName, ios::out);

	string Line;

	if (MyFile.is_open()) {

		for (stClientData& C : vAllClientsData) {

			Line = ConvertRecordToLine(C);
			MyFile << Line << endl;
		}

	}

	MyFile.close();
}

void MarkClientToDelete(vector<stClientData>& vClientsData, string AccountNumber) {

	for (stClientData& C : vClientsData) {

		if (C.AccountNumber == AccountNumber) {

			C.DeleteMark = true;
			break;
		}
	}

}

void UpdateClientsList(vector<stClientData>& vClientsData) {

	vector<stClientData> vUpdatedVector;

	for (stClientData& C : vClientsData) {

		if (C.DeleteMark == false) {
			vUpdatedVector.push_back(C);

		}
	}

	vClientsData = vUpdatedVector;
}

void DeleteClient(vector<stClientData>& vClientsData) {



	cout << "==============================================================\n";
	cout << "                        Delete Client Screen\n";
	cout << "==============================================================\n\n";

	string AccountNumber = ReadStringNumber("Please enter Account Number to delete ? ");
	stClientData Client;

	if (IsClientFound(vClientsData, AccountNumber, Client)) {

		PrintClientData(Client);

		bool YesOrNo;
		cout << "Are you sure you want to delete this client !? ";
		cin >> YesOrNo;

		if (YesOrNo) {
			MarkClientToDelete(vClientsData, AccountNumber);
			UpdateClientsList(vClientsData);
			SaveClientsDataToFile(FileName, vClientsData);

			cout << "\n\nClient deleted successfully ! \n\n";
		}

		else {
			cout << "\n\nDelete cancelled ! thanks ..\n\n";
		}
	}

	else {

		cout << "\n\nSorry, the Account Number you entered is not found ! ";
	}



}

//=================================================================================

stClientData ModifyInfosForSingleClient(stClientData& TargetedClient) {

	cout << "Enter PinCode ?  ";
	getline(cin >> ws, TargetedClient.PinCode);


	cout << "Enter FullName ?  ";
	getline(cin, TargetedClient.Name);


	cout << "Enter Phone Number ?  ";
	getline(cin, TargetedClient.PhoneNumber);

	cout << "Enter Account Balance ?  ";
	cin >> TargetedClient.AccountBalance;

	return TargetedClient;
}

void EditClientInfo(vector<stClientData>& vClientsData) {



	cout << "==============================================================\n";
	cout << "                      Edit Client's Infos Screen\n";
	cout << "==============================================================\n\n";

	string AccountNumber = ReadStringNumber("Please enter Account Number to Edit ? ");
	stClientData Client;

	if (IsClientFound(vClientsData, AccountNumber, Client)) {

		PrintClientData(Client);

		bool YesOrNo;
		cout << "Are you sure you want to edit this client !? ";
		cin >> YesOrNo;

		if (YesOrNo) {
			for (stClientData& C : vClientsData) {

				if (C.AccountNumber == AccountNumber) {

					C = ModifyInfosForSingleClient(C);
					break;
				}
			}

			SaveClientsDataToFile(FileName, vClientsData);
			cout << "\n\nClient edited successfully ! \n\n";
		}

		else
			cout << "\n\Edit cancelled ! thanks ..\n\n";

	}

	else {
		cout << "\n\nSorry, the Account Number you entered is not found ! ";
	}



}

//=================================================================================

void SearchForClient(vector<stClientData>& vClientsData) {



	cout << "==============================================================\n";
	cout << "                      Find Client Screen\n";
	cout << "==============================================================\n\n";

	string AccountNumber = ReadStringNumber("Please enter Account Number to search for ? ");
	stClientData Client;

	if (IsClientFound(vClientsData, AccountNumber, Client)) {

		PrintClientData(Client);
		cout << "\n\n      Thank you ! ";

	}

	else {
		cout << "\n\nThe client you are searching doesn't exist ! ";
	}



}

//=================================================================================


void ShowMainMenue(vector<stClientData> vClientsData) {

	system("cls");

	cout << "===================================================================\n";
	cout << "\t\t\tMain Menue Screen\n";
	cout << "===================================================================\n";
	cout << left << "\t [1]  Show Clients List.\n";
	cout << left << "\t [2]  Add New Client.\n";
	cout << left << "\t [3]  Delete Client.\n";
	cout << left << "\t [4]  Update Client Info.\n";
	cout << left << "\t [5]  Find Client.\n";
	cout << left << "\t [6]  Transactions.\n";
	cout << left << "\t [7]  Exit.\n";
	cout << "===================================================================\n";

	PerformMainMenueOption((enMenueChoice)ReadIntegerNumber("What do you want to do ? choose [1 -- 6] "), vClientsData);

}

void BackToMainMenue(vector<stClientData> vClientsData) {

	cout << "\n\nClick on any button to go back to main Menue ! ";
	system("pause>0");
	ShowMainMenue(vClientsData);
}

void PerformMainMenueOption(enMenueChoice Option, vector<stClientData> vClientsData) {

	switch (Option) {

	case enMenueChoice::eShowClientList:
		system("cls");
		ShowClientsList(vClientsData);
		BackToMainMenue(vClientsData);
		break;

	case enMenueChoice::eAddNewClient:
		system("cls");
		AddClient(vClientsData);
		BackToMainMenue(vClientsData);
		break;

	case enMenueChoice::eDeleteOneClient:
		system("cls");
		DeleteClient(vClientsData);
		BackToMainMenue(vClientsData);
		break;

	case enMenueChoice::eUpdateClientInfo:
		system("cls");
		EditClientInfo(vClientsData);
		BackToMainMenue(vClientsData);
		break;

	case enMenueChoice::eFindClient:
		system("cls");
		SearchForClient(vClientsData);
		BackToMainMenue(vClientsData);
		break;

	case enMenueChoice::eTransactions:
		system("cls");
		TransationMenue(vClientsData);
		ShowMainMenue(vClientsData);
		break;

	case enMenueChoice::eExit:
		system("cls");
		cout << "Programm ends .. thank you ! \n\n";
		break;

	}

}


//=================================================================================
//=================================================================================
//=================================================================================

void DepositBalanceToAccount(string AccountNumber, vector<stClientData>& vClientsData, double AmountToDeposit) {

	bool YesOrNo;
	cout << "\nSure do you want to deposit this amount ? ";
	cin >> YesOrNo;

	if (YesOrNo) {

		for (stClientData& C : vClientsData) {

			if (C.AccountNumber == AccountNumber) {
				C.AccountBalance = C.AccountBalance + AmountToDeposit;
				SaveClientsDataToFile(FileName, vClientsData);
				cout << "\n\Done successfully ! New Balance is : " <<
					C.AccountBalance << " ." << endl << endl;
				break;
			}
		}
	}

	else {
		cout << "\n\nDeposit Cancelled, Thank you tho .. \n\n";
	}

}

void Deposit(vector<stClientData>& vClientsData) {

	cout << "---------------------------------------------\n";
	cout << "              Deposit Screen\n";
	cout << "---------------------------------------------\n\n";

	string AccountNumber = ReadStringNumber("Please enter Account Number to make a deposit in ? ");
	stClientData Client;


	while (!IsClientFound(vClientsData, AccountNumber, Client)) {

		cout << "\n\nClient doesn't exist, please enter a valid account number ? ";
		cin >> AccountNumber;

	}

	PrintClientData(Client);

	double AmountToDeposit = ReadAmountToDeposit("Please enter the amount you want to deposit in this account ? ");

	DepositBalanceToAccount(AccountNumber, vClientsData, AmountToDeposit);

}

//=================================================================================

bool CheckAmountSufficiency(stClientData Client, double WithdrawAmount) {

	return (Client.AccountBalance >= WithdrawAmount);
}

void Withdraw(vector<stClientData>& vClientsData) {

	cout << "---------------------------------------------\n";
	cout << "              Withdraw Screen\n";
	cout << "---------------------------------------------\n\n";

	string AccountNumber = ReadStringNumber("Please enter Account Number to make a deposit in ? ");
	stClientData Client;


	while (!IsClientFound(vClientsData, AccountNumber, Client)) {

		cout << "\n\nClient doesn't exist, please enter a valid account number ? ";
		cin >> AccountNumber;

	}

	PrintClientData(Client);

	double AmountToWithdraw = ReadAmountToDeposit("Please enter the amount you want to Withdraw from this account ? ");

	while (!CheckAmountSufficiency(Client, AmountToWithdraw)) {

		cout << "\n\nAmount exceeds the balance, you can withdraw up to : " << Client.AccountBalance << endl;
		cout << "Please enter another amount ? ";
		cin >> AmountToWithdraw;
	}


	DepositBalanceToAccount(AccountNumber, vClientsData, -AmountToWithdraw);

}

//=================================================================================

double CalculateTotalBalance(vector<stClientData>& vClientsData) {

	double TotalBalance = 0.0;

	for (stClientData& Client : vClientsData) {
		TotalBalance += Client.AccountBalance;
	}

	return TotalBalance;
}

void ShowBalancesList(vector<stClientData>& vClientsData) {



	cout << "\t\t\t\Balances List (" << vClientsData.size() << ") Clients.\t\t\n\n";

	cout << "----------------------------------------------------------------------------------------\n";
	cout << "| " << setw(15) << left << "Account Number" << "| " << setw(25) << left << "Client Name" << "| " << setw(12) << left << "Balance" << endl;
	cout << "----------------------------------------------------------------------------------------\n";



	for (stClientData& Client : vClientsData) {

		cout << "| " << setw(15) << left << Client.AccountNumber << "| " <<
			setw(25) << left << Client.Name << "| " <<
			setw(12) << left << Client.AccountBalance << endl;
	}
	cout << "----------------------------------------------------------------------------------------\n\n";
	cout << "                                                            Total Balances = " << CalculateTotalBalance(vClientsData) << endl;



}

//=================================================================================

void PerformTransactionMenueOption(enTransactionChoice Option, vector<stClientData> vClientsData) {

	switch (Option) {

	case enTransactionChoice::eDeposit:
		system("cls");
		Deposit(vClientsData);
		BackToTransactionMenue(vClientsData);
		break;

	case enTransactionChoice::eWithdraw:
		system("cls");
		Withdraw(vClientsData);
		BackToTransactionMenue(vClientsData);
		break;

	case enTransactionChoice::eTotalBalance:
		system("cls");
		ShowBalancesList(vClientsData);
		BackToTransactionMenue(vClientsData);
		break;

	case enTransactionChoice::eExitTransactionMenu:
		system("cls");
		break;



	}

}

void TransationMenue(vector<stClientData>& vClientsData) {


	system("cls");

	cout << "==============================================================\n";
	cout << "                        Transaction Menue Screen\n";
	cout << "==============================================================\n\n";
	cout << left << "\t [1]  Deposit.\n";
	cout << left << "\t [2]  Withdraw.\n";
	cout << left << "\t [3]  Total Balance.\n";
	cout << left << "\t [4]  Exit.\n";
	cout << "==============================================================\n\n";
	PerformTransactionMenueOption(enTransactionChoice(ReadIntegerNumber("Choose what do you want to do ? [1 -- 4]")), vClientsData);

}

void BackToTransactionMenue(vector<stClientData> vClientsData) {

	cout << "\n\nClick on any button to go back to Transactions Menue ! ";
	system("pause>0");
	TransationMenue(vClientsData);
}


//=================================================================================




int main() {

	vector<stClientData> vClientsData = vAllClientsData(FileName);

	ShowMainMenue(vClientsData);

	return 0;
}