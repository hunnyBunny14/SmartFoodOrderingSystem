#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX 100
#define INF 99999

// Order structure
typedef struct {
    int id;
    char customer[50];
    char food[50];
    int priority; // 0 = normal, 1 = VIP
} Order;

// ---------------- Queue for normal orders ----------------
typedef struct {
    Order orders[MAX];
    int front, rear;
} Queue;

void initQueue(Queue *q) {
    q->front = q->rear = -1;
}

int isQueueEmpty(Queue *q) {
    return q->front == -1;
}

void enqueue(Queue *q, Order order) {
    if (q->rear == MAX - 1) {
        printf("Queue full! Cannot add order.\n");
        return;
    }
    if (q->front == -1) q->front = 0;
    q->orders[++q->rear] = order;
    printf("Order %d added to normal queue.\n", order.id);
}

Order dequeue(Queue *q) {
    Order o = {0, "", "", 0};
    if (isQueueEmpty(q)) {
        printf("Queue empty!\n");
        return o;
    }
    o = q->orders[q->front];
    if (q->front == q->rear) q->front = q->rear = -1;
    else q->front++;
    return o;
}

// ---------------- Stack for cancellations ----------------
typedef struct {
    Order orders[MAX];
    int top;
} Stack;

void initStack(Stack *s) {
    s->top = -1;
}

int isStackEmpty(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, Order o) {
    if (s->top == MAX - 1) {
        printf("Stack full!\n");
        return;
    }
    s->orders[++s->top] = o;
}

Order pop(Stack *s) {
    Order o = {0, "", "", 0};
    if (isStackEmpty(s)) {
        printf("No recent orders to cancel.\n");
        return o;
    }
    return s->orders[s->top--];
}

// ---------------- Priority Queue (VIP orders) ----------------
typedef struct {
    Order orders[MAX];
    int size;
} PriorityQueue;

void initPQ(PriorityQueue *pq) {
    pq->size = 0;
}

void insertPQ(PriorityQueue *pq, Order o) {
    int i = pq->size++;
    while (i > 0 && pq->orders[(i-1)/2].priority < o.priority) {
        pq->orders[i] = pq->orders[(i-1)/2];
        i = (i-1)/2;
    }
    pq->orders[i] = o;
}

Order extractMax(PriorityQueue *pq) {
    Order o = {0, "", "", 0};
    if (pq->size == 0) {
        printf("No VIP orders.\n");
        return o;
    }
    o = pq->orders[0];
    pq->orders[0] = pq->orders[--pq->size];
    int i = 0;
    while (2*i+1 < pq->size) {
        int j = 2*i+1;
        if (j+1 < pq->size && pq->orders[j+1].priority > pq->orders[j].priority) j++;
        if (pq->orders[i].priority >= pq->orders[j].priority) break;
        Order temp = pq->orders[i];
        pq->orders[i] = pq->orders[j];
        pq->orders[j] = temp;
        i = j;
    }
    return o;
}

// ---------------- Graph for delivery routes ----------------
int graph[MAX][MAX], V;

void dijkstra(int src) {
    int dist[MAX], visited[MAX] = {0};
    for (int i = 0; i < V; i++) dist[i] = INF;
    dist[src] = 0;
    for (int count = 0; count < V-1; count++) {
        int u = -1;
        for (int i = 0; i < V; i++)
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        visited[u] = 1;
        for (int v = 0; v < V; v++)
            if (!visited[v] && graph[u][v] && dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v];
    }
    printf("Shortest distances from source %d:\n", src);
    for (int i = 0; i < V; i++)
        printf("To %d = %d\n", i, dist[i]);
}

// ---------------- Main Menu ----------------
int main() {
    Queue normalOrders;
    Stack cancelled;
    PriorityQueue vipOrders;

    initQueue(&normalOrders);
    initStack(&cancelled);
    initPQ(&vipOrders);

    int choice, id = 1;
    while (1) {
        printf("\n--- Smart Food Ordering System ---\n");
        printf("1. Place Normal Order\n");
        printf("2. Place VIP Order\n");
        printf("3. Cancel Last Order\n");
        printf("4. Deliver Normal Order\n");
        printf("5. Deliver VIP Order\n");
        printf("6. Show Delivery Routes\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 0) break;

        Order o;
        switch (choice) {
            case 1:
                o.id = id++;
                printf("Enter customer name: ");
                scanf("%s", o.customer);
                printf("Enter food item: ");
                scanf("%s", o.food);
                o.priority = 0;
                enqueue(&normalOrders, o);
                push(&cancelled, o);
                break;

            case 2:
                o.id = id++;
                printf("Enter customer name: ");
                scanf("%s", o.customer);
                printf("Enter food item: ");
                scanf("%s", o.food);
                o.priority = 1;
                insertPQ(&vipOrders, o);
                push(&cancelled, o);
                printf("VIP order placed.\n");
                break;

            case 3:
                o = pop(&cancelled);
                if (o.id != 0)
                    printf("Order %d by %s cancelled.\n", o.id, o.customer);
                break;

            case 4:
                o = dequeue(&normalOrders);
                if (o.id != 0)
                    printf("Delivering Order %d for %s\n", o.id, o.customer);
                break;

            case 5:
                o = extractMax(&vipOrders);
                if (o.id != 0)
                    printf("Delivering VIP Order %d for %s\n", o.id, o.customer);
                break;

            case 6:
                printf("Enter number of delivery locations: ");
                scanf("%d", &V);
                printf("Enter adjacency matrix:\n");
                for (int i = 0; i < V; i++)
                    for (int j = 0; j < V; j++)
                        scanf("%d", &graph[i][j]);
                dijkstra(0);
                break;

            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}
