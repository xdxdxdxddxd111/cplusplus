Friend это ключевое слово , открывающее стороннему коду доступ к закрытым членам класса.
Дружественная функция это внешняя функция, наделенная правом напрямую обращаться к приватным данным объекта
Дружественный класс — это класс, все методы которого могут свободно читать и изменять скрытые поля другого класса.
Доступ к private-полям — это санкционированный обход инкапсуляции для прямого управления защищенными данными объекта.
Преимущества = Удобство, Эффективность, Читаемость | Недостатки = Нарушение инкапсуляции, Сложность поддержки, Повышение связанности
--------------------------------------------------------------------------------------------------------------------------------------

Назначение паттерна - это паттерн проектирования, который позволяет создавать сложные объекты пошагово.
Пошаговое создание — конструирование объекта через последовательный вызов отдельных методов сборщика вместо одного большого конструктора.
Director — управляющий класс, который задает точный порядок вызова шагов сборки для получения конкретной конфигурации.
Builder — абстрактный интерфейс, который декларирует все возможные этапы и шаги для создания сложного продукта.
ConcreteBuilder — конкретная реализация builder`a, выполняющая фактическую сборку деталей и возвращающая клиенту готовый продукт.
Преимущества паттерна — контролируемая сборка объекта по этапам, избавление от перегруженных конструкторов. избежание сложного кода 
Примеры применения - пошаговое конфигурирование игровых персонажей, создание сложных документов в разные форматы
--------------------------------------------------------------------------------------------------------------------------------------
1. Дружественные функции 
#include <iostream>

class Rectangle {
private:
    double width;
    double height;

public:
    Rectangle(double w, double h) : width(w), height(h) {}

    friend double calculateArea(Rectangle rect);
};

double calculateArea(Rectangle rect) {
    return rect.width * rect.height;
}

int main() {
    setlocale(LC_ALL, "Rus");
    Rectangle myRectangle(5, 4);

    std::cout << "Площадь примоугольника: " << calculateArea(myRectangle) << std::endl;

    return 0;
}
--------------------------------------------------------------------------------------------------------------------------------------
2. Паттерн Bridge
  
#include <iostream>

class Device {
public:
    virtual void run() = 0;
};

class TVDevice : public Device {
public:
    void run() override { std::cout << "TV Device" << std::endl; }
};

class MonitorDevice : public Device {
public:
    void run() override { std::cout << "Monitor Device" << std::endl; }
};

class Player {
protected:
    Device* device;
public:
    Player(Device* dev) : device(dev) {}
    virtual void play() = 0;
};

class VideoPlayer : public Player {
public:
    VideoPlayer(Device* dev) : Player(dev) {}
    void play() override { device->run(); }
};

class SmartPlayer : public Player {
public:
    SmartPlayer(Device* dev) : Player(dev) {}
    void play() override { device->run(); }
};

int main() {
    TVDevice tv;
    MonitorDevice monitor;

    VideoPlayer player1(&tv);
    player1.play();

    SmartPlayer player2(&monitor);
    player2.play();

    return 0;
}
--------------------------------------------------------------------------------------------------------------------------------------
3 Паттерн Flyweight 

#include <iostream>
#include <string>
#include <map>

class CarType {
private:
    std::string brand;
    std::string model;
public:
    CarType(std::string b, std::string m) : brand(b), model(m) {}
    
    void print() { 
        std::cout << brand << " " << model; 
    }
};

class CarFactory {
private:
    std::map<std::string, CarType*> types;
public:
    CarType* getCarType(std::string brand, std::string model) {
        std::string key = brand + "_" + model;
        if (types.find(key) == types.end()) {
            types[key] = new CarType(brand, model);
        }
        return types[key];
    }
    
    ~CarFactory() {
        for (auto pair : types) delete pair.second;
    }
};

class Car {
private:
    std::string plates;
    CarType* type;
public:
    Car(std::string p, CarType* t) : plates(p), type(t) {}
    
    void show() {
        type->print();
        std::cout << " [" << plates << "]" << std::endl;
    }
};

int main() {
    CarFactory factory;

    Car car1("A111AA", factory.getCarType("Toyota", "Carrola"));
    Car car2("B222BB", factory.getCarType("Toyota", "Camry")); 

    car1.show();
    car2.show();

    return 0;
}
