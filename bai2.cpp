#include <iostream>
#include <string>
using namespace std;

struct Node {
    int index;          
    string title;       
    Node* left;
    Node* right;

    Node(int i, string t) {
        index = i;
        title = t;
        left = right = NULL;
    }
};

// KIỂM TRA HAI CÂY CÓ GIỐNG NHAU KHÔNG
bool isCopy(Node* t1, Node* t2) {
    if (t1 == NULL && t2 == NULL)
        return true;
    if (t1 == NULL || t2 == NULL)
        return false;
    if (t1->index != t2->index || t1->title != t2->title)
        return false;
    return isCopy(t1->left, t2->left) &&
           isCopy(t1->right, t2->right);
}

// TẠO CÂY SÁCH MẪU 1
Node* createBook1() {
    Node* root = new Node(1, "Chapter 1");

    root->left  = new Node(1, "Section 1.1");
    root->right = new Node(2, "Section 1.2");

    root->left->left  = new Node(1, "Subsection 1.1.1");
    root->left->right = new Node(2, "Subsection 1.1.2");

    return root;
}

// TẠO CÂY SÁCH MẪU 2
Node* createBook2() {
    Node* root = new Node(1, "Chapter 1");

    root->left  = new Node(1, "Section 1.1");
    root->right = new Node(2, "Section 1.2");

    root->left->left  = new Node(1, "Subsection 1.1.1");
    root->left->right = new Node(2, "Subsection 1.1.2");

    return root;
}

int main() {
    Node* book1 = createBook1();
    Node* book2 = createBook2();

    if (isCopy(book1, book2))
        cout << "Hai cuon sach la BAN COPY cua nhau" << endl;
    else
        cout << "Hai cuon sach KHONG giong nhau" << endl;

    return 0;
}
