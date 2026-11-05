#include <cstdlib>
#include <iostream>
#include "List.h"

using namespace std;

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        cout << "Использование: list_builder файл число1 число2 ...\n";
        return 1;
    }

    auto list = new List();

    for (int i = 2; i < argc; i++)
    {
        auto value = atoi(argv[i]);
        list->add(value);
    }

    list->serialize(argv[1]);

    cout << "Список сохранен\n";

    delete list;
    return 0;
}
