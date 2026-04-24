#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct Node {
    int left;
    int right;
    int depth;
};

vector<Node> tree;
int n;

void calculateDepths() {
    queue<int> q;
    q.push(1);
    tree[1].depth = 1;
    
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        
        if (tree[curr].left != -1) {
            tree[tree[curr].left].depth = tree[curr].depth + 1;
            q.push(tree[curr].left);
        }
        if (tree[curr].right != -1) {
            tree[tree[curr].right].depth = tree[curr].depth + 1;
            q.push(tree[curr].right);
        }
    }
}

void swapNodes(int k) {
    for (int i = 1; i <= n; i++) {
        if (tree[i].depth % k == 0) {
            swap(tree[i].left, tree[i].right);
        }
    }
}

void inorderTraversal(int node) {
    if (node == -1) return;
    
    inorderTraversal(tree[node].left);
    cout << node << " ";
    inorderTraversal(tree[node].right);
}

int main() {
    cin >> n;
    tree.resize(n + 1);
    
    for (int i = 1; i <= n; i++) {
        cin >> tree[i].left >> tree[i].right;
        tree[i].depth = 0;
    }
    
    calculateDepths();
    
    int t;
    cin >> t;
    
    for (int i = 0; i < t; i++) {
        int k;
        cin >> k;
        swapNodes(k);
        inorderTraversal(1);
        cout << endl;
    }
    
    return 0;
}
