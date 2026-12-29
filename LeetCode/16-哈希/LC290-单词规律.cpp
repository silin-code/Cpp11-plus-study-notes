// ============================================================
// LC 290 单词规律 —— 双向映射（两个哈希表）
// ------------------------------------------------------------
// 考点：哈希、双向一一对应、stringstream 拆词
// 复杂度：时间 O(n)，空间 O(n)
// 日期：2026-12-29（周二轻量题）
// ------------------------------------------------------------
// 题意：
//   pattern 是字母规律，s 是单词句子，判断 s 是否遵循 pattern。
//
//     "abba" + "dog cat cat dog"   -> true
//     "abba" + "dog cat cat fish"  -> false
//     "aaaa" + "dog cat cat dog"   -> false
//     "abba" + "dog dog dog dog"   -> false
//
// ============================================================
// 【★ 第一版踩的坑：用"首字符"代表单词】
// ============================================================
//   用户第一版：ss += s[i+1]（只取每个单词的首字符）
//   反例："aa" + "dog doll"  -> 两个词首字符都是 'd' -> 误判 true
//   单词必须用【完整字符串】比较
//   ->  用 stringstream 拆成 vector<string> 再比
//
// ============================================================
// 【两个哈希表：双向一一对应】
// ============================================================
//   h1: char -> string     pattern 字母 -> 单词
//   h2: string -> char     单词 -> pattern 字母
//
//   ★ 只建一个表不够：
//     h1 能查"同字母是否同词"（"aa" + "dog doll"）
//     h2 能查"同词是否同字母"（"ab" + "dog dog"）
//     两个都要 -> 双向一一对应
//
// ============================================================
// 【拆词】
// ============================================================
//   stringstream ss(s);
//   while (ss >> w) words.push_back(w);
//   ->  按空格自动拆，不用手写循环
//
// ============================================================
// 【验证】
// ============================================================
//   "abba" + "dog cat cat dog"   -> true
//   "abba" + "dog cat cat fish"  -> false
//   "aaaa" + "dog cat cat dog"   -> false
//   "abba" + "dog dog dog dog"   -> false
//   "ab"   + "dog"               -> false（长度不等）
//   "abcd" + "dog cat pig cow"   -> true
// ============================================================

class Solution {
public:
    bool wordPattern(string pattern, string s) {
        // ① 按空格拆成单词数组
        vector<string> words;
        stringstream ss(s);
        string w;
        while (ss >> w) words.push_back(w);

        // ② 长度不等直接 false
        if (words.size() != pattern.size()) return false;

        // ③ 双向映射检查
        unordered_map<char, string> h1;    // 字母 -> 单词
        unordered_map<string, char> h2;    // 单词 -> 字母

        for (int i = 0; i < pattern.size(); i++) {
            char c = pattern[i];
            string& word = words[i];

            // h1：这个字母已映射过？映射的是同一个词吗？
            if (h1.count(c) && h1[c] != word) return false;

            // h2：这个词已被映射过？映射的是同一个字母吗？
            if (h2.count(word) && h2[word] != c) return false;

            h1[c] = word;
            h2[word] = c;
        }
        return true;
    }
};
