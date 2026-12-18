//Hoang Ngoc Thien
#pragma once
#include <string>
#include "utils.h" 
#include <iostream>
#include "BinaryIO.h"
using namespace std; 

class Wallet {
public:
    string name; 
    long long balance = 0.0; 
    string id;
    void saveBinary(ofstream& Out) const; // having const because BinaryIO::write need const val 
    bool loadBinary(ifstream& In); // with class and struct
};
class WalletManager { 
private:
    int nextID{1}; 
    DynamicArray<Wallet> WalletData;
    string filePath = "data/Wallet.bin";
    bool isFirstTime=true;
    bool loadWallets();
    bool saveWallets();
public:
    WalletManager();

    ~WalletManager(); 

    // Add a new wallet
    bool addWallet(const string& name);

    // Delete a wallet
    // return -1 if balance>0
    // return 0 if success
    // return POSITIVE number of recurring transaction attached to the wallet
    int deleteWallet(const string& id, bool force = false);

    // Edit a wallet name
    bool renameWallet(const string& id, const string& newName);

    // Update balance by amount
    bool updateBalance(const string& wallet_id, const long long amount);
    long long getBalance(const string& wallet_id); //-1 if wallet_id doesn't exist
    bool getNameById(const string& wallet_id, string& name);
    // Query all wallets
    bool getAllWallet(DynamicArray<Wallet>& wallets);
};
inline WalletManager WM;