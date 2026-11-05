#include "List.h"
#include <fstream>
#include <stdexcept>

using namespace std;

List::List()
{
    value = 0;
    head = this;
    tail = this;
    next = nullptr;
    previous = nullptr;
}

List::List(char *file_path) : List()
{
    ifstream file(file_path, ios::binary);

    if (!file)
    {
        throw runtime_error("не удалось открыть файл");
    }

    int loaded_value;

    while (file.read(
        reinterpret_cast<char *>(&loaded_value),
        sizeof(loaded_value)))
    {
        add(loaded_value);
    }
}

List::~List()
{
    auto current = next;

    while (current != nullptr)
    {
        auto next_element = current->next;
        current->next = nullptr;
        delete current;
        current = next_element;
    }

    next = nullptr;
    tail = this;
}

void List::add(int new_value) const
{
    auto new_node = new List();

    new_node->value = new_value;
    new_node->head = head;
    new_node->previous = tail;
    tail->next = new_node;

    auto current = head;

    while (current != nullptr)
    {
        current->tail = new_node;
        current = current->next;
    }
}

void List::remove(List *node)
{
    if (node == nullptr || node == head)
    {
        return;
    }

    if (node->previous != nullptr)
    {
        node->previous->next = node->next;
    }

    if (node->next != nullptr)
    {
        node->next->previous = node->previous;
    }

    auto new_tail = tail;

    if (node == tail)
    {
        new_tail = node->previous;
    }

    node->next = nullptr;
    node->previous = nullptr;
    delete node;

    auto current = head;

    while (current != nullptr)
    {
        current->tail = new_tail;
        current = current->next;
    }
}

int List::size()
{
    int count = 0;
    auto current = head->next;

    while (current != nullptr)
    {
        count++;
        current = current->next;
    }

    return count;
}

void List::serialize(char *file_path)
{
    ofstream file(file_path, ios::binary);
    auto current = head->next;

    while (current != nullptr)
    {
        file.write(
            reinterpret_cast<char *>(&current->value),
            sizeof(current->value));

        current = current->next;
    }
}
