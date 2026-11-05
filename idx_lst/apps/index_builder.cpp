#include <iostream>
#include "List.h"

using namespace std;

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        cout << "Использование: index_builder файл_списка файл_индекса\n";
        return 1;
    }

    try
    {
        auto list = new List(argv[1]);
        cout << "Список прочитан. Элементов: " << list->size() << "\n";
        delete list;
    }
    catch (const exception &error)
    {
        cout << "Ошибка: " << error.what() << "\n";
        return 1;
    }

    return 0;
}
