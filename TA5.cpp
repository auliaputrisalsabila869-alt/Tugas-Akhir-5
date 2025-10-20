#include <iostream>
using namespace std;

struct Node {
    int nilai;
    Node* left;
    Node* right;
    Node(int n) : nilai(n), left(nullptr), right(nullptr) {}
};

Node* insertNode(Node* root, int n) {
    if (!root) return new Node(n);
    if (n < root->nilai) root->left = insertNode(root->left, n);
    else if (n > root->nilai) root->right = insertNode(root->right, n);
    return root;
}

bool searchNode(Node* root, int n) {
    if (!root) return false;
    if (root->nilai == n) return true;
    return (n < root->nilai) ? searchNode(root->left, n) : searchNode(root->right, n);
}

Node* findMin(Node* root) {
    while (root && root->left) root = root->left;
    return root;
}

Node* deleteNode(Node* root, int n) {
    if (!root) return nullptr;
    if (n < root->nilai) root->left = deleteNode(root->left, n);
    else if (n > root->nilai) root->right = deleteNode(root->right, n);
    else {
        if (!root->left) { Node* temp = root->right; delete root; return temp; }
        else if (!root->right) { Node* temp = root->left; delete root; return temp; }
        Node* temp = findMin(root->right);
        root->nilai = temp->nilai;
        root->right = deleteNode(root->right, temp->nilai);
    }
    return root;
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->nilai << " ";
    inorder(root->right);
}

int main() {
    Node* root = nullptr;
    int pilih, nilai;
    do {
        cout << "\n=== SISTEM NILAI SISWA (BST) ===\n";
        cout << "1. Tambah nilai\n2. Hapus nilai\n3. Cari nilai\n4. Tampilkan urut (Inorder)\n5. Keluar\n";
        cout << "Pilih: "; cin >> pilih;
        if (pilih == 1) {
            cout << "Masukkan nilai: "; cin >> nilai;
            root = insertNode(root, nilai);
        } else if (pilih == 2) {
            cout << "Nilai yang ingin dihapus: "; cin >> nilai;
            root = deleteNode(root, nilai);
        } else if (pilih == 3) {
            cout << "Cari nilai: "; cin >> nilai;
            cout << (searchNode(root, nilai) ? "Nilai ditemukan!\n" : "Nilai tidak ada.\n");
        } else if (pilih == 4) {
            cout << "Nilai terurut (Inorder): ";
            inorder(root); cout << endl;
        }
    } while (pilih != 5);
    cout << "Program selesai.\n";
    return 0;
}
