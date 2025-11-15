#include <iostream>
#include <conio.h>
#include<windows.h>
using namespace std;

struct Node {
	int x, y;
	Node* next;

	Node(int x, int y) : x(x), y(y), next(nullptr) {}
};


bool gameOver;
const int width = 20;
const int height = 20;
int fruitX, fruitY, score;

Node* snakeHead = nullptr;

enum snakeMove {
	STOP = 0, LEFT, RIGHT, UP, DOWN
};
snakeMove direction;

// Старт игры, настройка
void SetupGame() {
	gameOver = false;
	direction = STOP;
	snakeHead = new Node(width / 2, height / 2);

	fruitX = rand() % width;
	fruitY = rand() % height;

	score = 0;
}

// Рисовка карты
void Draw() {
	system("cls");

	// Верхняя стенка
	for (int i = 0; i < width + 2; i++) cout << "#";
	cout << endl;

	for (int i = 0; i < height; i++) {
		cout << "#";  // левая стенка

		for (int j = 0; j < width; j++) {
			bool printed = false;

			// Проверяем, есть ли здесь часть змейки
			Node* current = snakeHead;
			while (current != nullptr) {
				if (current->x == j && current->y == i) {
					if (current == snakeHead) {
						cout << "O";  // голова
					}
					else {
						cout << "o";  // тело
					}
					printed = true;
					break;
				}
				current = current->next;
			}

			if (!printed) {
				if (i == fruitY && j == fruitX) {
					cout << "G";
				}
				else {
					cout << " ";
				}
			}
		}

		cout << "#" << endl;  // правая стенка
	}

	// Нижняя стенка
	for (int i = 0; i < width + 2; i++) cout << "#";
	cout << endl;
	cout << "Score: " << score << endl;
}

// Отслеживание движения
void Input() {
	if (_kbhit()) {
		char keyBoard = _getch();

		// Проверяем, можно ли изменить направление
		if (keyBoard == 'a' && direction != RIGHT) {
			direction = LEFT;
		}
		else if (keyBoard == 'd' && direction != LEFT) {
			direction = RIGHT;
		}
		else if (keyBoard == 'w' && direction != DOWN) {
			direction = UP;
		}
		else if (keyBoard == 's' && direction != UP) {
			direction = DOWN;
		}
	}
	Sleep(70);
}

void MoveSnake(bool grow) {
	if (direction == STOP) return;

	// Новые координаты головы
	int newX = snakeHead->x;
	int newY = snakeHead->y;
	switch (direction) {
	case LEFT:
		newX--;
		break;
	case RIGHT:
		newX++;
		break;
	case UP:
		newY--;
		break;
	case DOWN:
		newY++;
		break;
	}

	if (newX >= width || newX < 0 || newY >= height || newY < 0) {
		gameOver = true;
		return;
	}
	// Создаём новую голову
	Node* newHead = new Node(newX, newY);
	newHead->next = snakeHead;
	snakeHead = newHead;

	// Если не растём — удаляем хвост
	if (!grow) {
		Node* tail = snakeHead;
		while (tail->next && tail->next->next) {
			tail = tail->next;
		}
		delete tail->next;
		tail->next = nullptr;
	}



}

bool CheckSelfCollision() {
	Node* body = snakeHead->next;  // не проверяем голову против головы
	while (body != nullptr) {
		if (body->x == snakeHead->x && body->y == snakeHead->y) {
			return true;
		}
		body = body->next;
	}
	return false;
}

// Логика игры
void Logic() {
	srand(time(NULL));
	bool grow = false;

	if (snakeHead->x == fruitX && snakeHead->y == fruitY) {
		score += 10;
		fruitX = rand() % width;
		fruitY = rand() % height;
		grow = true;
	}

	MoveSnake(grow);

	if (CheckSelfCollision()) {
		gameOver = true;
	}
}


void ClearSnake() {
	while (snakeHead != nullptr) {
		Node* temp = snakeHead;
		snakeHead = snakeHead->next;
		delete temp;
	}
}


int main()
{
	SetupGame();
	while (!gameOver) {
		Draw();
		Input();
		Logic();
	}

	ClearSnake();
	return 0;
}


