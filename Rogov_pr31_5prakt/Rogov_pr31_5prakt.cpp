// Rogov_pr31_5prakt.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.

#include <iostream>

class DoublyLinkedList
{
	struct Node {
		int data;
		Node* next;
		Node* prev;

		Node(int value) : data(value), next(nullptr),prev(nullptr) {}
	};

	Node* head = nullptr;
	Node* tail = nullptr;
public:

	void push_front(int value) {
		Node* node = new Node(value);
		node->next = head;
		if (head != nullptr) {
			head->prev = node;
		}
		else {
			tail = node;
		}
		head = node;
	}

	void push_back(int value) {
		Node* node = new Node(value);
		node->prev = tail;
		if (tail != nullptr) {
			tail->next = node;
		}
		else {
			head = node;
		}
		tail = node;
	}

	void pop_front() {
		if (head == nullptr) {
			std::cout << "Лист пустой" << std::endl;
		}
		else if (head == tail) {
			delete head;
			head = tail = nullptr;
		}
		else {
			head = head->next;
			delete head->prev;
			head->prev = nullptr;
		}
	}

	void pop_back() {
		if (tail == nullptr) {
			std::cout << "Лист пустой" << std::endl;
		}
		else if (tail == head) {
			delete tail;
			head = tail = nullptr;
		}
		else {
			tail = tail->prev;
			delete tail->next;
			tail->next = nullptr;
		}
	}

	void display() {
		if (head == nullptr) {
			std::cout << "Лист пустой" << std::endl;
		}
		else {
			for (Node* i = head; i != nullptr; i = i->next) {
				std::cout << i->data << std::endl;
			}
		}
	}

	void sort() {
		if (head == nullptr || head->next == nullptr) return;

		Node* node = head;
		while (node != nullptr) {
			Node* nextnode = node->next;
			while (nextnode != nullptr) {
				if (node->data > nextnode->data) {
					std::swap(node->data, nextnode->data);
				}
				nextnode = nextnode->next;
			}
			node = node->next;
		}
		display();
	}

	void remove_duplicates() {
		Node* current = head;
		while (current != nullptr) {
			Node* nextnode = current->next;
			while (nextnode != nullptr) {
				if (current->data == nextnode->data) {
					nextnode->prev->next = nextnode->next;

					if (nextnode == tail) {
						tail = nextnode->prev;
					}
					else {
						nextnode->next->prev = nextnode->prev;
					}

					Node* saveNodeToDelete = nextnode;
					nextnode = nextnode->next;
					delete saveNodeToDelete;

				}
				else nextnode = nextnode->next;
			}
			current = current->next;
		}
	}
	
	void list_menu(DoublyLinkedList list) {
		std::cout << "Двухсвязнный список:\n1.Добавить в начало списка\n2.Добавить в конец списка\n3.Удалить с начала списка\n4.Удалить с конца списка\n5.Показать список\n6.Сортировать список\n7.Удалить дубликаты\n8.Выход" << std::endl;
		int value;
		int act = 0;
		while (act != 8) {
			std::cin >> act;
			switch (act) {
			case 1:
				std::cout << "Значение: " << std::endl;
				std::cin >> value;
				list.push_front(value);
				std::cout << "Добавлено" << std::endl;
				break;
			case 2:
				std::cout << "Значение: " << std::endl;
				std::cin >> value;
				list.push_back(value);
				std::cout << "Добавлено" << std::endl;
				break;
			case 3:
				list.pop_front();
				std::cout << "Удалено" << std::endl;
				break;
			case 4:
				list.pop_back();
				std::cout << "Удалено" << std::endl;
				break;
			case 5:
				std::cout << "Лист:" << std::endl;
				list.display();
				break;
			case 6:
				std::cout << "Отсортированный лист:" << std::endl;
				list.sort();
			case 7:
				list.remove_duplicates();
				std::cout << "Дубликаты удалены" << std::endl;
				break;
			case 8:
				break;
			default:
				std::cout << "Введите доступное значение" << std::endl;
			}
		}
	}
};

int main()
{
	setlocale(LC_CTYPE, "rus");
	DoublyLinkedList list;
	list.list_menu(list);
	system("pause");
}


