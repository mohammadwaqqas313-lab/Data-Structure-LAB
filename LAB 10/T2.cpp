#include <iostream>
using namespace std;

class Book
{
    int id[10];
    string title[10];
    string author[10];

public:
    Book()
    {
        for(int i = 0; i < 10; i++)
        {
            id[i] = -1;
            title[i] = "";
            author[i] = "";
        }
    }

    void insert(int b, string t, string a)
    {
        int index = b % 10;

        while(id[index] != -1)
        {
            index = (index + 1) % 10;
        }

        id[index] = b;
        title[index] = t;
        author[index] = a;
    }

    void display()
    {
        cout << "\nBook Hash Table\n";

        for(int i = 0; i < 10; i++)
        {
            cout << i << " : ";

            if(id[i] == -1)
                cout << "Empty";
            else
                cout << id[i] << " " << title[i] << " " << author[i];

            cout << endl;
        }
    }
};

int main()
{
    Book b;

    b.insert(301, "Data Structures", "Mark Allen");
    b.insert(311, "C++ Programming", "Bjarne");
    b.insert(321, "Database Systems", "Elmasri");
    b.insert(305, "Computer Networks", "Tanenbaum");
    b.insert(315, "Operating Systems", "Galvin");
    b.insert(308, "Artificial Intelligence", "Russell");

    b.display();

    return 0;
}