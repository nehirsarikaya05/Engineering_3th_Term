#include <stdio.h>
#include <stdlib.h>
/// RED or BLACK  (1)
/// ROOT is BLACK (2)
/// LEAF is BLACK (3)
/// RED'S CHILDS ARE BLACK (4)
/// BLACK COUNT IS SAME FOR PATHS (5)
/// BALANCED 

enum Colour {RED, BLACK};

struct node{
  int data;
  struct node *parent;
  struct node *left;
  struct node *right;
  enum Colour colour;
};
////////  HELPERS //////
struct node *grand_mama(struct node *n);
struct node *aunt(struct node *n);
struct node *sister(struct node *n);

struct node *insert(struct node *root, int val);
void display(struct node **root, int depth);
void case1(struct node *n);
void case2(struct node *n);
void case3(struct node *n);
void case4(struct node *n);
void case5(struct node *n);

int main (void){
  struct node *main = NULL;
  main = insert(main, 10);
  main = insert(main, 3);
  main = insert(main, 17);
  main = insert(main, 8);
  main = insert(main, 14);
  main = insert(main, 19);
  main = insert(main, 2);
  main = insert(main, 16);
  display(&main, 0);
}

struct node *insert(struct node *root, int val){
  struct node *new = malloc(sizeof(struct node));
  new -> data = val;
  new -> left = NULL;
  new -> right = NULL;
  new -> parent = NULL;
  new -> colour = RED;
  if (root == NULL){
    root = new;
    case1(new); // renk tayini
    return root;
  }
  else{
    struct node *current = root;
    struct node *back = current;
    while (current != NULL){
      back = current;
      if (val >= current -> data){
        current = current -> right;
      }
      else{
        current = current -> left;
      }
    }
    if (current == NULL && val >= back -> data){
      back -> right = new;
      new -> parent = back;
      case1(new);
      return root;
    }
    else if (current == NULL && val < back -> data){
      back -> left = new;
      new -> parent = back;
      case1(new);
      return root;
    }
  }
}

void display(struct node **root, int depth){
  if (*root == NULL){
    return;
  }
  else{
    display(&((*root) -> right), depth + 1);
    for (int i = 0; i < depth * 3; i++){
      printf(" ");
    }
    if ((*root) -> colour == 0){
      printf("🟥");
    }
    else{
      printf("⬛");
    }
    printf("%d\n\n", (*root)->data);
    display(&((*root) -> left), depth + 1);
  }
}

void case1(struct node *n){
  if (n -> parent == NULL){
    n -> colour = BLACK;
  }
  else{
    case2(n);
  }
}

void case2(struct node *n){
  /// insert edilmiştir, root değildir ve kırmızıdır
  /// ELİMDE KIRMIZI ÇOCUK VAR VE ATASI SİYAH OLMAK ZORUNDA
  if (n -> parent -> colour == BLACK){
    return;
  }
  else{
    case3(n);
  }
}

void case3(struct node *n){
  /// ben insert edildim ben root değilim
  /// ben kırmızıyım
  /// benim annem kırmızı
  /// bakalım teyzem ne renk
  /// o da kırmızıysa kesin anneannem siyahtır
  /// ama sorun var ben siyah olmalıyım annem kırmızıyken 
  /// ben kırmızı olamam ... geçmiş olsun
  /// black height bozuldu, sen kırmızı annen kırmızı 
  /// teyzen kırmızıysa ancak onları siyah, neneni kırmızı
  /// yaparsan black height korunur....
  struct node *a = aunt(n);
  struct node *g = grand_mama(n);
  if (a != NULL && a -> colour == RED){
    a -> colour = BLACK;
    n -> parent -> colour = BLACK;
    g -> colour = RED;
    /// ya g nin parentı kırmızıysa...
    /// g'yi en başa yollaman lazım
    case1(g);
  }
  else{
    /// teyzem kırmızı değil
    /// case4'e pasladık
    case4(n);
  }
}

void case4(struct node *n){
  /// ben kırmızıyım annem kırmızı
  /// teyzem siyah ya da null
  /// zikzak nedir ... ???? rotasyon nedir ???
  /// ben diyelim annemin sağındayım annemden büyüğüm
  /// ancak annem anneannemin solunda yani ondan küçük
  /// nenem(siyah) zinciri gezdik çünkü
 /// nenem (siyah) 19 > ben (kırmızı) 17 > annem (kırmızı) 12
 /// yani zikzak bu işte 19 un solu 12 sağı 17
 /// önce düzleştiriyoruz... sorgulama düzleştir
 /// çünkü black heighti bozmadan rotasyonu CASE5'e paslicaz
 /// ama case4 bunu yapar işte burayı kavra
 //// ANAN SEN NENEN ZIKZAKSINIZ DUZLEŞTIR
 /// düzlediğin gibi leaf durumundaki elemanı 
 //// yani anneni CASE5'e götürüver
  struct node *g = grand_mama(n);
  struct node *mama = n -> parent;
  if (g -> left == mama && mama -> right == n){
    /// benim sol çocukları annem devralıyor
    mama -> right = n -> left;
    if (n -> left != NULL){
      n -> left -> parent = mama;
    }
    n -> left = mama;
    g -> left = n;
    n -> parent = g;
    mama -> parent = n;
    case5(mama);
  }
  else if(g -> right == mama && mama -> left == n){
  ///// çizcez mecbur kafa salça oldu
  //////           ⬛  NENEM 28
  //////              🟥 ANNEM 32
  /////          🟥 BEN 30 ⬜ fucking others41
  /////    ⬜ fo29 ⬜ fo31
  /////    yeni durumda NOLCAK ????????
  /////
  /////    ⬛   NENEM 28
  /////       🟥 BEN 30 
  /////  ⬜ fo29 🟥 ANNEM 32
  /////      ⬜ fo31 ⬜ fo41
  //// ÖZET benim solum hala benim solum
  //// annemin sağı hala annemin sağı
  //// ama benim sağım artık annemin solu
  //// çünkü benim sağım artık annem... 
    mama -> left = n -> right;
    if (n -> right != NULL){
    /// napalım çocukları öksüz mü bırakalım....
      n -> right -> parent = mama; ///fo31 taşındı
    }
    n -> parent = g;
    n -> right = mama;
    g -> right = n;
    mama -> parent = n;
    case5(mama);
  }
  else {
  /// zaten düzmüş mk
    case5(n);
  }
}

void case5(struct node *n){
  //// buraya geldiysek dümdüzüz haa
  struct node *g = grand_mama(n);
  struct node *mama = n -> parent;
  if (g -> right == mama && mama -> right == n){
  ////    ⬛   NENEM 28
  /////       🟥 NEW MAMA 30 
  /////  ⬜ fo29 🟥 NEW BEN 32
  /////      ⬜ fo31 ⬜ fo41
  ///// NOLACAK LANNNN
  ////       ⬛ NEW MAMA (old me) 30 
  /////   🟥NENEM28 🟥 NEW BEN 32 (old mama)
  ////      ⬜fo29⬜ fo31 ⬜ fo41
    g->right = mama->left;
    if (mama -> left != NULL){
      mama -> left -> parent = g;
    }
    mama -> parent = g -> parent; /// ataları unutma
    if (g -> parent == NULL){
      
    }
  }

}

struct node *grand_mama(struct node *n){
  if (n != NULL && n->parent != NULL){
    return n->parent->parent;
  }
  return NULL;
}

struct node *aunt(struct node *n){
  struct node *g = grand_mama(n);
  if (g == NULL){
    return NULL;
  }
  else{
    if (n->parent == g -> left){
      return g->right;
    }
    else if( n->parent == g -> right){
      return g -> left;
    }
  }
}

struct node *sister(struct node *n){
  if (n != NULL && n->parent != NULL){
    if (n -> parent -> right == n){
      return n -> parent -> left;
    }
    else if (n -> parent -> left == n){
      return n -> parent -> right;
    }
  }
}
