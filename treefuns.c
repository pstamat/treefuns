#include <stdio.h>
#include <stdlib.h>

typedef struct tnode *Treeptr;			// All trees are considered to be search trees

typedef struct tnode {
   int value;
   Treeptr left;
   Treeptr right;
} Treenode;

typedef struct queue_tr *QueueTr;

typedef struct queue_tr {
   Treeptr tree;
   QueueTr next;
} QueueNode;

Treeptr addtree(Treeptr, int);			// Adds a new node to the tree
void pretty_print(Treeptr, int);		// Prints tree rotated 90 degrees counterclockwise
int treedepth(Treeptr);				// Computes the tree depth
void print_preorder(Treeptr);			// Prints tree nodes a la preorder
void print_inorder(Treeptr);			// Prints tree nodes a la inorder
void print_postorder(Treeptr);			// Prints tree nodes a la postorder
void print_paths(Treeptr);			// Prints all paths from root to leaves
void print_paths_recur(Treeptr, int[], int);	// Helper function for the previous one
void print_a_path(int[], int);			// Helper function for the above
int count_nodes(Treeptr);			// Counts all nodes of the tree
int count_leaves(Treeptr);			// Counts only the leaves of the tree
void print_level(Treeptr, int);			// Prints nodes at a specific level
void mirror_tree(Treeptr);			// Mirrors the tree
int treesearch(Treeptr, int);			// Searches the tree for a specific node
int treedel(Treeptr *, int);			// Deletes a node from the tree
int delmin(Treeptr *);				// Helper function for the previous one
int pathssum(Treeptr, int);			// Counts paths with a given sum
int leftmost(Treeptr);				// Prints leftmost node of the tree
int rightmost(Treeptr);				// Prints rightmost node of the tree
int lrnodes(Treeptr, int *, int *);		// Prints leftmost and rightmost nodes of the tree
void print_bfs(Treeptr);                        // Prints tree nodes a la bfs
void insert(QueueTr *, Treeptr);                // Inserts a tree at the start of a queue
Treeptr pop_last(QueueTr *);			// Pops a tree from the end of a queue

int main(int argc, char *argv[]) {
   Treeptr p;
   int val, selection, l, r;
   p = NULL;
   while (--argc) {				// Initialize tree with the arguments
      argv++;					// Otherwise, use option 1 to construct a tree
      p = addtree(p, atoi(*argv));
   }
   do {
      printf("\n");
      printf(" 1. Add a node to the tree\n");
      printf(" 2. Pretty print tree\n");
      printf(" 3. Print tree depth\n");
      printf(" 4. Print tree preorder\n");
      printf(" 5. Print tree inorder\n");
      printf(" 6. Print tree postorder\n");
      printf(" 7. Print root to leaves paths\n");
      printf(" 8. Count tree nodes\n");
      printf(" 9. Count tree leaves\n");
      printf("10. Print level\n");
      printf("11. Search for a value\n");
      printf("12. Delete a value\n");
      printf("13. Mirror tree\n");
      printf("14. Count paths with given sum\n");
      printf("15. Print leftmost node\n");
      printf("16. Print rightmost node\n");
      printf("17. Print leftmost and righmost nodes\n");
      printf("18. Print tree in bfs order\n");
      printf(" 0. Exit\n");
      printf("\n Your selection: ");
      scanf("%d", &selection);
      printf("\n");
      switch (selection) {
	 case 1:
	    printf("Give node value: ");
	    scanf("%d", &val);
            p = addtree(p, val);
	    printf("Done!\n");
	    break;
         case 2:
            pretty_print(p, 0);
            break;
         case 3:
            printf("Depth of tree is %d\n", treedepth(p));
            break;
         case 4:
            print_preorder(p);
            printf("\n");
            break;
         case 5:
            print_inorder(p);
            printf("\n");
            break;
         case 6:
            print_postorder(p);
            printf("\n");
            break;
         case 7:
            print_paths(p);
            break;
         case 8:
            printf("Total number of nodes is %d\n", count_nodes(p));
            break;
         case 9:
            printf("Total number of leaves is %d\n", count_leaves(p));
            break;
         case 10:
            printf("Give level: ");
            scanf("%d", &val);
            print_level(p, val);
            printf("\n");
            break;
         case 11:
            printf("Give value: ");
            scanf("%d", &val);
            printf("%s found\n", treesearch(p, val) ? "   " : "not");
            break;
         case 12:
            printf("Give value: ");
            scanf("%d", &val);
            printf("%s OK\n", treedel(&p, val) ? "   " : "not");
            break;
         case 13:
            mirror_tree(p);
	    printf("Done!\n");
            break;
         case 14:
            printf("Give value: ");
            scanf("%d", &val);
            printf("There are %d path(s) with sum %d\n", pathssum(p, val), val);
            break;
         case 15:
            printf("Leftmost node is %d\n", leftmost(p));
            break;
         case 16:
            printf("Rightmost node is %d\n", rightmost(p));
            break;
         case 17:
            if (lrnodes(p, &l, &r)) {
               printf("Leftmost node is %d\n", l);
               printf("Rightmost node is %d\n", r);
            }
            break;
         case 18:
            print_bfs(p);
            printf("\n");
            break;
       }
   } while (selection != 0);
   return 0;
}

Treeptr addtree(Treeptr p, int val) {
   if (p == NULL) {
      p = malloc(sizeof(Treenode));
      p->value = val;
      p->left = NULL;
      p->right = NULL;
   }
   else if (val < p->value)
      p->left = addtree(p->left, val);
   else if (val > p->value)
      p->right = addtree(p->right, val);
   return p;
}

void pretty_print(Treeptr p, int ident) {
   int i;
   if (p != NULL) {
      pretty_print(p->right, ident+4);
      for (i=0 ; i<ident ; i++)
         printf(" ");
      printf("%d\n", p->value);
      pretty_print(p->left, ident+4);
   }
}

int treedepth(Treeptr p) {
   int n1, n2;
   if (p == NULL)
      return -1;
   n1 = treedepth(p->left);
   n2 = treedepth(p->right);
   return (n1 > n2) ? n1+1 : n2+1;
}

void print_preorder(Treeptr p) {
   if (p != NULL) {
      printf("%d ", p->value);
      print_preorder(p->left);
      print_preorder(p->right);
   }
}

void print_inorder(Treeptr p) {
   if (p != NULL) {
      print_inorder(p->left);
      printf("%d ", p->value);
      print_inorder(p->right);
   }
}

void print_postorder(Treeptr p) {
   if (p != NULL) {
      print_postorder(p->left);
      print_postorder(p->right);
      printf("%d ", p->value);
   }
}

void print_paths(Treeptr p) {
   int path[1000];
   print_paths_recur(p, path, 0);
}

void print_paths_recur(Treeptr p, int path[], int length) {
   if (p != NULL) {
      path[length] = p->value;
      length++;
      if (p->left == NULL && p->right == NULL)
         print_a_path(path, length);
      else {
         print_paths_recur(p->left, path, length);
         print_paths_recur(p->right, path, length);
      }
   }
}

void print_a_path(int path[], int length) {
   int i;
   for (i = 0 ; i < length ; i++)
      printf("%d ", path[i]);
   printf("\n");
}

int count_nodes(Treeptr p) {
   if (p == NULL)
      return 0;
   return count_nodes(p->left) + count_nodes(p->right) + 1;
}

int count_leaves(Treeptr p) {
   if (p == NULL)
      return 0;
   if (p->left == NULL && p->right == NULL)
      return 1;
   return count_leaves(p->left) + count_leaves(p->right);
}

void print_level(Treeptr p, int depth) {
   if (p == NULL)
      return;
   if (depth == 1) {
      printf("%d ", p->value);
      return;
   }
   print_level(p->left, depth-1);
   print_level(p->right, depth-1);
}

void mirror_tree(Treeptr p) {
   Treeptr temp;
   if (p != NULL) {
      mirror_tree(p->left);
      mirror_tree(p->right);
      temp = p->left;
      p->left = p->right;
      p->right = temp;
   }
}

int treesearch(Treeptr p, int val) {
   if (p == NULL)
      return 0;
   if (val == p->value)
      return 1;
   else if (val < p->value)
      return treesearch(p->left, val);
   else
      return treesearch(p->right, val);
}

int treedel(Treeptr *pp, int val) {
   int minv;
   if (*pp == NULL)
      return 0;
   if (val == (*pp)->value) {
      if ((*pp)->left == NULL)
         (*pp) = (*pp)->right;
      else if ((*pp)->right == NULL)
         (*pp) = (*pp)->left;
      else {
         minv = delmin(&((*pp)->right));
         (*pp)->value = minv;
      }
      return 1;
   }
   else if (val < (*pp)->value)
      return treedel(&((*pp)->left), val);
   else
      return treedel(&((*pp)->right), val);
}

int delmin(Treeptr *pp) {
   int val;
   Treeptr temp;
   if ((*pp)->left == NULL) {
      val = (*pp)->value;
      temp = (*pp)->right;
      free(*pp);
      *pp = temp;
      return val;
   }
   else
      return delmin(&((*pp)->left));
}

int pathssum(Treeptr p, int sum) {
   if (p == NULL)
      return (sum == 0);
   sum = sum - p->value;
   if (p->left == NULL && p->right == NULL)
      return (sum == 0);
   if (p->left == NULL)
      return pathssum(p->right, sum);
   if (p->right == NULL)
      return pathssum(p->left, sum);
   return (pathssum(p->left, sum) + pathssum(p->right, sum));
}

int leftmost(Treeptr p) {
   if (p->left == NULL)
      return p->value;
   return leftmost(p->left);
}

int rightmost(Treeptr p) {
   if (p->right == NULL)
      return p->value;
   return rightmost(p->right);
}

int lrnodes(Treeptr p, int *lp, int *rp) {
   if (p == NULL)
      return 0;
   *lp = leftmost(p);
   *rp = rightmost(p);
   return 1;
}

void print_bfs(Treeptr p) {
   QueueTr worklist = NULL;
   Treeptr tmp;
   insert(&worklist, p);
   while (worklist) {
      tmp = pop_last(&worklist);
      printf("%d ", tmp->value);
      if (tmp->left)
         insert(&worklist, tmp->left);
      if (tmp->right)
         insert(&worklist, tmp->right);
   }
}

void insert(QueueTr *queue, Treeptr p) {
   QueueTr current =  *queue;
   QueueTr new = malloc(sizeof(QueueNode));
   new->tree = p;
   new->next = current;
   *queue = new;
}

Treeptr pop_last(QueueTr *queue) {
   Treeptr ret;
   while ((*queue)->next != NULL) {
      queue = &((*queue)->next);
   }
   ret = (*queue)->tree;
   *queue = NULL;
   free(*queue);
   return ret;
}
