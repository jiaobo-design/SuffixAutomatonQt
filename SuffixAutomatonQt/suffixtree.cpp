#include "suffixtree.h"

SuffixTree::SuffixTree() {
    root = new Node();
}

SuffixTree::~SuffixTree() {
    clear(root);
}

// 递归释放整棵树
void SuffixTree::clear(Node* node) {
    if (!node) return;
    for (auto& kv : node->children) {
        clear(kv.second);
    }
    delete node;
}

// 构建后缀 Trie：对每个起点 i 插入 s[i..n-1]
void SuffixTree::build(const std::string& s) {
    clear(root);
    root = new Node();
    original = s;

    int n = static_cast<int>(s.size());
    for (int i = 0; i < n; ++i) {
        Node* cur = root;
        for (int j = i; j < n; ++j) {
            char c = s[j];
            if (!cur->children.count(c)) {
                cur->children[c] = new Node();
            }
            cur = cur->children[c];
        }
    }
}

// DFS 遍历，将每条根到结点的路径当作一个后缀输出
void SuffixTree::dfs(Node* node, std::string& path, std::string& out) const {
    if (node != root) {
        out += path;
        out += '\n';
    }
    for (const auto& kv : node->children) {
        path.push_back(kv.first);
        dfs(kv.second, path, out);
        path.pop_back();
    }
}

std::string SuffixTree::dumpAllSuffixes() const {
    std::string out;
    std::string path;
    dfs(root, path, out);
    return out;
}
