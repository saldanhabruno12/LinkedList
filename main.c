#include <stdlib.h>
#include <stdio.h>

typedef struct Node {
	int value;
	struct Node* next;
	struct Node* prev;
} Node;

Node *head = NULL;

void invert(Node** head) {
	while (head != NULL) {
		if ((*head)->next != NULL) {
			(*head) = (*head)->next;
			(*head)->prev->next = (*head)->prev->prev;
			(*head)->prev->prev = (*head);
		}
		else {
			(*head)->next = (*head)->prev;
			(*head)->prev = NULL;
			return;
		}
	}
}

void insertInEspecificPosition(Node** head, int v, int pos) {
	Node* newNumber = (Node*)malloc(sizeof(Node));
	newNumber->value = v;

	if (pos == 0) {
		newNumber->prev = NULL;
		newNumber->next = *head;
		*head = newNumber;
		return;
	}

	Node* p = *head;
	int i = 0;
	while (p != NULL) {
		p = p->next;
		i++;
	}
	if (pos < 0 || pos > i) {
		printf("invalid position\n");
		return;
	}
	p = *head;
	i = 0;
	while (p != NULL && i < pos) {
		p = p->next;
		i++;
	}
	newNumber->prev = p->prev;
	p->prev->next = newNumber;
	newNumber->next = p;
	p->prev = newNumber;
}

void doubleLinkedList(Node** head, int v) {
	Node* newNumber = (Node*)malloc(sizeof(Node));
	newNumber->value = v;

	//empty list
	if (*head == NULL) {
		(*head) = newNumber;
		newNumber->prev = NULL;
		newNumber->next = NULL;
		return;
	}

	//v < head
	if ((*head)->value > newNumber->value) {
		newNumber->prev = NULL;
		newNumber->next = (*head);
		(*head)->prev = newNumber;
		(*head) = newNumber;
		return;
	}

	Node* p = *head;
	while (p != NULL) {
		//v in the middle of the list
		if (p->value > newNumber->value) {
			newNumber->prev = p->prev;
			p->prev->next = newNumber;
			p->prev = newNumber;
			newNumber->next = p;
			return;
		}
		//v at the end of the list
		if (p->next == NULL && p->value < newNumber->value) {
			p->next = newNumber;
			newNumber->prev = p;
			newNumber->next = NULL;
			return;
		}
		p = p->next;
	}
}


void linkedList(int number) {
	Node *newNumber = head;
	Node *posicaoCorreta = NULL;

	//verifica se a cabeça está vazia
	if (newNumber == NULL) {
		newNumber = (Node*)malloc(sizeof(Node));
		newNumber->value = number;
		newNumber->next = NULL;
		head = newNumber;
	}
	else {
		//enquanto o newNumber tiver next
		while (newNumber->next != NULL && newNumber->next->value < number) {
			newNumber = newNumber->next;
		}
		//se for nulo, verificamos se é maior ou menor que o int number
		if (newNumber->value > number) {
			posicaoCorreta = (struct Node*)malloc(sizeof(struct Node));
			posicaoCorreta->value = number;
			posicaoCorreta->next = newNumber;
			head = posicaoCorreta;
		}
		else {
			posicaoCorreta = (Node*)malloc(sizeof(Node));
			posicaoCorreta->value = number;
			posicaoCorreta->next = newNumber->next;
			newNumber->next = posicaoCorreta;
		}
	}
}

void showStack() {
	Node* temp = head;

	if (temp == NULL) {
		printf("Stack is empty");
	}
	else {
		printf("Linked List elements:\n");
		while (temp != NULL) {
			if (temp->next != NULL) {
				printf("%d-->", temp->value);
			}
			else {
				printf("%d-->NULL\n", temp->value);
			}
			temp = temp->next;
		}
	}
}

void printListDouble(Node* head) {
	printf("Double Linked List Elements:\n");
	while (head != NULL) {
		printf("%d-->", head->value);
		head = head->next;
	}
	printf("NULL\n");
}


int main() {
	Node* headDouble = NULL;

	int number;

	
	linkedList(69);
	linkedList(20);
	linkedList(12);
	linkedList(45);
	linkedList(15);
	linkedList(18);
	linkedList(2);
	linkedList(1);
	linkedList(10);
	linkedList(13);

	showStack();

	doubleLinkedList(&headDouble, 12);
	doubleLinkedList(&headDouble, 2);
	doubleLinkedList(&headDouble, 112);
	doubleLinkedList(&headDouble, 142);
	doubleLinkedList(&headDouble, 1);
	doubleLinkedList(&headDouble, 22);
	doubleLinkedList(&headDouble, 42);

	printListDouble(headDouble);

	invert(&headDouble);

	printListDouble(headDouble);

	return 0;
}