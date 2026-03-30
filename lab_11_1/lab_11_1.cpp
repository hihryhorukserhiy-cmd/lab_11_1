#include <iostream>
#include <fstream>
#include <ctime>
#include <Windows.h>

using namespace std;

void Create(const char* fName);
void Print(const char* fName);
void Process(const char* fName, const char* resName);
void PrintResults(const char* resName);

int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const char* fName = "data.dat";
    const char* resName = "result.dat";

    Create(fName);
    cout << "--- Початковий файл ---";
    Print(fName);

    Process(fName, resName);

    cout << "--- Результуючий файл ---";
    PrintResults(resName);

    return 0;
}

void Create(const char* fName) 
{
    srand((unsigned)time(NULL));
    ofstream f(fName, ios::binary);
    for (int i = 0; i < 15; i++) 
    {
        int x = rand() % 101 - 50;
        f.write((char*)&x, sizeof(int));
    }
    f.close();
}

void Print(const char* fName) 
{
    ifstream f(fName, ios::binary);
    int x;
    cout << "\nВміст \"" << fName << "\": ";
    while (f.read((char*)&x, sizeof(int))) 
    {
        cout << x << " ";
    }
    cout << "\n" << endl;
    f.close();
}

void Process(const char* fName, const char* resName) {
    ifstream f(fName, ios::binary);
    if (!f) return;

    int x, minVal, maxVal;
    bool first = true;

    while (f.read((char*)&x, sizeof(int))) 
    {
        if (first) 
        {
            minVal = maxVal = x;
            first = false;
        }
        else 
        {
            if (x < minVal) minVal = x;
            if (x > maxVal) maxVal = x;
        }
    }
    f.close();

    if (!first) 
    {
        ofstream res(resName, ios::binary);
        res.write((char*)&maxVal, sizeof(int)); 
        res.write((char*)&minVal, sizeof(int)); 
        res.close();
    }
}

void PrintResults(const char* resName) 
{
    ifstream f(resName, ios::binary);
    if (!f) 
    {
        cout << "Файл результа тів порожній або не знайдений." << endl;
        return;
    }

    int maxVal, minVal;
    if (f.read((char*)&maxVal, sizeof(int)) && f.read((char*)&minVal, sizeof(int))) 
    {
        cout << "\nМаксимальне значення: " << maxVal;
        cout << "\nМінімальне значення: " << minVal << endl;
    }
    f.close();
}