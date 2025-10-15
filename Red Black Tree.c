/*
   Name: Michail Papageorgiou
   AM: 7110132300201
   Project 2
*/

#include <stdio.h>
#include <stdlib.h>

// Define the clear command based on the operating system
#ifdef _WIN32
    #define CLEAR_COMMAND "cls"    // Windows command to clear the screen
#else
    #define CLEAR_COMMAND "clear"  // Linux/Unix command to clear the screen
#endif

// Define the structure 
typedef struct str* strPtr;
struct str {
	int color; // 1 for black,0 for red
	int key; 
	strPtr left; //The element on the left
	strPtr right; //The element on the right
	strPtr parent; //The parent element
} typedef str;

strPtr nil; //Create leaf
strPtr root; //Create root


int main (void){
	
	nil = (strPtr) malloc(sizeof(str)); //Create leaf
	root = (strPtr) malloc(sizeof(str)); //Create root	
	
	//Initialization of the values of nil
	nil->color = 1; //Always black
	nil->key = NULL;
	nil->left = NULL;
	nil->parent = nil;
	nil->right = NULL;
	
	//Initialization of the values of root
	root->color = 1; //Always black
	root->key = NULL;
	root->left = nil; 
	root->parent = nil;
	root->right = nil;
	
	char choice = 'n';	
	root = nil; //At the begging the root indicates to the leaf
	int zKey; // The key of the element that we will instert
	
	// Main loop to process user input
    while (choice != 'q') {
        // Display menu
        printf("\nPlease make a choice:\n\n");
        printf("- Type 'i' to insert a new element.\n");
        printf("- Type 'p' to print the red black tree.\n");
        printf("- Type 'd' to delete an element.\n");
        printf("- Type 'r' to insert 20 random elements.\n");
        printf("- Type 'q' to quit.\n");
        printf("\nNote: Invalid input will be ignored (previous action remains 'n').\n");
        printf("\nPrevious Action: %c\n", choice);

        if (choice != 'q') {
            printf("New Action: ");
            fflush(stdin);  // Clear the input buffer
            choice = getchar();
            getchar();      // Discard the newline character

            system(CLEAR_COMMAND); // Clear the console

            // Handle user choice
            if (choice == 'q') {
                printf("\nQUIT\n");
            } 
            else if (choice == 'd') {
                printf("\nDELETE\n");
                delet(); // Call delete function
            } 
            else if (choice == 'i') {
                printf("\nINSERT\n");
				printf("\nInsert the value of the new element.\n");
    			fflush(stdin);  // Clear the input buffer
    			scanf("%d", &zKey);
                insert(zKey); // Call insert function
            } 
            else if (choice == 'p') {
                printf("\nPRINT\n");
                print(root); // Call print function
            } 
            else if (choice == 'r') {
                printf("\nRANDOM\n");
                random(); // Call random function
            } 
            else {
                choice = 'n'; // No valid action
                printf("\nInvalid choice.\n");
            }
        }
    }
    return 0;
}

void insert(int zKey){

	strPtr y = (strPtr) malloc(sizeof(str)); 
	strPtr x = (strPtr) malloc(sizeof(str));
	strPtr z = (strPtr) malloc(sizeof(str)); //The new element
	
	z->key = zKey;
	
	y = nil; 
	x = root;
	
	while (x != nil){
		y = x;
		if (z->key < x->key){
			x = x->left;	
		} else{
			x = x->right;
		}
	}
	
	z->parent = y;
	if (y == nil){
		root = z;
	}else if (z->key < y->key){
		y->left = z;
	}else {
		y->right = z;
	}
	z->left = nil; 
	z->right = nil;
	z->color = 0; //Red
	insertFixup(&z);
	//free(x);
	//free(y);
	return;
}

void insertFixup(strPtr z){
	strPtr y = (strPtr) malloc(sizeof(str)); 
	while(z->parent->color == 0){
		if (z->parent == z->parent->parent->left){
			y = z->parent->parent->right;
			if(y->color == 0){
				z->parent->color = 1;
				y->color = 1;
				z->parent->parent->color = 0;
				z = z->parent->parent;
			}else if (z == z->parent->right){
				z = z->parent;
				leftRotate(&z);
				z->parent->color = 1;
				z->parent->parent->color = 0;
				rightRotate(z->parent->parent);					
			}
		}else{
			y = z->parent->parent->left;
			if(y->color == 0){
				z->parent->color = 1;
				y->color = 1;
				z->parent->parent->color = 0;
				z = z->parent->parent;
			}else if (z == z->parent->left){
				z = z->parent;
				rightRotate(&z);
				z->parent->color = 1;
				z->parent->parent->color = 0;
				leftRotate(z->parent->parent);					
			}
		}	
	}
	return;
}

void leftRotate(strPtr x){
		strPtr y = (strPtr) malloc(sizeof(str));
		y = x->right;
		x->right = y->left;
		if (y->left != nil){
			y->left->parent = x;
		}
		y->parent = x->parent;
		if(x->parent == nil){
			root = y;
		}else if (x == x->parent->left){
			x->parent->left = y;
		}else{
			x->parent->right = y;
		}
		y->left = x ;
		x->parent = y;
		//free(y);
		return;
}

void rightRotate(strPtr x){
		strPtr y = (strPtr) malloc(sizeof(str));
		y = x->left;
		x->left = y->right ;
		if (y->right != nil){
			y->right->parent = x;
		}
		y->parent = x->parent;
		if(x->parent == nil){
			root = y;
		}else if (x == x->parent->right){
			x->parent->right = y;
		}else{
			x->parent->left = y;
		}
		y->right = x ;
		x->parent = y;
		//free(y);
		return;
}

//Random inserts 20 elements in the red-black tree 
void random(){
	int randomNumber;
	int i;
	for (i = 0 ; i < 20 ; i++){
	   randomNumber = rand() % 1000 + 1; //A random number between 1 and 1000
	   insert(randomNumber);
	}
	return;
}


void print(strPtr x) {
    if (x == nil) return;
    safePrint(x->left);
    printf("%d(%c) ", x->key, (x->color == 1 ? 'B' : 'R'));
    safePrint(x->right);
    return;
}

void safePrint(strPtr x) {
    if (x == nil) return;
    safePrint(x->left);
    printf("%d(%c) ", x->key, (x->color == 1 ? 'B' : 'R'));
    safePrint(x->right);
}

void delet(void){
	return;
}

