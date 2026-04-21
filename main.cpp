#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node* left;
    Node* right;
    Node(int v): val(v), left(nullptr), right(nullptr) {}
};

static void destroy(Node* root) {
    if (!root) return;
    stack<Node*> st;
    st.push(root);
    while (!st.empty()) {
        Node* n = st.top(); st.pop();
        if (!n) continue;
        st.push(n->left);
        st.push(n->right);
        delete n;
    }
}

// Iterative build from extended preorder: -1 is null, -2 ends input.
static Node* build_iter(const vector<long long>& a) {
    Node* root = nullptr;
    vector<Node**> slots;
    slots.reserve(a.size() + 2);
    slots.push_back(&root);
    size_t i = 0;
    while (i < a.size() && !slots.empty()) {
        long long x = a[i++];
        Node** place = slots.back();
        slots.pop_back();
        if (x == -1) {
            *place = nullptr;
            continue;
        }
        Node* n = new Node((int)x);
        *place = n;
        // push right then left so left is processed next (preorder)
        slots.push_back(&n->right);
        slots.push_back(&n->left);
    }
    // Remaining slots (if any) are implicitly null; nothing to do
    return root;
}

// Prune all subtrees that do not contain a 1 (i.e., remove zero-only subtrees)
static void prune_keep_contains_one(Node*& root) {
    if (!root) return;
    unordered_map<Node*, bool> has1;
    has1.reserve(65536);
    vector<pair<Node*, int>> st;
    st.reserve(65536);
    st.emplace_back(root, 0);
    while (!st.empty()) {
        auto &bk = st.back();
        Node* n = bk.first;
        int state = bk.second;
        if (!n) { st.pop_back(); continue; }
        if (state == 0) {
            bk.second = 1;
            st.emplace_back(n->left, 0);
        } else if (state == 1) {
            bk.second = 2;
            st.emplace_back(n->right, 0);
        } else {
            bool lHas = n->left ? has1[n->left] : false;
            bool rHas = n->right ? has1[n->right] : false;
            if (!lHas && n->left) {
                destroy(n->left);
                n->left = nullptr;
            }
            if (!rHas && n->right) {
                destroy(n->right);
                n->right = nullptr;
            }
            bool curHas = (n->val == 1) || lHas || rHas;
            has1[n] = curHas;
            st.pop_back();
        }
    }
    if (root && !has1[root]) {
        destroy(root);
        root = nullptr;
    }
}

static void preorder_with_null_iter(Node* root, vector<int>& out) {
    // Preorder including nulls: push right then left
    stack<Node*> st;
    st.push(root);
    while (!st.empty()) {
        Node* n = st.top(); st.pop();
        if (!n) {
            out.push_back(-1);
        } else {
            out.push_back(n->val);
            st.push(n->right);
            st.push(n->left);
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<long long> tokens;
    tokens.reserve(100000);
    long long x;
    while (cin >> x) {
        if (x == -2) break;
        tokens.push_back(x);
    }
    // Build tree from tokens as extended preorder.
    Node* root = build_iter(tokens);
    // prune zero-only subtrees (keep nodes whose subtree contains a 1)
    prune_keep_contains_one(root);
    // output preorder with nulls (-1)
    vector<int> out;
    out.reserve(tokens.size() * 2 + 5);
    preorder_with_null_iter(root, out);
    // Print space-separated
    for (size_t i = 0; i < out.size(); ++i) {
        if (i) cout << ' ';
        cout << out[i];
    }
    cout << '\n';

    // Free remaining tree to address memory leak concern
    destroy(root);
    return 0;
}
