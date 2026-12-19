#include<iostream>
#include<vector>
#include<fstream>
#include<string>
#include<iomanip>


using namespace std;
struct strClientsData
{
	string AcountNumber;
	string PinCode;
	string ClientName;
	string PhoneNumber;
	double CountBalance = 0;
	bool MarkForDelet = false;
};

const string FileName = "ClientsFiel.txt";

enum enMainMenueOperation { ShowClientList = 1, AddNewClient = 2, DeletClient = 3, UpdateClientInto = 4, FindClient = 5, Transactions = 6 , Exit=7};
enum enTranscations{Deposit=1 , WithDraw=2 , TotalBalance=3 , MainMenue=4};

void TheTittle(string Message)
{
	cout << "\n-------------------------------------\n";
	cout << "\t" << Message << "\t\t ";
	cout << "\n-------------------------------------\n";
	cout << endl;
}

void ShowMainMenue();
void TransCationsMenueOperations();



vector<string>SplitString__vec(string S1, string Delim)
{
	vector<string> Dection;
	string word;
	short pon = 0;
	while ((pon = S1.find(Delim)) != std::string::npos)
	{
		word = S1.substr(0, pon);

		if (word != "")
		{
			Dection.push_back(word);
		}

		S1.erase(0, pon + Delim.length());

	}

	if (S1 != "")
	{
		Dection.push_back(S1);
	}

	return Dection;

}

strClientsData ConvertLineToRecord(string S1, string Dilem = "#//#")
{
	strClientsData sClient;


	vector<string> VClientData;
	VClientData = SplitString__vec(S1, Dilem);

	sClient.AcountNumber = VClientData[0];
	sClient.PinCode = VClientData[1];
	sClient.ClientName = VClientData[2];
	sClient.PhoneNumber = VClientData[3];
	sClient.CountBalance = stod(VClientData[4]);         // stod  this for Change to double 

	return sClient;


}

string ConvertRecordToLine(strClientsData CLientData, string Dilem = "#//#")
{
	string stClientRecord = "";

	stClientRecord += CLientData.AcountNumber + Dilem;
	stClientRecord += CLientData.PinCode + Dilem;
	stClientRecord += CLientData.ClientName + Dilem;
	stClientRecord += CLientData.PhoneNumber + Dilem;
	stClientRecord += to_string(CLientData.CountBalance);

	return stClientRecord;
}

bool ClientExistsByAcountNumber(string FileName, string AcountNumber)
{
	vector<strClientsData> VClient;

	fstream MyFile;
	MyFile.open(FileName, ios::in);

	if (MyFile.is_open())
	{
		string line;
		strClientsData clien;

		while (getline(MyFile, line))
		{
			clien = ConvertLineToRecord(line);
			if (clien.AcountNumber == AcountNumber)
			{
				MyFile.close();
				return true;

			}
			VClient.push_back(clien);

		}
		MyFile.close();

	}
	return false;
}

strClientsData ReadNewClient()
{
	strClientsData clientData;
	cout << "\nEnter Acount Number:";
	getline(cin >> ws, clientData.AcountNumber);

	while (ClientExistsByAcountNumber(FileName, clientData.AcountNumber))
	{
		cout << "\n Clien With [" << clientData.AcountNumber << "] already exsists, enter Another AcountNumber:";
		getline(cin >> ws, clientData.AcountNumber);
	}
	 

	cout << "\nEnter PinCode?\n";
	getline(cin, clientData.PinCode);


	cout << "\nEnter Client Name?\n";
	getline(cin, clientData.ClientName);



	cout << "\nEnter Phone Number?\n";
	getline(cin, clientData.PhoneNumber);


	cout << "\nEnter CountBalance?\n";
	cin >> clientData.CountBalance;

	return clientData;
}

void SaveClientToFile(string FileName, string TosaveIN)
{
	fstream ClienFile;
	ClienFile.open(FileName, ios::app);

	if (ClienFile.is_open())
	{
		ClienFile << TosaveIN << endl;
		ClienFile.close();
	}


}

string ReadClientAcountNumber()
{
	string s1;
	cout << "Pleas Enter Acount Number:";
	getline(cin>>ws, s1);
	return s1;
}

bool FoundClientByAcountNumber(string s1, vector<strClientsData> VClients)
{


	for (strClientsData& CL : VClients)
	{
		if (CL.AcountNumber == s1)
		{
			return true;
		}
	}
	return false;
}
bool FoundClientByAcountNumber(string s1, vector<strClientsData> VClients, strClientsData& client)
{


	for (strClientsData& CL : VClients)
	{
		if (CL.AcountNumber == s1)
		{
			client = CL;
			return true;
		}
	}
	return false;
}


vector<strClientsData> LaodClientsFromFile(string FileName)
{
	vector<strClientsData> VClients;

	fstream ClienFile;
	ClienFile.open(FileName, ios::in);

	if (ClienFile.is_open())
	{
		string line;
		strClientsData Clien;

		while (getline(ClienFile, line))
		{
			Clien = ConvertLineToRecord(line);
			VClients.push_back(Clien);

		}
		ClienFile.close();
	}
	return VClients;
}


void AddClientDataTofile(string fileName, string line)
{
	fstream MyFile;
	MyFile.open(fileName, ios::app);

	if (MyFile.is_open())
	{
		MyFile << line << endl;
		MyFile.close();
	}
}
void AddNewCLient()
{
	strClientsData Client;

	Client = ReadNewClient();
	AddClientDataTofile(FileName, ConvertRecordToLine(Client));

}
void AddClients()
{
	char AddMore = 'N';
	do
	{
		cout << "   Adding Client:\n";
		AddNewCLient();
		cout << "\n Do you want to Add More?? Y/N: ";
		cin >> AddMore;

	} while (toupper(AddMore) == 'Y');
}
void ShowAddClients()
{
	TheTittle("ِAdding New Client");
	AddClients();

}


void PrintClientData(strClientsData ClientData)
{
	cout << "| " << left << setw(15) << ClientData.AcountNumber;
	cout << "| " << left << setw(10) << ClientData.PinCode;
	cout << "| " << left << setw(40) << ClientData.ClientName;
	cout << "| " << left << setw(12) << ClientData.PhoneNumber;
	cout << "| " << left << setw(12) << ClientData.CountBalance;
}
void PrinAllClientsData(vector<strClientsData> VClientsData)
{


	cout << "\n\t\t\t\t\t" << "Client list(" << VClientsData.size() << ") Client(s)";
	cout << "\n________________________________________________________";
	cout << "________________________________________\n" << endl;

	cout << "| " << left << setw(15) << "Acount Number";
	cout << "| " << left << setw(10) << "Pin Code";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Phone";
	cout << "| " << left << setw(12) << "Balance";

	cout << "\n________________________________________________________";
	cout << "________________________________________\n";



	for (strClientsData& Client : VClientsData)
	{
		PrintClientData(Client);
		cout << endl;

	}
	cout << "\n________________________________________________________";
	cout << "________________________________________\n";

}
void ShowALlCLientsScreen()
{
	vector<strClientsData>VCLients;
	VCLients = LaodClientsFromFile(FileName);
	PrinAllClientsData(VCLients);
}

void PrintCLientCard(strClientsData ClientDaaa)
{
	cout << "Acount Number :" << ClientDaaa.AcountNumber << endl;
	cout << "Pin Code      :" << ClientDaaa.PinCode << endl;
	cout << "Client Name   :" << ClientDaaa.ClientName << endl;
	cout << "Phone         :" << ClientDaaa.PhoneNumber << endl;
	cout << "Account Balance :" << ClientDaaa.CountBalance << endl;
}


bool MarkTheClientForDeletByAcounyNumber(string AccountNumber, vector<strClientsData>& VClients)
{
	for (strClientsData& Cl : VClients)
	{
		if (Cl.AcountNumber == AccountNumber)
		{
			Cl.MarkForDelet = true;
			return true;

		}
	}
	return false;

}
vector<strClientsData> SaveClientDataToFile(string FileName, vector<strClientsData>& VClients)
{
	fstream ClientFile;
	ClientFile.open(FileName, ios::out);

	string DataLine;

	if (ClientFile.is_open())
	{

		for (strClientsData& Cl : VClients)
		{
			if (Cl.MarkForDelet == false)
			{
				DataLine = ConvertRecordToLine(Cl);
				ClientFile << DataLine << endl;
			}
		}

		ClientFile.close();
	}
	return VClients;


}

bool DeletedClientDataByAcountNumber(vector<strClientsData>& VClient, string AcountNumber)
{
	strClientsData Client;
	char Answer = 'N';

	if (FoundClientByAcountNumber(AcountNumber, VClient, Client))
	{
		PrintCLientCard(Client);

		cout << "\n Are You sure You Want to delet This Client??  Y/N";
		cin >> Answer;
		if (Answer == 'Y' || Answer == 'y')
		{
			MarkTheClientForDeletByAcounyNumber(AcountNumber, VClient);
			SaveClientDataToFile(FileName, VClient);

			VClient = LaodClientsFromFile(FileName);

			cout << "\n Client Delelted Seccessfully . \n";
			return true;
		}
	}

	else
	{
		cout << "\n The Client is Not found!\n";
		return false;
		
	}

}
void ShowDeleteClientScreen()
{

	TheTittle("Delete Client Screen ");

	vector<strClientsData> VClients = LaodClientsFromFile(FileName);
	string AcountNumber = ReadClientAcountNumber();

	DeletedClientDataByAcountNumber(VClients, AcountNumber);
}


strClientsData ChangeClientData(string AcountNumber)
{
	strClientsData Client;
	Client.AcountNumber = AcountNumber;


	cout << "\nEnter PinCode?\n";
	getline(cin>>ws, Client.PinCode);


	cout << "\nEnter Client Name?\n";
	getline(cin, Client.ClientName);



	cout << "\nEnter Phone Number?\n";
	getline(cin, Client.PhoneNumber);


	cout << "\nEnter CountBalance?\n";
	cin >> Client.CountBalance;

	return Client;


}
bool UppdateClientDataByAccountNumber(vector<strClientsData>& VClient,string AcountNumber)
{
	strClientsData Client;
	char Answer = 'N';

	if (FoundClientByAcountNumber(AcountNumber, VClient, Client))
	{
		PrintCLientCard(Client);

		cout << "\n Are You sure You want Update The CLient Data?? Y/N";
		cin >> Answer;

		if (Answer == 'Y' || Answer == 'y')
		{
			for (strClientsData& Cl : VClient)
			{
				if (Cl.AcountNumber == AcountNumber)
				{
					Cl = ChangeClientData(AcountNumber);
					break;
				}

			}

			SaveClientDataToFile(FileName, VClient);
			cout << "\n Updated Client Successfully! .\n";
			return true;

		}
	}
	else
	{
		cout << "\nClient With [" << AcountNumber << "] Not Founded!.\n";
	}
	return false;
}
void ShowUpdateClientDataScreen()
{
	TheTittle("Update Client Info Screen ");

	vector<strClientsData> VClients;
	VClients = LaodClientsFromFile(FileName);
	string AcountNumber = ReadClientAcountNumber();

	UppdateClientDataByAccountNumber(VClients, AcountNumber);
}


bool FIndTheClientByAcountNumber(vector<strClientsData>& VClient,string AcountNumber)
{
	strClientsData Client;

	if (FoundClientByAcountNumber(AcountNumber, VClient, Client))
	{
		PrintCLientCard(Client);
		return true;
	}
	else
	{
		cout << "\n Client With[" << AcountNumber << "] Not Found!.\n";
		return false;
	}
}
void ShowFIndCLientDataByAcountNumber()
{

	TheTittle("Find Client Screen ");

	vector<strClientsData> VCLients;
	VCLients = LaodClientsFromFile(FileName);
	string AcountNumber = ReadClientAcountNumber();

	FIndTheClientByAcountNumber(VCLients,AcountNumber);
}






bool DopsitToclientBalance(double HowMuch, string AcountNumber, vector<strClientsData>& VClient)
{
	char Answer = 'N';
	cout << "\n Are You Sure You want to Perform this Transcation? Y/N: ";
	cin >> Answer;


	if (Answer == 'Y' || Answer == 'y')
	{
		for (strClientsData& Clien : VClient)
		{
			if (Clien.AcountNumber == AcountNumber)
			{
				Clien.CountBalance += HowMuch;

				SaveClientDataToFile(FileName, VClient);
				cout << "\n Done Successfully , New Balance = " << Clien.CountBalance << endl;
				return true;
			}
		}
	}
	return false;
}
void ShowDopsit()
{
	cout << "\n-----------------------------\n";
	cout << "\tDeposit Screen ";
	cout << "\n-----------------------------\n";

	strClientsData Client;
	vector<strClientsData> VClient;
	VClient = LaodClientsFromFile(FileName);
	string AcountNumber = ReadClientAcountNumber();
	while (!FoundClientByAcountNumber(AcountNumber, VClient, Client))
	{
		cout << "\n Acount Number Not Found, Enter another Count Number: ";
		cin >> AcountNumber;
	}
	cout << "\nThe Follwoing is are the Client Details : \n";
	cout << "\n -----------------------------------------\n";
	PrintCLientCard(Client);
	cout << "\n -----------------------------------------\n\n";

	double Much;
	cout << "\n Enter How Much Do you want to Deposit? ";
	cin >> Much;

	DopsitToclientBalance(Much, AcountNumber, VClient);

}

void ShowWithDraw()
{
	cout << "\n----------------------------\n";
	cout << "\tWithdraw Screen ";
	cout << "\n----------------------------\n";

	strClientsData Client;
	vector<strClientsData> VClient;
	VClient = LaodClientsFromFile(FileName);
	string AcountNumber = ReadClientAcountNumber();
	while (!FoundClientByAcountNumber(AcountNumber, VClient, Client))
	{
		cout << "\n Acount Number Not Found, Enter another Count Number: ";
		cin >> AcountNumber;
	}
	cout << "\n -----------------------------------------\n";
	PrintCLientCard(Client);
	cout << "\n -----------------------------------------\n";

	double Much;
	cout << "\n Enter How Much Do you want to Deposit? ";
	cin >> Much;

	double balance;
	while (Much>Client.CountBalance)
	{
		cout << "\n Amount Exceets Balance,You Can't withdraw more than:" <<Client.CountBalance;
		cout << "\n please enter another amount: ";
		cin >> Much;
	}

	DopsitToclientBalance(Much * -1, AcountNumber, VClient);

}

void printTotalBalance(strClientsData ClientData)
{
	cout << "| " << left << setw(15) << ClientData.AcountNumber;
	cout << "| " << left << setw(40) << ClientData.ClientName;
	cout << "| " << left << setw(12) << ClientData.CountBalance;
}
void printTotalBalance(vector<strClientsData> VClientsData)
{


	cout << "\n\t\t\t\t\t" << "Client list(" << VClientsData.size() << ") Client(s)";
	cout << "\n---------------------------------------------------------";
	cout << "---------------------------------------\n";

	cout << "| " << left << setw(15) << "Acount Number";
	cout << "| " << left << setw(40) << "Client Name";
	cout << "| " << left << setw(12) << "Balance";

	cout << "\n---------------------------------------------------------";
	cout << "---------------------------------------\n";

	double TotalBalance = 0;

	if (VClientsData.size() == 0)
		cout << "\n \t\t\t No Client Availble In The System!...\n";
	
	else
	{

		for (strClientsData& Client : VClientsData)
		{
			printTotalBalance(Client);
			cout << endl;

			TotalBalance += Client.CountBalance;

		}
	}
	cout << "\n________________________________________________________";
	cout << "________________________________________\n\n";

	cout << "\t\t\t\t\t   Total Balance = " << TotalBalance << endl;

}
double TotalOfBalance(vector<strClientsData> VClientsData)
{
	double total = 0;
	for (strClientsData& clien : VClientsData)
	{
		total += clien.CountBalance;
	}
	return total;
}
void  ShowTotalBalance()
{
	vector<strClientsData> VClient;
	VClient = LaodClientsFromFile(FileName);
	printTotalBalance(VClient);
}



void GoBacktoTranscationsMenue()
{
	cout << "\n press any key to go back Transcations Menue!....";
	system("pause");
	TransCationsMenueOperations();

}


void TheTransactions(enTranscations Transactions)
{
	switch (Transactions)
	{
	case enTranscations::Deposit:
		system("cls");
		ShowDopsit();
		GoBacktoTranscationsMenue();
		break;

	case enTranscations::WithDraw:
		system("cls");
		ShowWithDraw();
		GoBacktoTranscationsMenue();
		break;

	case enTranscations::TotalBalance:
		system("cls");
		ShowTotalBalance();
		GoBacktoTranscationsMenue();
		break;

	case enTranscations::MainMenue:
		system("cls");
		ShowMainMenue();
	}
}


short ReadTransactionsMenueChoices()
{
	short Num;
	cout << "\n Choose What do you want to do? [1 to 4] ?";
	cin >> Num;

	return Num;
}
void TransCationsMenueOperations()
{
	system("cls");
	cout << "=============================================\n";
	cout << "	Transcations Menue Screen \n";
	cout << "=============================================\n";
	cout << "	[1] Deposit . \n";
	cout << "	[2] WithDraw . \n";
	cout << "	[3] Total Balance . \n";
	cout << "	[4] Main Menue . \n";
	cout << "=============================================\n";
	TheTransactions((enTranscations)ReadTransactionsMenueChoices());

}




void GoBackToMainMenue()
{
	cout << "\n Press Any Key to Go Back to Main Menue....";
	system("pause");
	ShowMainMenue();

}

short ReadUserMainMenueChoices()
{
	short Num;
	cout << "\n Choose What do you want to do? [1 to 7] ?";
	cin >> Num;

	return Num;
}
void MainMenueOperations(enMainMenueOperation MainMenue)
{

	switch (MainMenue)
	{
	case enMainMenueOperation::ShowClientList:
		system("cls");
		ShowALlCLientsScreen();
		GoBackToMainMenue();
		break;


	case enMainMenueOperation::AddNewClient:
		system("cls");
		ShowAddClients();
		GoBackToMainMenue();
		break;

	case enMainMenueOperation::DeletClient:
		system("cls");
		ShowDeleteClientScreen();
		GoBackToMainMenue();
		break;

	case enMainMenueOperation::UpdateClientInto:
		system("cls");
		ShowUpdateClientDataScreen();
		GoBackToMainMenue();
		break;


	case enMainMenueOperation::FindClient:
		system("cls");
		ShowFIndCLientDataByAcountNumber();
		GoBackToMainMenue();
		break;

	case enMainMenueOperation::Transactions:
		system("cls");
		TransCationsMenueOperations();
		break;



	case enMainMenueOperation::Exit:
		system("cls");
		TheTittle("Program Ends :-) ");
		break;

	}
}

void ShowMainMenue()
{
	system("cls");
	cout << "=============================================\n";
	cout << "		Main Menue Screen \n";
	cout << "=============================================\n";
	cout << "	[1] Show Client List . \n";
	cout << "	[2] Add New Client . \n";
	cout << "	[3] Delete Client . \n";
	cout << "	[4] Update Client Info . \n";
	cout << "	[5] Find Client . \n";
	cout << "	[6] Transactions . \n";
	cout << "	[7] EXit . \n";
	cout << "=============================================\n";

	MainMenueOperations((enMainMenueOperation)ReadUserMainMenueChoices());
}






int main()
{
	ShowMainMenue();


	//TheMainMenueScreen();
	//PrinALlClientsData(VClients);

	

	//AddClients();

	system("pause>0");
}