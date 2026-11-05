#ifndef IDX_LST_LIST_H
#define IDX_LST_LIST_H

class List
{
    int value;

public:
    List();
    explicit List(char *file_path);
    ~List();

    List *head;
    List *tail;
    List *next;
    List *previous;

    void add(int new_value) const;
    void remove(List *node);
    int size();
    void serialize(char *file_path);
};

#endif
