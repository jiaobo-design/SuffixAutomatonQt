#ifndef SUFFIXAUTOMATON_H
#define SUFFIXAUTOMATON_H

#include <map>
#include <string>
#include <vector>

// ==========================
// 后缀自动机的状态（节点）
// ==========================
struct SAMState {
    int len;                 // 以该状态为结尾的最长子串长度
    int link;                // 后缀链接（相当于“父节点指针”）
    std::map<char, int> next;// 转移表：字符 -> 状态编号

    int occ;                 // 该状态代表的子串出现次数（通过 build 里的统计得到）
    int first_pos;           // 该状态代表的最长子串在原串中的某个结尾位置（下标）

    SAMState(int l = 0, int lk = -1)
        : len(l), link(lk), occ(0), first_pos(-1) {
    }
};

// ==========================
// 后缀自动机类
// 支持：
//  - 构建（build）
//  - 判断子串是否出现（containsSubstring）
//  - 求与另一个串的最长公共子串（longestCommonSubstringWith）
//  - 求最长重复子串（longestRepeatedSubstring）
//  - 列出若干重复子串及出现次数（listRepeatedSubstrings）
// ==========================
class SuffixAutomaton {
public:
    SuffixAutomaton();

    // 根据字符串 s 构建后缀自动机
    void build(const std::string& s);

    // 判断子串 t 是否是原串的子串
    bool containsSubstring(const std::string& t) const;

    // 求与 s2 的最长公共子串
    std::string longestCommonSubstringWith(const std::string& s2) const;

    // 求原串的最长重复子串（出现次数 >= 2）
    std::string longestRepeatedSubstring() const;

    // 列出若干重复子串（长度 >= minLen，出现次数 >= 2）
    // 返回 pair<子串, 出现次数>
    std::vector<std::pair<std::string, int>>
        listRepeatedSubstrings(int minLen, int limit = 20) const;

    // 返回构建自动机时使用的原字符串
    const std::string& originalString() const { return original; }

private:
    std::vector<SAMState> st; // 所有状态
    int last;                 // 当前“末尾状态”
    std::string original;     // 保存原字符串，方便还原子串

    void init();              // 初始化自动机
    void extend(char c);      // 加入一个字符
};

#endif // SUFFIXAUTOMATON_H
