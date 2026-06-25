#include <stdio.h>
#include <stdlib.h>

struct Node{
	int key;
	struct Node *left;
	struct Node *right;
	int height;
	int size;
};

int max(int a, int b) { return (a>b) ? a : b;}
int height(struct Node *N) { return (N == NULL) ? 0 : N->height;}
int getSize(struct Node *N) { return (N==NULL) ? 0 : N->size;}

struct Node* newNode(int key){
	struct Node* node = (struct Node*) malloc(sizeof(struct Node));
	node->key = key;
	node->left = NULL;
	node->right = NULL;
	node->height = 1;
	node->size = 1;
	return node;
}

struct Node *rightRotate(struct Node *y) {
	struct Node *x = y->left;
	struct Node *T2 = x->right;
	
	x->right = y;
	y->left = T2;
	
	y->height = max(height(y->left), height(y->right)) + 1;
	x->height = max(height(x->left), height(x->right)) + 1;
	
	y->size = getSize(y->left) + getSize(y->right) + 1;
	x->size = getSize(x->left) + getSize(x->right) + 1;
	
	return x;
}
struct Node *leftRotate(struct Node *x) {
	struct Node *y = x->right;
	struct Node *T2 = y->left;
	
	y->left = x;
	x->right = T2;
	
	x->height = max(height(x->left), height(x->right)) + 1;
	y->height = max(height(y->left), height(y->right)) + 1;
	
	x->size = getSize(x->left) + getSize(x->right) + 1;
	y->size = getSize(y->left) + getSize(y->right) + 1;
	
	return y;
}

int getBalance(struct Node *N){
	if (N == NULL) return 0;
	return height(N->left) - height(N->right);
}

struct Node* insert(struct Node* node, int key){
	if(node == NULL) return (newNode(key));
	
	if (key < node->key)
		node->left = insert(node->left, key);
	else if (key>node->key)
		node->right = insert(node->right, key);
	else return node;
	
	node->height = 1 + max(height(node->left), height(node->right));
	node->size = 1 + getSize(node->left) + getSize(node->right);
	
	int balance = getBalance(node);
	
	if (balance > 1 && key < node->left->key) return rightRotate(node);
	if (balance < -1 && key > node->right->key) return leftRotate(node);
	if (balance > 1 && key > node->left->key){
		node->left = leftRotate(node->left);
		return rightRotate(node);
	}
	
	if (balance < -1 && key < node->right->key){
		node->right = rightRotate(node->right);
		return leftRotate(node);
	}
	
	return node;
}

struct Node* minValueNode(struct Node* node){
	struct Node* current = node;
	while(current->left != NULL) current = current->left;
	return current;
}

struct Node* deleteNode(struct Node* root, int key){
	if (root == NULL) return root;
	
	if(key < root->key) root->left = deleteNode(root->left, key);
	else if (key > root->key) root->right = deleteNode(root->right, key);
	else{
		if((root->left == NULL) || (root->right ==NULL)){
			struct Node *temp = root->left ? root->left : root->right;
			if(temp == NULL){
				temp = root;
				root = NULL;
			} else{
				*root = *temp;
			}
			free(temp);
			
		}else{
			struct Node* temp = minValueNode(root->right);
			root->key = temp->key;
			root->right = deleteNode(root->right, temp->key);
		}
	}
	
	if (root == NULL) return root;
	
	root->height = 1 + max(height(root->left), height(root->right));
	root->size = 1 + getSize(root->left) + getSize(root->right);
	
	int balance = getBalance(root);
	
	if (balance > 1 && getBalance(root->left) >= 0) return rightRotate(root);
	
	if (balance > 1 && getBalance(root->left) < 0){
		root->left = leftRotate(root->left);
		return rightRotate(root);
	}
	if (balance < -1 && getBalance(root->right) <= 0) return leftRotate(root);
	
	if (balance < -1 && getBalance(root->right) > 0){
		root->right = rightRotate(root->right);
		return leftRotate(root);
	}
	
	return root;
	
}

int kthSmallest(struct Node* root, int k){
	
	if(root == NULL) return -1;
	
	int leftSize = getSize(root->left);
	
	if (k == leftSize + 1)
		return root->key;
		
	if (k <= leftSize)
		 return kthSmallest(root->left, k);
	return kthSmallest(root->right, k - (leftSize + 1));
}

int main (){
	int N, Q, K;
	if (scanf("%d %d %d", &N, &Q, &K) != 3) return 0;
	
	struct Node *root = NULL;
	
	for(int i = 0; i<N; i++){
		int card;
		scanf("%d", &card);
		root = insert(root, card);
	}
	
	for(int i = 0; i<Q; i++){
		int remove_card;
		scanf("%d", &remove_card);
		
		root = deleteNode(root, remove_card);
		
		int ans = kthSmallest(root, K);
		printf("%d\n", ans);
		
	}
	return 0;
}
