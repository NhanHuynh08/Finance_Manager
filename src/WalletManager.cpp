#include "../include/WalletManager.h" 
#include "../include/TransactionManager.h"

void Wallet::saveBinary(ofstream& Out) const { 
    BinaryIO::write(Out, name); 
    BinaryIO::write(Out, balance); 
    BinaryIO::write(Out, id); 
} 

bool Wallet::loadBinary(ifstream& In){ // auto go into Wallet
    return (BinaryIO::read(In, name) && BinaryIO::read(In, balance) && BinaryIO::read(In,id)); 
}

bool WalletManager::loadWallets(){  // picking information from data/Wallet.bin 
    // loading with parameter filePath, and DynamicArray<Wallet> WalletData
    ifstream Load(filePath, ios::binary); 
    if (!Load) return false; 
    return BinaryIO::read(Load, nextID) && BinaryIO::read(Load, WalletData) && BinaryIO::read(Load,isFirstTime); 
}

bool WalletManager::saveWallets(){ // saving information to data/Wallet.bon (we will truncate <overwrite>)
    // saving with parameter filePath, and DynamicArray<Wallet> WalletData
    ofstream Save(filePath, ios::binary); 
    if (!Save) return false; 
    BinaryIO::write(Save, nextID); 
    BinaryIO::write(Save, WalletData); 
    BinaryIO::write(Save,isFirstTime);
    return true;
}

WalletManager::WalletManager() { // load data to WalletManager each call (run app)
    loadWallets(); 
    if (isFirstTime){ 
        isFirstTime=false;
        addWallet("MB Bank",0);  // auto having this pointer 
        addWallet("Physical wallet",0);   
    }
}

string WalletManager::getNameByID(const string& id){ 
    for (int i = 0; i < WalletData.size(); ++i){
        if (id == WalletData[i].id) return WalletData[i].name;
    }
    return "";
}

WalletManager::~WalletManager(){ 
    saveWallets(); 
}


bool WalletManager::addWallet(const string& name,const long long& balance){ 
    if (name.empty() || balance < 0 || isDuplicateName(name)) return false;
    Wallet w; 
    w.name = name; 
    w.id = "WAL"; 
    string num = to_string(nextID++); 
    while (num.length() < 3){ 
        num = "0" + num; 
    }
    w.id += num; 
    w.balance = balance; 
    WalletData.push_back(w); 
    saveWallets(); 
    return true; 
}

// Delete a wallet
int WalletManager::deleteWallet(const string& id, bool force){ 
    int remain_recurring{0}; 
    int i = 0; 
    for (; i < WalletData.size(); i++){ 
        if (id == WalletData[i].id){ 
            if(WalletData[i].balance>0) return -1;
            if(!force){
                for (int j = 0; j < TM.RecurringData.size(); ++j){
                    if (id == TM.RecurringData[j].wallet_id) ++remain_recurring;
                }
                if(remain_recurring!=0) return remain_recurring;
                }
            break; 
        }
    }
    WalletData.removeAt(i); 
    TM.cleanRecurring(); 
    saveWallets(); 
    return remain_recurring; 
}

// this.renameWallet() --> having pointer --> using this->generateID() = generateID()
bool WalletManager::renameWallet(const string& id, const string& newName){ // add a WalletManager this having WalletData 
    if (newName.empty()){ 
        return false; 
    }
    for (int i = 0; i < WalletData.size(); i++){ 
        if (id == WalletData[i].id){ 
            WalletData[i].name = newName; 
            saveWallets(); 
            return true; 
        }
    }
    return false; 
}

bool WalletManager::updateBalance(const string& wallet_id, const long long amount){ 
    if (amount < 0){ 
        return false; 
    }
    for (int i = 0; i < WalletData.size(); i++){ 
        if (wallet_id == WalletData[i].id){ 
            // balance > 0; 
            WalletData[i].balance = amount; 
            saveWallets();
            return true; 
        }
    }
    return false; 
}

long long WalletManager::getBalance(const string& wallet_id) {
    long long balance{-1};
    for (int i = 0; i < WalletData.size(); i++){ 
        if (wallet_id == WalletData[i].id){ 
            // balance > 0; 
            balance = WalletData[i].balance;
            break;
        }
    }
    return balance;
}

// Query all wallets
bool WalletManager::getAllWallet(DynamicArray<Wallet>& wallets){ 
    wallets.clear(); 
    for (int i = 0; i < WalletData.size(); i++){ 
        wallets.push_back(WalletData[i]); 
    }
    return true;
}
bool WalletManager::isDuplicateName(const string& name) {
    for (int i = 0; i < WalletData.size(); i++)
        if (WalletData[i].name == name) return true;
    return false;
}