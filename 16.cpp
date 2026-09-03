1.
#include <iostream>
using namespace std;

int main()
{
    string name;
    int age, experience;
    setlocale(LC_ALL, "RUS");

    cout << "Введите имя: ";
    cin >> name;

    cout << "Введите возвраст: ";
    cin >> age;

    cout << "Введите стаж: ";
    cin >> experience;

    if (age < 18)
        cout << name << ", Доступ запрещен";
    else if (experience < 3)
        cout << name << ", Доступ разрешен, Тариф повышен.";
    else 
        cout << name << ", Доступ разрешен, Тариф стандыртный.";

    return 0;
}

2.
#include <iostream>
using namespace std;

int main()
{
    double a, b;
    char operation;

    cout << "Enter first number: ";
    cin >> a;

    cout << "Enter second number: ";
    cin >> b;

    cout << "Enter opetarion (+, -, *, /): ";
    cin >> operation;

    switch (operation) {
        case '+':
            cout << "Result: " << a + b << endl;
            break;

        case '-':
            cout << "Result: " << a - b << endl;
            break;

        case '*':
            cout << "Result: " << a * b << endl;
            break;

        case '/':
            if (b == 0) {
                cout << "Error: delenie na 0" << endl;
            }
            else {
                cout << "Result: " << a / b << endl;
            }
            break;

        default:
            cout << "Error: neverni simvol operation" << endl;
    }

    return 0;
}


3.
#include <iostream>
using namespace std;

int main()
{
    // Первое мини-задание
    int sum = 0;

    for (int i = 1; i <= 100; i++) {
        if (i % 2 != 0) {
            sum += i;
        }
    }

    cout << "Summ odd numbre 1 - 100: " << sum << endl;

    // Второе мини-задание
    int number; 
    int count = 0;

    cout << "Enter number (0 for end): " << endl;

    while (true) {
        cin >> number;

        if (number == 0) {
            break;
        }

        count++;
    }

    cout << "Bcego enter number: " << count << endl;

    return 0;
}


4.
#include <iostream>
using namespace std;

int main()
{
    int arr[10] = { 12, 35 , 7, 23 ,50 ,18 ,31 ,9 ,42 ,15 };

    int max = arr[0];
    int index = 0;

    for (int i = 1; i < 10; i++) {
        if (arr[i] > max) {
            max = arr[i];
            index = i;
        }
    }

    cout << max << endl;
    cout << index << endl;

    return 0;
}


5.
#include <iostream>
using namespace std;

int main()
{
    int a = 5;
    int b = 10;

    int* p1 = &a;
    int* p2 = &b;

    int temp = *p1;
    *p1 = *p2;
    *p2 = temp;

    cout << a << " " << b << endl;

    return 0;
}


6.
#include <iostream>
using namespace std;

bool isPrime(int n) {
    if (n < 2)
        return false;

    for (int i = 2; i < n; i++) {
        if (n % i == 0)
            return false;
    }

    return true;
}

int main() {
    int n; 

    cin >> n;

    if (isPrime(n))
        cout << "4uclo prostoe";
    else
        cout << "4uclo coctavnoe";

    return 0;
}
