#include<iostream>
#include<chrono>
#include<thread>
#include<mutex>
#include<windows.h>

std::mutex m;

class consol_parameter
{
public:
    static void SetColor(int text, int background)
    {
        SetConsoleTextAttribute(hStdOut, (WORD)((background << 4) | text));
    }
    static void SetPosition(int x, int y)
    {
        COORD point;
        point.X = x;
        point.Y = y;
        SetConsoleCursorPosition(hStdOut, point);
    }
private:
    static HANDLE hStdOut;
};
HANDLE consol_parameter::hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);


void test(int k)
{
    int counter = 0;
    auto start = std::chrono::steady_clock::now();

    while (counter < 100)
    {
        std::unique_lock<std::mutex> lk(m);

        std::this_thread::sleep_for(std::chrono::milliseconds(std::rand()% 200));
        counter = counter + 5;

        consol_parameter::SetPosition((counter/5)+5,k+1);
        std::cout << k;

        if (counter == 100) {
            auto end = std::chrono::steady_clock::now();
            std::chrono::duration<double> elapsed_seconds = end - start;

            std::cout << "    " << elapsed_seconds.count() << "s";
        }
    }
}


int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n = 6;
    std::thread* t{ new std::thread[n] };

    std::cout << "N     progress                time" << std::endl;

    for (int m = 0; m < n; m++)  //номер потока для запуска
    {
        std::cout << m << std::endl;
        t[m] = std::thread(test,m);
    }

    for (int m=0; m<n; m++)
    {
        t[m].join();
    }
    consol_parameter::SetPosition(2,n+1);

    return 0;


}

