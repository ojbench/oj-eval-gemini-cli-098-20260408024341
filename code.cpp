#include <iostream>

using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

TreeNode* insert(TreeNode* root, int val) {
    if (!root) return new TreeNode(val);
    if (val < root->val) {
        root->left = insert(root->left, val);
    } else if (val > root->val) {
        root->right = insert(root->right, val);
    }
    return root;
}

int count_nodes = 0;
int result = -1;

void reverseInorder(TreeNode* root, int cnt) {
    if (!root || count_nodes >= cnt) return;
    
    reverseInorder(root->right, cnt);
    
    count_nodes++;
    if (count_nodes == cnt) {
        result = root->val;
        return;
    }
    
    reverseInorder(root->left, cnt);
}

void freeTree(TreeNode* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    int val;
    TreeNode* root = NULL;
    for (int i = 0; i < 7; ++i) {
        if (cin >> val) {
            root = insert(root, val);
        }
    }
    int cnt;
    if (cin >> cnt) {
        reverseInorder(root, cnt);
        cout << result << endl;
    }
    freeTree(root);
    return 0;
}
