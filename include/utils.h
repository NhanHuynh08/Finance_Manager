#pragma once
#include <cassert>
#include <string>
#include <fstream>
#include <ctime> 
struct Date {  // all function in struct is inline 
private: 
    bool LeapYear() const;
    int getDay_of_Month() const;  
public:
    int day=1;
    int month=1;
    int year=1;
    // 1 meaning d1 > d2, -1 meaning d1 < d2, 0 meaning d1 = d2 
    void One_more_month(const int& max_day); 
    static int compared(const Date& d1, const Date& d2);

    static Date get_current_date();
    bool isValidDate() const;
    //Date(int d, int m, int y) : day(d), month(m), year(y) {}
    void displayDate();
    void saveBinary(std::ofstream& Out) const;

    bool loadBinary(std::ifstream& In);
}; 
//Tran Tra Khoi Nguyen

template <typename T>
class DynamicArray {
    private:
    T* data;
    int currentSize;
    int capacity;
    public:
    DynamicArray(int initCap=20){
        capacity=initCap;
        currentSize = 0;
        data= new T[capacity];
    }
    ~DynamicArray() {
        delete []data;
    }
    void push_back(const T &item){
        if(currentSize>=capacity) {
            capacity*=2;
            T *newData= new T[capacity];
            for (int i=0;i<currentSize;++i){
                newData[i] = data[i];
            }
            delete []data;
            data = newData;
        }
        data[currentSize++]=item;
    }
    T& operator[] (int index) {
        assert(index >= 0 && index < currentSize); 
        return data[index];
    }
    const T& operator [] (int index) const {
        assert(index >= 0 && index < currentSize); 
        return data[index];
    }
    int size() const{
        return currentSize;
    }
    void removeAt(int index){
        if (index<0 || index>=currentSize) return;
        for(int i=index;i<currentSize-1;++i){
            data[i] = data[i+1];
        }
        currentSize--;
    }
    void pop_back(){
        if(currentSize<1) return;
        data[currentSize-1]=T(); 
        currentSize--;
    }
    
    bool empty() const{
        return currentSize==0;
    }
    T* begin() { return data;}
    const T* begin() const { return data;}

    T* end() { return data+currentSize;}
    const T* end() const { return data+currentSize;}
    void sort(){
        for(int i = 0; i < currentSize - 1; ++i){
            for(int j = 0; j < currentSize - 1 - i; ++j){
                if(data[j + 1] < data[j]){
                    T temp = data[j];
                    data[j] = data[j + 1];
                    data[j + 1] = temp;
                }
            }
        }
    }
    void clear(){
        delete [] data;
        capacity=20;
        currentSize=0;
        data=new T[capacity];
    }
}; //Huynh Nghia Nhan
inline std::string normalize(const std::string& s) {
    std::string result;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == ' ') {
            if (!result.empty() && result.back() != ' ') result += ' ';
        } else {
            result += s[i];
        }
    }
    if (!result.empty() && result.back() == ' ') result.pop_back();
    return result;
}