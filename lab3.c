#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ==========================================
// 1. ОДНОЗВ'ЯЗНИЙ СПИСОК
// ==========================================
typedef struct ListNode {
    int data;
    struct ListNode* next;
} ListNode;

ListNode* createListNode(int data) {
    ListNode* newNode = (ListNode*)malloc(sizeof(ListNode));
    if (!newNode) {
        printf("Помилка виділення пам'яті!\n");
        return NULL;
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Вставка елемента в кінець списку
void insertList(ListNode** head, int data) {
    ListNode* newNode = createListNode(data);
    if (!newNode) return;
    
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    
    ListNode* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// Видалення елемента за значенням
void deleteList(ListNode** head, int key) {
    ListNode* temp = *head;
    ListNode* prev = NULL;

    if (temp != NULL && temp->data == key) {
        *head = temp->next;
        free(temp);
        return;
    }

    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return;

    prev->next = temp->next;
    free(temp);
}

// Пошук елемента за значенням
ListNode* searchList(ListNode* head, int key) {
    ListNode* temp = head;
    while (temp != NULL) {
        if (temp->data == key) return temp;
        temp = temp->next;
    }
    return NULL;
}

void printList(ListNode* head) {
    ListNode* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void freeList(ListNode* head) {
    ListNode* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}


// ==========================================
// 2. СТЕК (LIFO)
// ==========================================
typedef struct StackNode {
    int data;
    struct StackNode* next;
} StackNode;

StackNode* createStackNode(int data) {
    StackNode* newNode = (StackNode*)malloc(sizeof(StackNode));
    if (!newNode) return NULL;
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Додавання елемента у стек
void push(StackNode** top, int data) {
    StackNode* newNode = createStackNode(data);
    if (!newNode) return;
    newNode->next = *top;
    *top = newNode;
}

// Вилучення елемента зі стеку
int pop(StackNode** top) {
    if (*top == NULL) {
        printf("Стек порожній!\n");
        return -1;
    }
    StackNode* temp = *top;
    int poppedData = temp->data;
    *top = temp->next;
    free(temp);
    return poppedData;
}

void printStack(StackNode* top) {
    StackNode* temp = top;
    while (temp != NULL) {
        printf("| %d |\n", temp->data);
        temp = temp->next;
    }
    printf("-----\n");
}

void freeStack(StackNode* top) {
    StackNode* temp;
    while (top != NULL) {
        temp = top;
        top = top->next;
        free(temp);
    }
}


// ==========================================
// 3. ЧЕРГА (FIFO) - Прикладна задача (Черга задач)
// ==========================================
typedef struct Task {
    int taskId;
    char description[100];
} Task;

typedef struct QueueNode {
    Task task;
    struct QueueNode* next;
} QueueNode;

typedef struct Queue {
    QueueNode *front, *rear;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    if (!q) return NULL;
    q->front = q->rear = NULL;
    return q;
}

// Додавання задачі в чергу
void enqueue(Queue* q, int id, const char* desc) {
    QueueNode* newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (!newNode) return;
    
    newNode->task.taskId = id;
    strncpy(newNode->task.description, desc, sizeof(newNode->task.description) - 1);
    newNode->task.description[sizeof(newNode->task.description) - 1] = '\0';
    newNode->next = NULL;

    if (q->rear == NULL) {
        q->front = q->rear = newNode;
        return;
    }
    q->rear->next = newNode;
    q->rear = newNode;
}

// Виконання (видалення) задачі з черги
void dequeue(Queue* q) {
    if (q->front == NULL) {
        printf("Черга порожня! Немає задач для виконання.\n");
        return;
    }
    QueueNode* temp = q->front;
    printf("Виконано задачу: [%d] %s\n", temp->task.taskId, temp->task.description);
    
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
}

void printQueue(Queue* q) {
    QueueNode* temp = q->front;
    if (!temp) {
        printf("Черга порожня.\n");
        return;
    }
    while (temp != NULL) {
        printf("[%d] %s -> ", temp->task.taskId, temp->task.description);
        temp = temp->next;
    }
    printf("NULL\n");
}

void freeQueue(Queue* q) {
    while (q->front != NULL) {
        QueueNode* temp = q->front;
        q->front = q->front->next;
        free(temp);
    }
    free(q);
}


// ==========================================
// ГОЛОВНА ФУНКЦІЯ ДЛЯ ДЕМОНСТРАЦІЇ
// ==========================================
int main() {
    // 1. Демонстрація однозв'язного списку
    printf("==========================================\n");
    printf("1. ДЕМОНСТРАЦІЯ ОДНОЗВ'ЯЗНОГО СПИСКУ\n");
    printf("==========================================\n");
    ListNode* list = NULL;
    insertList(&list, 10);
    insertList(&list, 20);
    insertList(&list, 30);
    insertList(&list, 40);
    
    printf("Список після вставки (10, 20, 30, 40): \n");
    printList(list);

    printf("\nПошук елемента 30: ");
    ListNode* found = searchList(list, 30);
    if (found) printf("Знайдено значення %d.\n", found->data);
    else printf("Не знайдено.\n");

    printf("\nВидалення елемента 20...\n");
    deleteList(&list, 20);
    printf("Список після видалення: \n");
    printList(list);
    
    // Очищення пам'яті
    freeList(list);


    // 2. Демонстрація стеку
    printf("\n==========================================\n");
    printf("2. ДЕМОНСТРАЦІЯ СТЕКУ (LIFO)\n");
    printf("==========================================\n");
    StackNode* stack = NULL;
    push(&stack, 5);
    push(&stack, 15);
    push(&stack, 25);
    
    printf("Поточний стек (верхівка зверху):\n");
    printStack(stack);
    
    printf("\nВиконуємо операцію pop (вилучення): %d\n", pop(&stack));
    printf("Стек після pop:\n");
    printStack(stack);
    
    // Очищення пам'яті
    freeStack(stack);


    // 3. Демонстрація черги
    printf("\n==========================================\n");
    printf("3. ДЕМОНСТРАЦІЯ ЧЕРГИ ЗАДАЧ (FIFO)\n");
    printf("==========================================\n");
    Queue* taskQueue = createQueue();
    
    printf("Додаємо задачі в чергу...\n");
    enqueue(taskQueue, 101, "Ініціалізація системи");
    enqueue(taskQueue, 102, "Завантаження конфігурації");
    enqueue(taskQueue, 103, "Підключення до бази даних");
    
    printf("\nПоточна черга задач:\n");
    printQueue(taskQueue);
    
    printf("\nПочинаємо виконання задач:\n");
    dequeue(taskQueue);
    dequeue(taskQueue);
    
    printf("\nЧерга після виконання двох задач:\n");
    printQueue(taskQueue);
    
    printf("\nДодаємо нову задачу...\n");
    enqueue(taskQueue, 104, "Оновлення логів");
    
    printf("Поточна черга:\n");
    printQueue(taskQueue);

    // Очищення пам'яті
    freeQueue(taskQueue);

    return 0;
}
