#include "suffixautomaton.h"

SuffixAutomaton::SuffixAutomaton() {
    init();
}

// 初始化：清空状态，建立根节点 0
void SuffixAutomaton::init() {
    st.clear();
    st.reserve(1024);                 // 预留一点空间
    st.push_back(SAMState(0, -1));    // 状态 0：初始状态
    st[0].occ = 0;
    st[0].first_pos = -1;
    last = 0;
    original.clear();
}

// 向自动机中加入一个字符 c
void SuffixAutomaton::extend(char c) {
    int cur = static_cast<int>(st.size());
    st.push_back(SAMState(st[last].len + 1, 0));
    st[cur].occ = 1;                     // 新状态出现 1 次
    st[cur].first_pos = st[cur].len - 1; // 当前最长子串的结尾位置

    int p = last;
    // 从 last 一直向上跳后缀链接，补全所有缺少的转移
    while (p != -1 && !st[p].next.count(c)) {
        st[p].next[c] = cur;
        p = st[p].link;
    }

    if (p == -1) {
        // 没有任何一个状态有字符 c 的转移，cur 的 link 指向根 0
        st[cur].link = 0;
    }
    else {
        int q = st[p].next[c];
        if (st[p].len + 1 == st[q].len) {
            // 正好匹配，无需克隆
            st[cur].link = q;
        }
        else {
            // 需要克隆 q
            int clone = static_cast<int>(st.size());
            st.push_back(st[q]);          // 拷贝 q
            st[clone].len = st[p].len + 1;// 调整克隆节点长度
            // occ 在聚合时会更新，先沿用拷贝的值也没问题

            // 将所有从 p 及其祖先指向 q 的边改成指向 clone
            while (p != -1 && st[p].next[c] == q) {
                st[p].next[c] = clone;
                p = st[p].link;
            }

            st[q].link = st[cur].link = clone;
        }
    }

    last = cur;
}

// 根据字符串 s 构建 SAM，并统计每个状态的出现次数 occ
void SuffixAutomaton::build(const std::string& s) {
    init();
    original = s;

    // 1）正常 extend
    for (char c : s) {
        extend(c);
    }

    // 2）按 len 做计数排序，用于拓扑序（从短到长）
    int maxLen = 0;
    for (const auto& state : st) {
        if (state.len > maxLen) maxLen = state.len;
    }
    std::vector<int> cnt(maxLen + 1);
    for (const auto& state : st) {
        cnt[state.len]++;
    }
    for (int i = 1; i <= maxLen; ++i) {
        cnt[i] += cnt[i - 1];
    }
    std::vector<int> order(st.size());
    for (int i = static_cast<int>(st.size()) - 1; i >= 0; --i) {
        order[--cnt[st[i].len]] = i;
    }

    // 3）按 len 从大到小，把出现次数向父状态（link）累加
    for (int i = static_cast<int>(order.size()) - 1; i > 0; --i) {
        int v = order[i];
        int parent = st[v].link;
        if (parent != -1) {
            st[parent].occ += st[v].occ;
        }
    }
}

// 判断 t 是否为原串的子串：在 SAM 中沿着 t 的字符不断转移
bool SuffixAutomaton::containsSubstring(const std::string& t) const {
    int v = 0; // 从根开始
    for (char c : t) {
        auto it = st[v].next.find(c);
        if (it == st[v].next.end()) {
            return false; // 找不到这条边，说明不是子串
        }
        v = it->second;
    }
    return true;
}

// 求与 s2 的最长公共子串
std::string SuffixAutomaton::longestCommonSubstringWith(const std::string& s2) const {
    int v = 0;        // 当前状态
    int l = 0;        // 当前匹配长度
    int best = 0;     // 最长匹配长度
    int bestPos = -1; // 最长匹配在 s2 中的结尾位置

    for (int i = 0; i < static_cast<int>(s2.size()); ++i) {
        char c = s2[i];

        // 沿着后缀链接往回跳，直到找到有 c 转移的状态
        while (v != -1 && !st[v].next.count(c)) {
            v = st[v].link;
        }

        if (v == -1) {
            // 跳到了根的上面，重新从根开始
            v = 0;
            l = 0;
            continue;
        }

        // 沿着 c 转移
        v = st[v].next.at(c);
        ++l;

        if (l > best) {
            best = l;
            bestPos = i;
        }
    }

    if (best == 0 || bestPos == -1) {
        return std::string(); // 没有公共子串
    }

    // 从 s2 中截取最长公共子串
    return s2.substr(bestPos - best + 1, best);
}

// 最长重复子串：在所有 occ >= 2 的状态中，选 len 最大的
std::string SuffixAutomaton::longestRepeatedSubstring() const {
    int bestState = -1;
    for (int i = 0; i < static_cast<int>(st.size()); ++i) {
        if (st[i].occ >= 2 && st[i].len > 0) {
            if (bestState == -1 || st[i].len > st[bestState].len) {
                bestState = i;
            }
        }
    }
    if (bestState == -1) return std::string();

    int len = st[bestState].len;
    int endPos = st[bestState].first_pos;
    int start = endPos - len + 1;

    if (start < 0 || start + len > static_cast<int>(original.size()))
        return std::string();

    return original.substr(start, len);
}

// 列出若干重复子串：每个状态取一个代表子串
std::vector<std::pair<std::string, int>>
SuffixAutomaton::listRepeatedSubstrings(int minLen, int limit) const {
    std::vector<std::pair<std::string, int>> res;
    for (int i = 0; i < static_cast<int>(st.size()); ++i) {
        if (st[i].occ >= 2 && st[i].len >= minLen) {
            int len = st[i].len;
            int endPos = st[i].first_pos;
            int start = endPos - len + 1;

            if (start < 0 || start + len > static_cast<int>(original.size()))
                continue;

            std::string sub = original.substr(start, len);
            res.push_back({ sub, st[i].occ });

            if (static_cast<int>(res.size()) >= limit) break;
        }
    }
    return res;
}
