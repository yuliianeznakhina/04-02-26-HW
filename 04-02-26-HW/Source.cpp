#include<iostream>
#include<thread>
#include<mutex>
#include<Windows.h>
#include<fstream>
#include<string>
using namespace std;

mutex m;

void Write()
{
    m.lock();
    ofstream file("Log.txt", ios::app);
    for (int i = 0; i < 10; i++)
    {
        file << "Hello world\n";
    }
    file.close();
    m.unlock();
}
void Read()
{
    m.lock();
    ifstream file("Log.txt");
    string buff;
    while (!file.eof())
    {
        getline(file, buff);
        cout << buff << " ";
    }
    file.close();
    m.unlock();
}

int main()
{
    thread t1(Write);
    Sleep(500);
    thread t2(Read);

    t1.join();
    t2.join();

    cout << "End main\n";
}