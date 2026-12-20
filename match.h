#ifndef MATCH_H
#define MATCH_H

typedef struct {
    char sport[50];
    char teams[50];
    int goals;
} Match;

typedef struct Node {
    Match data;
    struct Node *next;
} Node;

Node* load_file(const char *filename);
void save_file(Node *head, const char *filename);
void print_all(Node *head);
void search_match(Node *head);
Node* add_match(Node *head);
Node* delete_match(Node *head);
void edit_match(Node *head);
void free_list(Node *head);

#endif
