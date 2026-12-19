#include "../include/CategoryManager.h"
#include "../include/TransactionManager.h"
#include "../include/utils.h"

void Category::saveBinary(ofstream& Out) const { 
    BinaryIO::write(Out, id); 
    BinaryIO::write(Out, name); 
    BinaryIO::write(Out, type); 
    BinaryIO::write(Out, amount); 
}

bool Category::loadBinary(ifstream& In){ 
    return (BinaryIO::read(In, id) && BinaryIO::read(In, name) && BinaryIO::read(In, type) && BinaryIO::read(In, amount));
}

bool CategoryManager::loadCategory(){ 
    ifstream In(filePath, ios::binary); 
    if (!In) return false; 
    return (BinaryIO::read(In, nextID) && BinaryIO::read(In, INCcategories) && BinaryIO::read(In, EXPcategories)&&BinaryIO::read(In,isFirstTime)); 
}

bool CategoryManager::saveCategory(){
    ofstream Out(filePath, ios::binary); 
    if (!Out) return false; 
    BinaryIO::write(Out, nextID); 
    BinaryIO::write(Out, INCcategories); 
    BinaryIO::write(Out, EXPcategories); // read will be bool type 
    BinaryIO::write(Out,isFirstTime);
    return true; 
}

CategoryManager::CategoryManager() { // load data to WalletManager each call (run app)
    loadCategory(); // auto having CategoryManager
    if (isFirstTime){
        isFirstTime=false;
        addCategory("Food & Drink", 0);
        addCategory("Housing", 0);
        addCategory("Transportation", 0);
        addCategory("Healthcare", 0);
        addCategory("Lifestyle & Entertainment", 0);
        addCategory("Salary Wage", 1);
        addCategory("Passive Income", 1);
        addCategory("Part-time Job", 1);
    }
}

CategoryManager::~CategoryManager(){
    saveCategory();
}

string CategoryManager::generateID(int type) {
    string prefix = (type == 0) ?  "EXP" : "INC" ;   // giả sử 0 = thu, 1 = chi
    string num = to_string(nextID++);              // lấy số hiện tại rồi tăng lên
    while (num.length() < 3) num = "0" + num;      // đệm số 0: 1 -> "001"
    return prefix + num;                           // vd: "EXP003"
}

string CategoryManager::getNamebyID(const string& id, int type){
    if (type != 0 && type != 1) return "";
    const auto& list = (type == 1) ? INCcategories : EXPcategories;
    for (int i = 0; i < list.size(); ++i){
        if (id == list[i].id) return list[i].name;
    }
    return "";
}

bool CategoryManager::isDuplicateID(const string& id, int type) {
    auto& list = (type == 0) ? EXPcategories : INCcategories;
    for (int i = 0; i < list.size(); i++){
        if (list[i].id == id) return true;
    }
    return false;
}

int CategoryManager::findIndex(const string& id, int type) {
    auto& list = (type == 0) ? EXPcategories : INCcategories;
    for (int i = 0; i < list.size(); i++) {
            if (list[i].id == id) {
                return i;
            }
        }
    return -1;
}

bool CategoryManager::addCategory(const string& name, const int type) {
    if (name.empty() || isDuplicateName(name, type)) return false;
    string id = generateID(type);
    auto& list = (type == 0) ? EXPcategories : INCcategories;
    if (isDuplicateID(id, type)) return false;
    list.push_back(Category(id, name, type));
    saveCategory();
    return true;
}

long long CategoryManager::getCategoryBalance(const string &category_id, const int type){
    int index = findIndex(category_id, type);
    auto& list = (type == 0) ? EXPcategories : INCcategories;
    if (index == -1) return -1;
    else {
        return list[index].amount;
    }
}

int CategoryManager::deleteCategory(const string& id, const int type, bool force) {
    int index = findIndex(id, type); // luôn tìm ra được 

    auto& list = (type == 0) ? EXPcategories : INCcategories;
    int remain_recurring{0}; 
    if (!force){
        for (int i = 0; i < TM.RecurringData.size(); ++i){ 
            if (id == TM.RecurringData[i].category_id) ++remain_recurring; 
        }
        if (remain_recurring != 0) return remain_recurring;
    } 
    list.removeAt(index); 
    TM.cleanRecurring(); 
    saveCategory(); 
    return remain_recurring;
} // return 0 if deleted successfully

    // Edit a category name
bool CategoryManager::renameCategory(const string& id, const string& newName, const int type){
    int index = findIndex(id, type);
    if (index == -1) return false;
    auto& list = (type == 0) ? EXPcategories : INCcategories;
    list[index].name = newName;
    saveCategory(); 
    return true;
}

    // Nguoi dung nhap Nam hoac id (nay private ma nhi), nay co gi sua sau
bool CategoryManager::updateCategory(const string& id, const long long amount, const int type){
    if (findIndex(id, type) == -1){
        return false;
    }
    int Index = findIndex(id, type);
    auto& list = (type == 0) ? EXPcategories : INCcategories;
    list[Index].amount = amount;
    saveCategory(); 
    return true;

}

bool CategoryManager::getAllCategories(DynamicArray<Category>& categories_public, const int type) {
    categories_public.clear();

    auto& list = (type == 0) ? EXPcategories : INCcategories;
    for (int i = 0; i < list.size(); i++) {
        if (list[i].type == type) {
            categories_public.push_back(list[i]);
        }
    }
    return true;
}
bool CategoryManager::isDuplicateName(const string& name, int type) {
    if (type == 0) {
        for (int i = 0; i < EXPcategories.size(); i++)
            if (EXPcategories[i].name == name) return true;
    } else {
        for (int i = 0; i < INCcategories.size(); i++)
            if (INCcategories[i].name == name) return true;
    }
    return false;
}