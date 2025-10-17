#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;

    Node(int value) : data(value), next(nullptr), prev(nullptr) {}
};

class DoublyLinkedList
{
private:
    Node* head;
    Node* tail;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    ~DoublyLinkedList() {
        while (head != nullptr) {
            pop_front();
        }
    }

    // Добавление в начало списка
    void push_front(int value) {
        Node* newNode = new Node(value);

        if (head == nullptr) {
            head = tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
    }

    // Добавление в конец списка
    void push_back(int value) {
        Node* newNode = new Node(value);

        if (tail == nullptr) {
            tail = head = newNode;
        }
        else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
    }

    // Удаление с начала списка
    void pop_front() {
        if (head == nullptr) return;

        Node* temp = head;
        head = head->next;

        if (head != nullptr) {
            head->prev = nullptr;
        }
        else {
            tail = nullptr;
        }

        delete temp;
    }

    // Удаление с конца списка
    void pop_back() {
        if (tail == nullptr) return;

        Node* temp = tail;
        tail = tail->prev;

        if (tail != nullptr) {
            tail->next = nullptr;
        }
        else {
            head = nullptr;
        }

        delete temp;
    }

    void display()
    {
        Node* element = head;
        while (element != nullptr) {
            cout << element->data << " ";
            element = element->next;
        }
        cout << endl;
    }
    
    void sort()
    {
        if (head == nullptr || head->next == nullptr) {
            return; 
        }

        bool swap;
        do
        {
            swap = false;
            Node* element = head;

            while (element->next != nullptr)
            {
                if (element->data > element->next->data)
                {
                    int temp = element->data;
                    element->data = element->next->data;
                    element->next->data = temp;

                    swap = true;
                }
                element = element->next;
            }
        } while (swap);
    }

    void remove_duplicates()
    {
        if (head == nullptr || head->next == nullptr) {
            return;
        }

        Node* element = head;

        while (element != nullptr && element->next != nullptr) {
            Node* runner = element->next;

            while (runner != nullptr) {
                if (runner->data == element->data) {
                    // Найден дубликат
                    Node* duplicate = runner;

                    // Обновляем при удалении
                    if (duplicate->prev != nullptr) {
                        duplicate->prev->next = duplicate->next;
                    }
                    if (duplicate->next != nullptr) {
                        duplicate->next->prev = duplicate->prev;
                    }

                    // Обновляем tail если удаляем последний элемент
                    if (duplicate == tail) {
                        tail = duplicate->prev;
                    }

                    runner = runner->next;
                    delete duplicate;
                }
                else {
                    runner = runner->next;
                }
            }
            element = element->next;
        }
    }
};



int main()
{
    setlocale(0, "Russian");
    DoublyLinkedList list;

    int menu;
    int value;
    do
    {
        cout << "Выберите действие" << endl;
        cout << "1. Добавить элемент в начало" << endl;
        cout << "2. Добавить элемент в конец" << endl;
        cout << "3. Удалить элемент с начала" << endl;
        cout << "4. Удалить элемент с конца" << endl;
        cout << "5. Отобразить список" << endl;
        cout << "6. Сортировать список" << endl;
        cout << "7. Удалить дубликаты" << endl;
        cout << "8. Выйти" << endl;
        cout << "Ваш выбор: ";
        cin >> menu;

        switch (menu) {
        case 1:
            cout << "Введите значение для добавления в начало: ";
            cin >> value;
            list.push_front(value);
            break;

        case 2:
            cout << "Введите значение для добавления в конец: ";
            cin >> value;
            list.push_back(value);
            break;

        case 3:
            list.pop_front();
            cout << "Первый элемент удален" << endl;
            break;

        case 4:
            list.pop_back();
            cout << "Последний элемент удален" << endl;
            break;

        case 5:
            cout << "Список: ";
            list.display();
            break;

        case 6:
            list.sort();
            cout << "Список отсортирован" << endl;
            break;

        case 7:
            list.remove_duplicates();
            cout << "Дубликаты удалены" << endl;
            break;

        case 8:
            cout << "Выход" << endl;
            break;

        default:
            cout << "Нужно число от 1 до 8" << endl;
            break;
        }
    } while (menu != 8);

    return 0;
}

