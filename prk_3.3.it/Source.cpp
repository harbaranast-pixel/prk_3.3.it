#include <iostream>
using namespace std;

typedef int Info;
struct Elem
{
	Elem* next,
		*prev;
	Info info;
};

void enqueue(Elem*& first, Elem*& last, Info value);
void Remove(Elem*& first, Elem*& last, Info target);
void printList(Elem* first);

void enqueue(Elem*& first, Elem*& last, Info value)
{
	Elem* tmp = new Elem; 
	tmp->info = value;
	tmp->next = NULL; 
	if (last != NULL)
		last->next = tmp; 
	tmp->prev = last; 
	last = tmp; 
	if (first == NULL)
		first = tmp; 
}

void Remove(Elem*& first, Elem*& last, Info target)
{
	if (first == NULL)
		return;
	Elem* current = first; //1

	while (current != NULL)
	{
		if (current->info == target) //2
		{
			Elem* toDel = current->prev; //3

			if (toDel != NULL)
			{
				Elem* beforeDel = toDel->prev; //4
				current->prev = beforeDel; //5

				if (beforeDel != NULL)
					beforeDel->next = current; // 6
				else
					first = current;

				delete toDel; //7
			}
		}

		current = current->next;
	}
}


void printList(Elem* first) {
	while (first != NULL) {
		cout << first->info << "<-> ";
		first = first->next;
	}
	cout <<"nullptr" << endl;
}

int main()
{
	Elem* first = NULL;
	Elem* last = NULL;

	enqueue(first, last, 10);
	enqueue(first, last, 20);
	enqueue(first, last, 30);
	enqueue(first, last, 40);
	enqueue(first, last, 25);
	enqueue(first, last, 30);

	cout << "Spysok do vydalennya: ";
	printList(first);

	int target;
	cout << "Vvedit znachennya, pered yakym treba vydalyty element: ";
	cin >> target;

	Remove(first, last, target);

	cout << "Spysok pislya vydalennya: ";
	printList(first);

	return 0;
}