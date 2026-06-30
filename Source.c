#include <stdio.h>
#include <stdlib.h>

// Перечисление для цветов узлов
typedef enum { RED, BLACK } Color;

// Структура узла дерева
typedef struct Node {
    int data;
    Color color;
    struct Node* left, * right, * parent;
} Node;

// Глобальный фиктивный узел для листьев (T.nil в теории)
Node* NIL;

// Функция для создания нового узла
Node* create_node(int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = data;
    node->color = RED; // Новые узлы всегда изначально КРАСНЫЕ
    node->left = NIL;
    node->right = NIL;
    node->parent = NIL;
    return node;
}

// Левый поворот вокруг узла x
void left_rotate(Node** root, Node* x) {
    Node* y = x->right;
    x->right = y->left;

    if (y->left != NIL) {
        y->left->parent = x;
    }

    y->parent = x->parent;

    if (x->parent == NIL) {
        *root = y;
    }
    else if (x == x->parent->left) {
        x->parent->left = y;
    }
    else {
        x->parent->right = y;
    }

    y->left = x;
    x->parent = y;
}

// Правый поворот вокруг узла x
void right_rotate(Node** root, Node* x) {
    Node* y = x->left;
    x->left = y->right;

    if (y->right != NIL) {
        y->right->parent = x;
    }

    y->parent = x->parent;

    if (x->parent == NIL) {
        *root = y;
    }
    else if (x == x->parent->right) {
        x->parent->right = y;
    }
    else {
        x->parent->left = y;
    }

    y->right = x;
    x->parent = y;
}

// Балансировка дерева после вставки нового узла k
void fix_insert(Node** root, Node* k) {
    Node* u; // Дядя узла k

    while (k->parent->color == RED) {
        if (k->parent == k->parent->parent->right) {
            u = k->parent->parent->left; // Дядя слева

            // Случай 1: Дядя КРАСНЫЙ -> просто перекрашиваем
            if (u->color == RED) {
                u->color = BLACK;
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                k = k->parent->parent; // Поднимаемся выше
            }
            else {
                // Случай 2: Дядя ЧЁРНЫЙ, а k образует "зигзаг" -> левый поворот
                if (k == k->parent->left) {
                    k = k->parent;
                    right_rotate(root, k);
                }
                // Случай 3: Дядя ЧЁРНЫЙ, линии прямые -> правый поворот и перекраска
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                left_rotate(root, k->parent->parent);
            }
        }
        else {
            u = k->parent->parent->right; // Дядя справа

            // Случай 1: Дядя КРАСНЫЙ -> перекраска
            if (u->color == RED) {
                u->color = BLACK;
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                k = k->parent->parent;
            }
            else {
                // Случай 2: Дядя ЧЁРНЫЙ, "зигзаг" -> правый поворот
                if (k == k->parent->right) {
                    k = k->parent;
                    left_rotate(root, k);
                }
                // Случай 3: Дядя ЧЁРНЫЙ, прямая линия -> левый поворот и перекраска
                k->parent->color = BLACK;
                k->parent->parent->color = RED;
                right_rotate(root, k->parent->parent);
            }
        }
        if (k == *root) break;
    }
    (*root)->color = BLACK; // Корень всегда ЧЁРНЫЙ
}

// Вставка нового значения в дерево
void insert(Node** root, int data) {
    Node* node = create_node(data);
    Node* y = NIL;
    Node* x = *root;

    // Обычный поиск места в двоичном дереве поиска
    while (x != NIL) {
        y = x;
        if (node->data < x->data) {
            x = x->left;
        }
        else {
            x = x->right;
        }
    }

    node->parent = y;
    if (y == NIL) {
        *root = node; // Дерево было пустым
    }
    else if (node->data < y->data) {
        y->left = node;
    }
    else {
        y->right = node;
    }

    // Если новый узел стал корнем, балансировка не нужна, только цвет
    if (node->parent == NIL) {
        node->color = BLACK;
        return;
    }

    // Если дедушки нет, балансировка тоже не нужна
    if (node->parent->parent == NIL) {
        return;
    }

    // Запускаем исправление нарушенных свойств красно-чёрного дерева
    fix_insert(root, node);
}

// Симметричный обход для вывода дерева (In-order)
void print_tree(Node* root) {
    if (root != NIL) {
        print_tree(root->left);
        printf("%d(%s) ", root->data, root->color == RED ? "Red" : "Black");
        print_tree(root->right);
    }
}


void free_node(Node* node) {
    if (node != NIL) {
        free(node);
    }
}
// Освобождение памяти (Постфиксный обход)
void free_tree(Node* root) {
    if (root != NIL) {
        free_tree(root->left);
        free_tree(root->right);
        free_node(root);
    }
}
Node* search(Node* root, int key) {
    // Идем по дереву, пока не дойдем до NIL или не найдем ключ
    while (root != NIL && key != root->data) {
        if (key < root->data) {
            root = root->left;
        }
        else {
            root = root->right;
        }
    }
    return root; // Вернет либо найденный узел, либо NIL
}
// Вспомогательная функция для замены поддерева u на поддерево v
void rb_transplant(Node** root, Node* u, Node* v) {
    if (u->parent == NIL) {
        *root = v;
    }
    else if (u == u->parent->left) {
        u->parent->left = v;
    }
    else {
        u->parent->right = v;
    }
    v->parent = u->parent;
}

// Поиск узла с минимальным значением в поддереве (нужен для удаления)
Node* minimum(Node* node) {
    while (node->left != NIL) {
        node = node->left;
    }
    return node;
}

// Балансировка дерева после удаления чёрного узла
void fix_delete(Node** root, Node* x) {
    Node* s; // Брат узла x
    while (x != *root && x->color == BLACK) {
        if (x == x->parent->left) {
            s = x->parent->right; // Наш брат справа

            // Случай 1: Брат КРАСНЫЙ
            if (s->color == RED) {
                s->color = BLACK;
                x->parent->color = RED;
                left_rotate(root, x->parent);
                s = x->parent->right;
            }

            // Случай 2: Брат ЧЁРНЫЙ, и оба его ребенка ЧЁРНЫЕ
            if (s->left->color == BLACK && s->right->color == BLACK) {
                s->color = RED;
                x = x->parent; // Переносим проблему на уровень выше
            }
            else {
                // Случай 3: Брат ЧЁРНЫЙ, его правый ребенок ЧЁРНЫЙ, а левый КРАСНЫЙ
                if (s->right->color == BLACK) {
                    s->left->color = BLACK;
                    s->color = RED;
                    right_rotate(root, s);
                    s = x->parent->right;
                }
                // Случай 4: Брат ЧЁРНЫЙ, его правый ребенок КРАСНЫЙ
                s->color = x->parent->color;
                x->parent->color = BLACK;
                s->right->color = BLACK;
                left_rotate(root, x->parent);
                x = *root; // Балансировка завершена
            }
        }
        else {
            // Зеркальный код для ситуации, когда x является правым ребенком
            s = x->parent->left; // Наш брат слева

            // Случай 1
            if (s->color == RED) {
                s->color = BLACK;
                x->parent->color = RED;
                right_rotate(root, x->parent);
                s = x->parent->left;
            }

            // Случай 2
            if (s->left->color == BLACK && s->right->color == BLACK) {
                s->color = RED;
                x = x->parent;
            }
            else {
                // Случай 3
                if (s->left->color == BLACK) {
                    s->right->color = BLACK;
                    s->color = RED;
                    left_rotate(root, s);
                    s = x->parent->left;
                }
                // Случай 4
                s->color = x->parent->color;
                x->parent->color = BLACK;
                s->left->color = BLACK;
                right_rotate(root, x->parent);
                x = *root;
            }
        }
    }
    x->color = BLACK;
}

// Главная функция удаления узла z из дерева
void delete_node(Node** root, Node* z) {
    if (z == NIL) return; // Если узел не найден, ничего не делаем

    Node* x;
    Node* y = z;
    Color original_color = y->color;

    if (z->left == NIL) {
        x = z->right;
        rb_transplant(root, z, z->right);
    }
    else if (z->right == NIL) {
        x = z->left;
        rb_transplant(root, z, z->left);
    }
    else {
        // Если у узла два ребенка, ищем преемника (минимальный в правом поддереве)
        y = minimum(z->right);
        original_color = y->color;
        x = y->right;

        if (y->parent == z) {
            x->parent = y;
        }
        else {
            rb_transplant(root, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }

        rb_transplant(root, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    free(z); // Удаляем сам узел из памяти

    // Если мы уничтожили или переместили ЧЁРНЫЙ узел, дерево разбалансировалось
    if (original_color == BLACK) {
        fix_delete(root, x);
    }
}

int main() {
    // Инициализация фиктивного листа
    NIL = (Node*)malloc(sizeof(Node));
    NIL->color = BLACK;
    NIL->left = NIL->right = NIL->parent = NULL;
    Node* root = NIL;

    // 1. Наполняем дерево
    int data[] = { 10, 20, 30, 40, 50, 25 };
    int n = sizeof(data) / sizeof(data[0]);
    for (int i = 0; i < n; i++) insert(&root, data[i]);

    printf("tree we have (In-order): \n");
    print_tree(root);
    printf("\n\n");

    // 2. Тестируем ПОИСК
    int target = 30;
    Node* found = search(root, target);
    if (found != NIL) {
        printf("node %d found! color : %s\n\n", found->data, found->color == RED ? "RED" : "BLACK");
    }
    else {
        printf("node %d not found...\n\n", target);
    }

    // 3. Тестируем УДАЛЕНИЕ
    printf("delete node 30...\n");
    delete_node(&root, found);

    printf("tree we have (In-order): \n");
    print_tree(root);
    printf("\n");

    // Очистка
    free_tree(root);
    free(NIL);
    return 0;
}

