#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ORDERS 100
#define MAX_NODES 10
#define INF 1000000

typedef struct {
    int id;
    char customer[50];
    char food[50];
    char priority[10]; // "normal" or "vip"
} Order;

// ======= Queues & Stack =======
Order normalQueue[MAX_ORDERS];
int frontQ = 0, rearQ = 0;

Order vipQueue[MAX_ORDERS];
int frontVIP = 0, rearVIP = 0;

Order stack[MAX_ORDERS];
int top = -1;

// ======= Graph =======
int graph[MAX_NODES][MAX_NODES];
int numNodes = 5; // example nodes 0-4

// ======= Functions =======

// Add normal order
void addNormal(Order o) {
    normalQueue[rearQ++] = o;
    stack[++top] = o; // also push to stack for undo
}

// Add VIP order
void addVIP(Order o) {
    vipQueue[rearVIP++] = o;
    stack[++top] = o;
}

// Cancel last order
void cancelLast() {
    if(top < 0) {
        printf("No order to cancel!\n");
        return;
    }
    Order last = stack[top--];
    // Remove from normalQueue or vipQueue
    if(strcmp(last.priority,"normal")==0) {
        for(int i=frontQ;i<rearQ;i++) {
            if(normalQueue[i].id == last.id) {
                for(int j=i;j<rearQ-1;j++) normalQueue[j]=normalQueue[j+1];
                rearQ--;
                break;
            }
        }
    } else {
        for(int i=frontVIP;i<rearVIP;i++) {
            if(vipQueue[i].id == last.id) {
                for(int j=i;j<rearVIP-1;j++) vipQueue[j]=vipQueue[j+1];
                rearVIP--;
                break;
            }
        }
    }
    printf("Cancelled order ID %d\n", last.id);
}

// Dijkstra for shortest path
void dijkstra(int start) {
    int dist[MAX_NODES];
    int visited[MAX_NODES] = {0};
    for(int i=0;i<numNodes;i++) dist[i]=INF;
    dist[start]=0;

    for(int i=0;i<numNodes;i++){
        int u=-1;
        for(int j=0;j<numNodes;j++)
            if(!visited[j] && (u==-1 || dist[j]<dist[u])) u=j;

        if(dist[u]==INF) break;
        visited[u]=1;

        for(int v=0;v<numNodes;v++){
            if(graph[u][v]!=INF)
                if(dist[u]+graph[u][v]<dist[v])
                    dist[v]=dist[u]+graph[u][v];
        }
    }

    printf("Shortest distances from node %d:\n", start);
    for(int i=0;i<numNodes;i++)
        printf("To %d = %d\n", i, dist[i]);
}

// Save all orders to JSON
void saveOrdersJSON() {
    FILE *fp = fopen("orders.json","w");
    if(!fp){ printf("Error!\n"); return; }
    fprintf(fp,"[\n");

    int first=1;
    for(int i=frontQ;i<rearQ;i++){
        if(!first) fprintf(fp,",\n"); first=0;
        fprintf(fp,"  {\n    \"orderId\": %d,\n    \"customer\": \"%s\",\n    \"food\": \"%s\",\n    \"priority\": \"%s\"\n  }",
            normalQueue[i].id, normalQueue[i].customer, normalQueue[i].food, normalQueue[i].priority);
    }
    for(int i=frontVIP;i<rearVIP;i++){
        if(!first) fprintf(fp,",\n"); first=0;
        fprintf(fp,"  {\n    \"orderId\": %d,\n    \"customer\": \"%s\",\n    \"food\": \"%s\",\n    \"priority\": \"%s\"\n  }",
            vipQueue[i].id, vipQueue[i].customer, vipQueue[i].food, vipQueue[i].priority);
    }
    fprintf(fp,"\n]\n");
    fclose(fp);
}

// Load previous orders (optional)
void loadOrders() {
    FILE *fp = fopen("orders.json","r");
    if(!fp) return;
    // For simplicity, assume empty at start
    fclose(fp);
}

int main() {
    loadOrders();

    // Example: fill graph with INF and some edges
    for(int i=0;i<MAX_NODES;i++)
        for(int j=0;j<MAX_NODES;j++)
            graph[i][j]=INF;
    graph[0][1]=2; graph[0][2]=4;
    graph[1][2]=1; graph[1][3]=7;
    graph[2][4]=3; graph[3][4]=1;

    int idCounter=1;
    while(1){
        int choice;
        printf("\n1.Add Order  2.Cancel Last  3.Show Orders  4.Dijkstra  5.Exit\nChoice: ");
        scanf("%d",&choice);

        if(choice==1){
            Order o;
            o.id=idCounter++;
            printf("Customer Name: "); scanf("%s",o.customer);
            printf("Food Item: "); scanf("%s",o.food);
            printf("Priority (normal/vip): "); scanf("%s",o.priority);
            if(strcmp(o.priority,"normal")==0) addNormal(o);
            else addVIP(o);
            saveOrdersJSON();
            printf("✅ Order added!\n");
        } else if(choice==2){
            cancelLast();
            saveOrdersJSON();
        } else if(choice==3){
            printf("Normal Queue:\n");
            for(int i=frontQ;i<rearQ;i++)
                printf("%d:%s ordered %s\n", normalQueue[i].id, normalQueue[i].customer, normalQueue[i].food);
            printf("VIP Queue:\n");
            for(int i=frontVIP;i<rearVIP;i++)
                printf("%d:%s ordered %s\n", vipQueue[i].id, vipQueue[i].customer, vipQueue[i].food);
        } else if(choice==4){
            int start;
            printf("Start node: "); scanf("%d",&start);
            dijkstra(start);
        } else break;
    }

    return 0;
}
