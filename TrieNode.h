// TrieNode.h  -  one node (one letter) of the Trie            [Member 1]
//
// TEAM SPLIT (about 55-62 lines of code each):
//   1 Karim Ehab       building the tree    TrieNode.h, Trie: constructor, destructor, insert, find, deleteAll
//   2 Micheal Ossama   searching + showing  Trie: findPrefixOf, wordsStartingWith, collectWords
//                                           SpamFilter: search, findWord   MainWindow: searchWords, checkEmail
//   3 Kirolos Samy     learning             SpamFilter: splitIntoWords, learn, learnFromFile, saveToFile
//                                           MainWindow: teachSpam, teachNotSpam, teach
//   4 Makram Emad      checking (voting)    CheckResult, SpamFilter: constructor (blacklist), check
//   5 Youssef Youssry  the window           main.cpp, MainWindow: includes, members, constructor (layout, connect)
#ifndef TRIENODE_H
#define TRIENODE_H

#include <cstddef>

class TrieNode
{
public:
    TrieNode* children[26];   // one link for each letter a..z (NULL = no letter)
    bool isEndOfWord;         // true if a word ends at this node
    int spamCount;            // how many times the word was in spam emails
    int hamCount;             // how many times the word was in normal emails

    TrieNode()
    {
        for (int i = 0; i < 26; i++)
            children[i] = NULL;
        isEndOfWord = false;
        spamCount = 0;
        hamCount = 0;
    }
};

#endif
