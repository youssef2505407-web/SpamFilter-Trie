// Trie.h  -  the Trie (prefix tree) that stores the words     [Members 1 and 2]
//
// After inserting "win" and "winner":   root -> w -> i -> n(end) -> n -> e -> r(end)
// Words that start the same share the same nodes.
#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>
#include "TrieNode.h"
using namespace std;

class Trie
{
private:
    TrieNode* root;

public:
    // ===================== Member 1: building the tree =====================

    Trie()  { root = new TrieNode(); }
    ~Trie() { deleteAll(root); }

    // Add a word letter by letter, then count it as spam or ham
    void insert(string word, bool isSpam)
    {
        TrieNode* current = root;
        for (int i = 0; i < (int)word.size(); i++)
        {
            int index = word[i] - 'a';                  // 'a' -> 0 ... 'z' -> 25
            if (current->children[index] == NULL)
                current->children[index] = new TrieNode();
            current = current->children[index];
        }
        current->isEndOfWord = true;
        if (isSpam)
            current->spamCount++;
        else
            current->hamCount++;
    }

    // Follow the letters from the root. NULL if the path does not exist.
    TrieNode* find(string word)
    {
        TrieNode* current = root;
        for (int i = 0; i < (int)word.size(); i++)
        {
            int index = word[i] - 'a';
            if (index < 0 || index >= 26 || current->children[index] == NULL)
                return NULL;
            current = current->children[index];
        }
        return current;
    }

    // ===================== Member 2: searching ============================

    // Is a stored word the beginning of 'word'?   "viagra" -> "viagr"   (or "" if not)
    string findPrefixOf(string word)
    {
        TrieNode* current = root;
        for (int i = 0; i < (int)word.size(); i++)
        {
            current = current->children[word[i] - 'a'];
            if (current == NULL)
                return "";
            if (current->isEndOfWord)
                return word.substr(0, i + 1);
        }
        return "";
    }

    // All words that start with 'prefix', in a..z order
    vector<string> wordsStartingWith(string prefix)
    {
        vector<string> result;
        TrieNode* start = find(prefix);
        if (start != NULL)
            collectWords(start, prefix, result);
        return result;
    }

private:
    // [Member 2]  Preorder: the node first, then its children a..z
    void collectWords(TrieNode* node, string word, vector<string>& result)
    {
        if (node->isEndOfWord)
            result.push_back(word);
        for (int i = 0; i < 26; i++)
            if (node->children[i] != NULL)
                collectWords(node->children[i], word + char('a' + i), result);
    }

    // [Member 1]  Postorder: delete the children first, then the node
    void deleteAll(TrieNode* node)
    {
        if (node == NULL)
            return;
        for (int i = 0; i < 26; i++)
            deleteAll(node->children[i]);
        delete node;
    }
};

#endif
