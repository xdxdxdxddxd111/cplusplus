#include <iostream>
#include <string>

using namespace std;

class Item
{
private:
    string name;
    double price;

public:
    Item(string itemName, double itemPrice)
    {
        name = itemName;
        price = itemPrice;

        cout << "[Система] Создан товар: " << name << endl;
    }

    ~Item()
    {
        cout << "[Система] Память освобождена для: " << name << endl;
    }

    void printInfo() const
    {
        cout << "Товар: " << name << ", Цена: " << price << endl;
    }

    string getName() const
    {
        return name;
    }
};

class Warehouse
{
private:
    static const int SIZE = 5;
    Item* items[SIZE];
    int currentCount;

public:
    Warehouse()
    {
        currentCount = 0;

        for (int i = 0; i < SIZE; i++)
        {
            items[i] = nullptr;
        }
    }

    bool addItem(Item* newItem)
    {
        if (currentCount >= SIZE)
        {
            cout << "Ошибка: склад заполнен!" << endl;
            delete newItem;
            return false;
        }

        items[currentCount] = newItem;
        currentCount++;

        return true;
    }

    bool removeItemByName(string name)
    {
        for (int i = 0; i < currentCount; i++)
        {
            if (items[i]->getName() == name)
            {
                delete items[i];

                for (int j = i; j < currentCount - 1; j++)
                {
                    items[j] = items[j + 1];
                }

                items[currentCount - 1] = nullptr;
                currentCount--;

                return true;
            }
        }

        return false;
    }

    ~Warehouse()
    {
        for (int i = 0; i < currentCount; i++)
        {
            delete items[i];
        }
    }
};

int main()
{
    Warehouse warehouse;

    Item* item1 = new Item("Ноутбук", 50000);
    Item* item2 = new Item("Телефон", 30000);
    Item* item3 = new Item("Наушники", 5000);

    warehouse.addItem(item1);
    warehouse.addItem(item2);
    warehouse.addItem(item3);

    item1->printInfo();
    item2->printInfo();
    item3->printInfo();

    warehouse.removeItemByName("Телефон");

    return 0;
}
