/*
 * Red-black tree. A node's colour is kept on the edge from its parent
 * (parent->childNode.color[side]); the root is black.
 */
#include "rbtree.h"
#include <stdlib.h>
#include <string.h>
#define BLACK 0
#define RED 1
#define LEFT 0
#define RIGHT 1
typedef void (*FunctionPtr)(void*);

static int side_of(const RBNode* n){
   return n->parent->childNode.child[ RIGHT ] == n;
}

static int color_of(const RBNode* n){
   return (n && n->parent) ? n->parent->childNode.color[ side_of(n) ] : BLACK;
}

static void set_color(RBNode* n,int color){
   if(n && n->parent) n->parent->childNode.color[ side_of(n) ] = (short)color;
}

static RBNode* child_of(const RBNode* n,int dir){
   return n ? n->childNode.child[ dir ] : 0;
}

/* put child under parent at side with this colour (parent 0: child becomes the root) */
static void attach(RBTree* tree,RBNode* parent,int side,RBNode* child,int color){
   if(parent){
      parent->childNode.child[ side ] = child;
      parent->childNode.color[ side ] = (short)(child ? color : BLACK);
   }
   else
      tree->root = child;
   if(child) child->parent = parent;
}

/* rotate n down towards dir; colours stay with the nodes */
static void rotate(RBTree* tree,RBNode* n,int dir){
   RBNode* up = n->childNode.child[ !dir ];
   RBNode* mid = up->childNode.child[ dir ];
   RBNode* parent = n->parent;
   int side = parent ? side_of(n) : 0;
   int n_color = color_of(n), up_color = color_of(up), mid_color = color_of(mid);
   attach(tree,parent,side,up,up_color);
   attach(tree,up,dir,n,n_color);
   attach(tree,n,!dir,mid,mid_color);
}

static RBNode* rbnode_create(RBTree* tree,const void* key,const void* data){
   RBNode* n = (RBNode*)calloc(1,sizeof(RBNode));
   n->key = tree->keysize > 0 ? memcpy(malloc(tree->keysize),key,tree->keysize) : (void*)key;
   n->data = tree->elesize > 0 ? memcpy(malloc(tree->elesize),data,tree->elesize) : (void*)data;
   return n;
}

static void rbnode_free(const RBTree* tree,RBNode* n){
   if(tree->keysize > 0) free(n->key);
   if(tree->elesize > 0) free(n->data);
   free(n);
}

static RBNode* rbtree_search_node(const RBTree* tree,const void* key){
   RBNode* n = tree->root;
   while(n){
      int cmp = tree->compare(key,n->key);
      if(!cmp) return n;
      n = n->childNode.child[ cmp>0 ];
   }
   return 0;
}

static RBNode* rbtree_end_node(RBNode* n,int dir){
   while(n && n->childNode.child[ dir ]) n = n->childNode.child[ dir ];
   return n;
}

RBTree* RBTCONV
rbtree_create(int elesize,int keysize,int(*cmp)(const void*,const void*)){
   RBTree* t = (RBTree*)calloc(1,sizeof(RBTree));
   t->elesize = elesize;
   t->keysize = keysize;
   t->compare = cmp;
   return t;
}

size_t RBTCONV
rbtree_size(const RBTree* rbtree){ return rbtree->size; }

int RBTCONV
rbtree_empty(const RBTree* rbtree){ return rbtree->size == 0; }

void* RBTCONV
rbtree_root(const RBTree* rbtree){
   return rbtree->root ? rbtree->root->data : 0;
}

void* RBTCONV
rbtree_min(const RBTree* rbtree){
   RBNode* n = rbtree_end_node(rbtree->root,LEFT);
   return n ? n->data : 0;
}

void* RBTCONV
rbtree_max(const RBTree* rbtree){
   RBNode* n = rbtree_end_node(rbtree->root,RIGHT);
   return n ? n->data : 0;
}

void* RBTCONV
rbtree_search(const RBTree* rbtree,const void* key){
   RBNode* n = rbtree_search_node(rbtree,key);
   return n ? n->data : 0;
}

void RBTCONV
rbtree_insert(RBTree* tree,const void* key,const void* value){
   RBNode* parent = 0;
   RBNode* n = tree->root;
   int side = LEFT;
   while(n){
      int cmp = tree->compare(key,n->key);
      if(!cmp) return; /* the key is already there */
      parent = n;
      side = cmp>0;
      n = n->childNode.child[ side ];
   }
   n = rbnode_create(tree,key,value);
   attach(tree,parent,side,n,RED);
   ++tree->size;
   while(n != tree->root && color_of(n->parent) == RED){
      RBNode* p = n->parent;
      RBNode* g = p->parent;
      int dir = side_of(p);
      RBNode* uncle = g->childNode.child[ !dir ];
      if(color_of(uncle) == RED){
         set_color(p,BLACK);
         set_color(uncle,BLACK);
         set_color(g,RED);
         n = g;
         continue;
      }
      if(side_of(n) != dir){
         rotate(tree,p,dir);
         n = p;
         p = n->parent;
      }
      set_color(p,BLACK);
      g->childNode.color[ dir ] = BLACK;
      rotate(tree,g,!dir);
      /* p stands where g stood; g is now its red child */
      set_color(g,RED);
   }
}

/* the place (parent, side) is one black node short: rebalance */
static void rbtree_fix_short(RBTree* tree,RBNode* parent,int side){
   while(parent){
      RBNode* node = parent->childNode.child[ side ];
      RBNode* sibling;
      if(color_of(node) == RED){
         set_color(node,BLACK);
         return;
      }
      sibling = parent->childNode.child[ !side ];
      if(color_of(sibling) == RED){
         int parent_color = color_of(parent);
         rotate(tree,parent,side);
         set_color(sibling,parent_color);
         set_color(parent,RED);
         sibling = parent->childNode.child[ !side ];
      }
      if(color_of(child_of(sibling,LEFT)) == BLACK && color_of(child_of(sibling,RIGHT)) == BLACK){
         set_color(sibling,RED);
         if(color_of(parent) == RED){
            set_color(parent,BLACK);
            return;
         }
         if(!parent->parent) return;
         side = side_of(parent);
         parent = parent->parent;
         continue;
      }
      if(color_of(child_of(sibling,!side)) == BLACK){
         RBNode* near = child_of(sibling,side);
         rotate(tree,sibling,!side);
         set_color(near,BLACK);
         set_color(sibling,RED);
         sibling = near;
      }
      {
         int parent_color = color_of(parent);
         rotate(tree,parent,side);
         set_color(sibling,parent_color);
         set_color(parent,BLACK);
         set_color(child_of(sibling,!side),BLACK);
      }
      return;
   }
}

static void rbtree_erase_node(RBTree* tree,RBNode* p){
   RBNode* child;
   RBNode* parent;
   int side,color;
   if(p->childNode.child[ LEFT ] && p->childNode.child[ RIGHT ]){
      /* swap key and data with the predecessor, which has at most one child */
      RBNode* q = rbtree_end_node(p->childNode.child[ LEFT ],RIGHT);
      void* key = p->key;
      void* data = p->data;
      p->key = q->key;
      p->data = q->data;
      q->key = key;
      q->data = data;
      p = q;
   }
   child = p->childNode.child[ LEFT ] ? p->childNode.child[ LEFT ] : p->childNode.child[ RIGHT ];
   parent = p->parent;
   side = parent ? side_of(p) : 0;
   color = color_of(p);
   attach(tree,parent,side,child,color);
   if(color == BLACK){
      /* a lone child of a black node is red: painting it black makes up the loss */
      if(!child && parent) rbtree_fix_short(tree,parent,side);
   }
   rbnode_free(tree,p);
   --tree->size;
}

void RBTCONV
rbtree_erase(RBTree* tree,const void* key){
   RBNode* p = rbtree_search_node(tree,key);
   if(p) rbtree_erase_node(tree,p);
}

void RBTCONV
rbtree_erase_min(RBTree* tree){
   if(tree->root) rbtree_erase_node(tree,rbtree_end_node(tree->root,LEFT));
}

void RBTCONV
rbtree_erase_max(RBTree* tree){
   if(tree->root) rbtree_erase_node(tree,rbtree_end_node(tree->root,RIGHT));
}

void RBTCONV
rbtree_erase_root(RBTree* tree){
   if(tree->root) rbtree_erase_node(tree,tree->root);
}

void RBTCONV
rbtree_bfs_foreach(RBTree* tree,FunctionPtr fn){
   RBNode** queue;
   size_t front = 0,back = 0;
   if(!tree->root) return;
   queue = (RBNode**)malloc(sizeof(RBNode*) * tree->size);
   queue[ back++ ] = tree->root;
   while(front != back){
      RBNode* n = queue[ front++ ];
      if(n->childNode.child[ LEFT ]) queue[ back++ ] = n->childNode.child[ LEFT ];
      if(n->childNode.child[ RIGHT ]) queue[ back++ ] = n->childNode.child[ RIGHT ];
      fn(n->data);
   }
   free(queue);
}

/* order: 0 before the children, 1 between them, 2 after them (the tree is balanced, so recursion is shallow) */
static void rbnode_walk(RBNode* n,FunctionPtr fn,int order){
   if(!n) return;
   if(order == 0) fn(n->data);
   rbnode_walk(n->childNode.child[ LEFT ],fn,order);
   if(order == 1) fn(n->data);
   rbnode_walk(n->childNode.child[ RIGHT ],fn,order);
   if(order == 2) fn(n->data);
}

void RBTCONV
rbtree_dfs_foreach(RBTree* tree,FunctionPtr fn){ rbnode_walk(tree->root,fn,0); }

void RBTCONV
rbtree_preorder(RBTree* tree,FunctionPtr fn){ rbnode_walk(tree->root,fn,0); }

void RBTCONV
rbtree_inorder(RBTree* tree,FunctionPtr fn){ rbnode_walk(tree->root,fn,1); }

void RBTCONV
rbtree_postorder(RBTree* tree,FunctionPtr fn){ rbnode_walk(tree->root,fn,2); }

static void rbnode_destroy(const RBTree* tree,RBNode* n){
   if(!n) return;
   rbnode_destroy(tree,n->childNode.child[ LEFT ]);
   rbnode_destroy(tree,n->childNode.child[ RIGHT ]);
   rbnode_free(tree,n);
}

void RBTCONV
rbtree_clear(RBTree* tree){
   rbnode_destroy(tree,tree->root);
   tree->root = 0;
   tree->size = 0;
}

void RBTCONV
rbtree_delete(RBTree* tree){
   rbtree_clear(tree);
   free(tree);
}
