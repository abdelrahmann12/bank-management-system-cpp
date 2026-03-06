
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Client {
    string AccountNumber;
    string pinCode;
    string Name;
    string Phone;
    string AccountBalance;
};

vector <string> splitString(string s , string drim =" ") {
    vector <string> vString;
    string word;
    int pos = 0;
    while ((pos = s.find(drim)) != std::string::npos) {
       word = s.substr(0, pos);
       if (word != " ") {
       vString.push_back(word);
       }
       s.erase(0, pos + drim.length());
    }
    if (s != " ") {
        vString.push_back(s);
    }
    return vString;
}

Client ReadNewClient() {
    Client client;
    cout << "enter your account number" << endl;
    cin >> client.AccountNumber;
    cout << "enter your PinCode" << endl;
    cin >> client.pinCode;
    cout << "enter your name" << endl;
    cin >> client.Name;
    cout << "enter your phone" << endl;
    cin >> client.Phone;
    cout << "enter your account balance" << endl;
    cin >> client.AccountBalance;

    return client;
}

string ReadAccountNumber() {
    string AccNumber;
    cout << "please enter  Account Number" << endl;
    cin >> AccNumber;
    return AccNumber;
}

string ConvertRecordToLine(Client client, string Seperator =
    "#//#")
{
    string stClientRecord = "";
    stClientRecord += client.AccountNumber + Seperator;
    stClientRecord += client.pinCode + Seperator;
    stClientRecord += client.Name + Seperator;
    stClientRecord += client.Phone + Seperator;
    stClientRecord += (client.AccountBalance);
    return stClientRecord;
}

void AddDataLineToFile(string fileName, string clientLine) {
    fstream file;
    file.open(fileName , ios::out | ios::app); //write mode 

    if (file.is_open()) {
        file << clientLine << endl;
        file.close();
    }

}



Client ConvertLineIntoRecord(string line, string Separator = "#//#") {
    Client client;
    vector <string> VClientData;

    VClientData = splitString(line, Separator);
    client.AccountNumber = VClientData[0];
    client.pinCode = VClientData[1];
    client.Name = VClientData[2];
    client.Phone = VClientData[3];
    client.AccountBalance = VClientData[4];

    return client;

}

vector <Client> LoadDataFromFile(string FileName) {
    vector <Client> vClient;
    fstream myFile;
    myFile.open(FileName, ios::in); //read mode 

    if (myFile.is_open()) {
        string line;
        Client client;
        while (getline(myFile, line)) {
          client = ConvertLineIntoRecord(line);
          vClient.push_back(client);
        }

        myFile.close();
    }
    return vClient;
}


void PrintAllClients(vector <Client> vClients) {
    cout << setw(40) << "Client List " << vClients.size()<< " Client(s)." << endl;
    cout << "----------------------------------------------------------------------------------------------" << endl;
    cout << "| " << "Account Number" << " | " << "PinCode" << "  | " << "Client Name" << setw(25) << "| " << "Phone " << setw(6) << "| Balance" << endl;
    cout << "----------------------------------------------------------------------------------------------" << endl;
    for (Client client : vClients) {
        cout << "| " <<setw(15)<<left << client.AccountNumber 
            << " | "<<setw(10)<<left << client.pinCode 
            << "  | "<<setw(10)<<left << client.Name << setw(25) 
            << "| " << client.Phone << setw(6) 
            << "| " << client.AccountBalance<< endl;
    }
}


bool findClientByAccountNumber(string AccountNumber , Client &client) {
    vector <Client> vClient;
    vClient = LoadDataFromFile("clientsData.txt");
    for (Client c : vClient) {
        if (c.AccountNumber == AccountNumber) {
            client = c ;
            return true;
        }
    }
    cout << "Client with AccountNumber " << AccountNumber << " Not Found" << endl;
    return false;
};



void StartProject(vector<Client> vClients) {
    int number;
    cout << "---------------------------------------" << endl;
    cout << setw(25) << "Menu Screen" << endl;
    cout << "---------------------------------------" << endl;
    cout << setw(8) << "[1]" << "Show Clients Data" << endl; 
    cout << setw(8) << "[2]" << "Add  New Client" << endl;

    cin >> number;
    switch (number) {

    case 1:
        PrintAllClients(vClients);
        break;

    case 2:
        ReadNewClient();
        break;

    case 3:
        
        break;

    /*default:*/
        
    }

}



void PrintClient(Client client) {
    cout << "Account number is " << client.AccountNumber<<endl;
    cout << "PinCode is " << client.pinCode<<endl;
    cout << "Name is " << client.Name<<endl;
    cout << "phone " << client.Phone<<endl;
    cout << "account balance " << client.AccountBalance<<endl;
}

int main()
{
    Client client;
    vector<Client> vClients;
    vClients = LoadDataFromFile("clientsData.txt");

    PrintAllClients(vClients);
    if (findClientByAccountNumber("11222", client)) {
        PrintClient(client);
    }
 
    
}

