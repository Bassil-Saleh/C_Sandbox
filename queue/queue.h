#ifndef INCLUDE_QUEUE
#define INCLUDE_QUEUE 1

typedef struct node_val node_val;
struct node_val {
    int id;
};

typedef struct queue_node queue_node;
struct queue_node {
    queue_node* next;
    node_val val;
};

typedef struct queue queue;
struct queue {
    queue_node* left;
    queue_node* right;
};

queue queue_init();
void queue_destroy(queue);
void queue_push(queue*, node_val);
node_val queue_pop(queue*);

#endif
