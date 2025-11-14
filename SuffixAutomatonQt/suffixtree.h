#ifndef SUFFIXTREE_H
#define SUFFIXTREE_H

#include <map>
#include <string>

// ======================================
// 一个非常简化的“后缀树”实现：
// 实际上是把所有后缀插入到一棵 Trie 里。
// 用途：演示结构 & 打印所有后缀。
// ======================================
class SuffixTree {
public:
    SuffixTree();
    ~SuffixTree();

    // 根据字符串 s 构建后缀“树”
    void build(const std::string& s);

    // 以多行文本的形式输出所有后缀
    std::string dumpAllSuffixes() const;

private:
    struct Node {
        std::map<char, Node*> children;
    };

    Node* root;
    std::string original;

    void clear(Node* node);                         // 释放整棵树
    void dfs(Node* node, std::string& path,
        std::string& out) const;               // 深度优先遍历，收集后缀
};

#endif // SUFFIXTREE_H
