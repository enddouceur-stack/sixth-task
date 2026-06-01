#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>

namespace com {
namespace lab111 {
namespace labwork3 {

//  Абстрактний базовий клас GraphicObject

class GraphicObject {
public:
    virtual ~GraphicObject() {}

    /// @return координата X лівого верхнього кута об'єкта
    virtual int getX() const = 0;
    /// @return координата Y лівого верхнього кута об'єкта
    virtual int getY() const = 0;
    /// @return ширина об'єкта
    virtual int getWidth() const = 0;
    /// @return висота об'єкта
    virtual int getHeight() const = 0;

  //Бізнес-метод відображення атрибутів розміщення. Виводить у консоль назву методу та всі значущі параметри.

    virtual void displayAttributes() const = 0;
};

//  Листи (прості графічні примітиви)

class Rectangle : public GraphicObject {
    int x, y, w, h;
public:
    Rectangle(int x, int y, int width, int height) : x(x), y(y), w(width), h(height) {}
    int getX() const override { return x; }
    int getY() const override { return y; }
    int getWidth() const override { return w; }
    int getHeight() const override { return h; }
    void displayAttributes() const override {
        std::cout << "Метод displayAttributes [Rectangle] з параметрами x=" << x
                  << " y=" << y << " width=" << w << " height=" << h << ";" << std::endl;
    }
};

//Коло (Leaf).

class Circle : public GraphicObject {
    int x, y, w, h;  // w = h = діаметр
public:
    Circle(int x, int y, int diameter) : x(x), y(y), w(diameter), h(diameter) {}
    int getX() const override { return x; }
    int getY() const override { return y; }
    int getWidth() const override { return w; }
    int getHeight() const override { return h; }
    void displayAttributes() const override {
        std::cout << "Метод displayAttributes [Circle] з параметрами x=" << x
                  << " y=" << y << " діаметр=" << w << ";" << std::endl;
    }
};

//Лінія (Leaf).  Для простоти лінія задається як прямокутник висотою 1.
 
class Line : public GraphicObject {
    int x, y, w, h;
public:
    Line(int x, int y, int length, int thickness = 1) : x(x), y(y), w(length), h(thickness) {}
    int getX() const override { return x; }
    int getY() const override { return y; }
    int getWidth() const override { return w; }
    int getHeight() const override { return h; }
    void displayAttributes() const override {
        std::cout << "Метод displayAttributes [Line] з параметрами x=" << x
                  << " y=" << y << " довжина=" << w << " товщина=" << h << ";" << std::endl;
    }
};

//  Композиція (патерн Composite)

class CompositeShape : public GraphicObject {
    std::vector<std::shared_ptr<GraphicObject>> children;
public:
    void add(std::shared_ptr<GraphicObject> obj) {
        children.push_back(obj);
    }

    int getX() const override {
        if (children.empty()) return 0;
        int minX = children[0]->getX();
        for (const auto& ch : children)
            minX = std::min(minX, ch->getX());
        return minX;
    }

    int getY() const override {
        if (children.empty()) return 0;
        int minY = children[0]->getY();
        for (const auto& ch : children)
            minY = std::min(minY, ch->getY());
        return minY;
    }

    int getWidth() const override {
        if (children.empty()) return 0;
        int minX = getX();
        int maxX = children[0]->getX() + children[0]->getWidth();
        for (const auto& ch : children)
            maxX = std::max(maxX, ch->getX() + ch->getWidth());
        return maxX - minX;
    }

    int getHeight() const override {
        if (children.empty()) return 0;
        int minY = getY();
        int maxY = children[0]->getY() + children[0]->getHeight();
        for (const auto& ch : children)
            maxY = std::max(maxY, ch->getY() + ch->getHeight());
        return maxY - minY;
    }

    void displayAttributes() const override {
        std::cout << "Метод displayAttributes [CompositeShape] з параметрами x=" << getX()
                  << " y=" << getY() << " width=" << getWidth() << " height=" << getHeight()
                  << ";" << std::endl;
    }
};

//  Декоратор (патерн Decorator)

class BorderDecorator : public GraphicObject {
    std::shared_ptr<GraphicObject> wrapped;
    int borderWidth;
public:
    BorderDecorator(std::shared_ptr<GraphicObject> obj, int bw)
        : wrapped(obj), borderWidth(bw) {}

    int getX() const override { return wrapped->getX() - borderWidth; }
    int getY() const override { return wrapped->getY() - borderWidth; }
    int getWidth() const override { return wrapped->getWidth() + 2 * borderWidth; }
    int getHeight() const override { return wrapped->getHeight() + 2 * borderWidth; }

    void displayAttributes() const override {
        std::cout << "[Рамка товщиною " << borderWidth << "] -> ";
        wrapped->displayAttributes();
    }
};

//  Заступник (патерн Proxy)

class LazyCircleProxy : public GraphicObject {
    int x, y, diameter;
    mutable std::unique_ptr<Circle> realCircle;
public:
    LazyCircleProxy(int x, int y, int d) : x(x), y(y), diameter(d), realCircle(nullptr) {}

    // Методи доступу до координат не вимагають створення реального об'єкта
    int getX() const override { return x; }
    int getY() const override { return y; }
    int getWidth() const override { return diameter; }
    int getHeight() const override { return diameter; }

    void displayAttributes() const override {
        if (!realCircle) {
            std::cout << "[LazyCircleProxy] Створюю реальне коло..." << std::endl;
            // Модифікуємо mutable об'єкт у константному методі
            const_cast<LazyCircleProxy*>(this)->realCircle = 
                std::make_unique<Circle>(x, y, diameter);
        }
        realCircle->displayAttributes();
    }
};

int main() {
    using namespace com::lab111::labwork3;

    // 1. Створюємо прості фігури (атрибути задаються в конструкторі)
    auto rect = std::make_shared<Rectangle>(10, 20, 100, 50);
    auto circle = std::make_shared<Circle>(30, 40, 60);
    auto line = std::make_shared<Line>(5, 5, 120, 2);

    // 2. Група (Composite) – координати обчислюються динамічно
    auto group = std::make_shared<CompositeShape>();
    group->add(rect);
    group->add(circle);
    group->add(line);

    std::cout << "\n--- Композиція (динамічні атрибути) ---" << std::endl;
    group->displayAttributes();   // x,y,width,height обчислюються на основі дочірніх об'єктів

    // 3. Декоратор – додаємо рамку навколо окремої фігури
    auto decoratedRect = std::make_shared<BorderDecorator>(rect, 5);
    std::cout << "\n--- Прямокутник з рамкою (Decorator) ---" << std::endl;
    decoratedRect->displayAttributes();

    // 4. Заступник (Proxy) – коло створюється ліниво
    auto lazyCircle = std::make_shared<LazyCircleProxy>(100, 100, 40);
    std::cout << "\n--- Проксі для кола (створюється тільки при виклику) ---" << std::endl;
    std::cout << "До виклику displayAttributes – об'єкт ще не створено." << std::endl;
    lazyCircle->displayAttributes();  // тут відбувається реальне створення кола
    lazyCircle->displayAttributes();  // другий виклик – коло вже існує

    // 5. Композиція з декораторами та проксі всередині
    auto bigGroup = std::make_shared<CompositeShape>();
    bigGroup->add(group);                      // вкладена група
    bigGroup->add(decoratedRect);              // задекорований прямокутник
    bigGroup->add(lazyCircle);                 // проксі кола
    bigGroup->add(std::make_shared<Line>(200, 50, 80, 3));

    std::cout << "\n--- Велика композиція (містить групу, декоратор, проксі) ---" << std::endl;
    bigGroup->displayAttributes();   // обчислює свої атрибути динамічно

    std::cout << "\n========== Завершення роботи ==========" << std::endl;
    return 0;
}
