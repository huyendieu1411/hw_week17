#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Node {
    int id;                    
    string title;               
    int pageStart;             
    int pageEnd;                
    vector<Node*> children;     

    Node(int _id, string _title, int _ps, int _pe) {
        id = _id;
        title = _title;
        pageStart = _ps;
        pageEnd = _pe;
    }
};

// 1. ĐẾM SỐ CHƯƠNG
int countChapters(Node* book) {
    return book->children.size();
}

// 2. TÌM CHƯƠNG DÀI NHẤT
Node* longestChapter(Node* book) {
    Node* res = nullptr;
    int maxLen = -1;

    for (Node* chap : book->children) {
        int len = chap->pageEnd - chap->pageStart + 1;
        if (len > maxLen) {
            maxLen = len;
            res = chap;
        }
    }
    return res;
}

// 3. TÌM & XÓA MỘT MỤC
bool deleteNode(Node* parent, int targetId) {
    for (int i = 0; i < parent->children.size(); i++) {
        Node* child = parent->children[i];

        if (child->id == targetId) {
            int removedPages =
                child->pageEnd - child->pageStart + 1;

            parent->children.erase(parent->children.begin() + i);
            parent->pageEnd -= removedPages;
            return true;
        }

        if (deleteNode(child, targetId)) {
            parent->pageEnd =
                parent->children.back()->pageEnd;
            return true;
        }
    }
    return false;
}

// 4. TÌM CHƯƠNG THEO ID
Node* findChapter(Node* book, int chapId) {
    for (Node* chap : book->children) {
        if (chap->id == chapId)
            return chap;
    }
    return nullptr;
}

// IN ĐỀ MỤC (DFS)
void printOutline(Node* node, int level = 0) {
    for (int i = 0; i < level; i++)
        cout << "  ";
    cout << "- " << node->title
         << " (" << node->pageStart
         << "-" << node->pageEnd << ")\n";

    for (Node* c : node->children)
        printOutline(c, level + 1);
}

int main() {
    // TẠO SÁCH
    Node* book = new Node(0, "DATA STRUCTURES", 1, 300);

    // TẠO CHƯƠNG
    Node* ch1 = new Node(1, "Chapter 1", 1, 80);
    Node* ch2 = new Node(2, "Chapter 2", 81, 200);
    Node* ch3 = new Node(3, "Chapter 3", 201, 300);

    // TẠO MỤC
    ch1->children.push_back(new Node(11, "Section 1.1", 1, 30));
    ch1->children.push_back(new Node(12, "Section 1.2", 31, 80));

    ch2->children.push_back(new Node(21, "Section 2.1", 81, 120));
    ch2->children.push_back(new Node(22, "Section 2.2", 121, 200));

    // GẮN CHƯƠNG VÀO SÁCH
    book->children.push_back(ch1);
    book->children.push_back(ch2);
    book->children.push_back(ch3);

    cout << "So chuong cua sach: "
         << countChapters(book) << endl;

    Node* longest = longestChapter(book);
    cout << "Chuong dai nhat: "
         << longest->title << endl;

    cout << "\nXoa muc Section 2.1\n";
    deleteNode(book, 21);

    cout << "\nDe muc cua Chapter 1:\n";
    Node* chap = findChapter(book, 1);
    if (chap)
        printOutline(chap);

    return 0;
}
